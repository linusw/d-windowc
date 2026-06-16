/* pictsupport.c */

/*
 * This file contains functions which are only used by the window handler with
 * integrated Picture Interpreter.
 */

/* 1986-03-14, Peter Andersson, Dataindustrier DIAB AB */

/*
 * Functions in this file:
 *	pcreatwin()
 *	inipict()
 *	pclsig();
 *	pictclos()
 *	prmwin()
 *	pservrd()
 *	pputque()
 *	redpict()
 *	childead()
 *	fixdead()
 *	datatrap()
 *	getpdata()
 *	intpict()
 *	fpetrap()
 *	timeout()
 *	rmfind()
 *	smattach()
 *	ppdraw()
 *	dspgrph()
 *	pldfont()
 *	gfreefont()
 *	pfntopen()
 *	ui_echk()
 *	ui_pdot()
 *	ui_ppaint()
 *	ui_pstring()
 *	ui_pline()
 *	ui_pbox()
 *	ui_pfillbox()
 *	ui_pellipse()
 */

#include	<stdio.h>
#include	<signal.h>
#include	<mmr.h>
#include	<wdi.h>
#include	<wdidraw.h>
#include	<grphcard.h>
#include	<com_mem.h>
#include	<sys/types.h>
#include	<sys/dir.h>
#include	<sys/ipc.h>
#include	<sys/shm.h>
#include	<sys/stat.h>
#include	<sys/termio.h>
#include	<dnix/ireq.h>
#include	<dnix/errno.h>
#include	<dnix/fcodes.h>
#undef		F_LAST			/* collision */
#include	"../h/terminal.h"
#include	<picture.h>
#include	"../h/defs.h"
#include	"../h/termtypes.h"
#include	"../h/structs.h"
#include	"../h/globals.h"
#include	"../h/primitives.h"
#include	"../h/dnixmacros.h"

#undef		IPC_CREAT
#define		IPC_CREAT	0x1000		/* temporary fix */
#undef		IPC_RMID
#define		IPC_RMID	0x10		/* temporary fix */

#ifdef NOREGS
#define Register /* */
#else
#define Register register
#endif NOREGS



#ifdef PICTINT

/*
 * Global variables local to this file.
 *
 * These variables are used by the routines which the Picture Interpreter
 * calls when it has computed a graphic primitive.
 */
static	int		Lu;		/* logical unit number of "Picture Window" */
static	struct	primcnt	*Prcntp;	/* pointer to graphic primitive counts */
static	int		Type;		/* MR_STAT, MR_DYN1, MR_DYN2, or MR_PDIFF */
static	int		Svsz;		/* size of each string entry (structure plus values) */

/*
 * Error flag. This flag is set to ERROR if a floating point exception or a
 * time-out occurs during the interpretation of a picture.
 */
static	volatile int	Intperr;

/*
 * These variables are used by the routines which draws graphics in a "Picture
 * Window".
 */
static	col_t	Bcol;	/* background colour of the current window */



/*
 * This function is used to serve the I/O-control request used to create a
 * "Picture Window". A value appropriate to terminate the request with is
 * returned.
 */

int
pcreatwin(lu, tsp)
Register int	 lu;	/* logical unit number */
struct	 wtermin *tsp;	/* pointer to terminal window status */
{
	Register	int	rstat;	/* return status */
	Register union	wrkarea	*wap;	/* pointer to work area */
	col_t			ts_mapcol();

	wap = &G_work;
	if (wap->wa_pw.wa_pw1.pw_clsig < 0 || wap->wa_pw.wa_pw1.pw_clsig >= NSIG) {
		rstat = -V_ILPARA;
	}
	else {

		/*
		 * Map the window background and foreground colours.
		 */
		wap->wa_pw.wa_pw1.pw_wbcol = ts_mapcol(lu, wap->wa_pw.wa_pw1.pw_wbcol);
		wap->wa_pw.wa_pw1.pw_wfcol = ts_mapcol(lu, wap->wa_pw.wa_pw1.pw_wfcol);

		/*
		 * Copy the window data.
		 */
		wap->wa_pw.wa_pw2.w_virt.r_o.p_x = wap->wa_pw.wa_pw1.pw_vxorg;
		wap->wa_pw.wa_pw2.w_virt.r_o.p_y = wap->wa_pw.wa_pw1.pw_vyorg;
		wap->wa_pw.wa_pw2.w_virt.r_s.s_x = wap->wa_pw.wa_pw1.pw_vxsz;
		wap->wa_pw.wa_pw2.w_virt.r_s.s_y = wap->wa_pw.wa_pw1.pw_vysz;
		wap->wa_pw.wa_pw2.w_wind.r_o.p_x = wap->wa_pw.wa_pw1.pw_wxorg;
		wap->wa_pw.wa_pw2.w_wind.r_o.p_y = wap->wa_pw.wa_pw1.pw_wyorg;
		wap->wa_pw.wa_pw2.w_wind.r_s.s_x = wap->wa_pw.wa_pw1.pw_wxsz;
		wap->wa_pw.wa_pw2.w_wind.r_s.s_y = wap->wa_pw.wa_pw1.pw_wysz;
		wap->wa_pw.wa_pw2.w_bcolr = ts_mapcol(lu, wap->wa_pw.wa_pw1.pw_bbcol);
		wap->wa_pw.wa_pw2.w_fcolr = ts_mapcol(lu, wap->wa_pw.wa_pw1.pw_bfcol);
		wap->wa_pw.wa_pw2.w_cbcolr = wap->wa_pw.wa_pw1.pw_wbcol;
		wap->wa_pw.wa_pw2.w_cfcolr = wap->wa_pw.wa_pw1.pw_wfcol;
		wap->wa_pw.wa_pw2.w_invmsk = ts_mapcol(lu, wap->wa_pw.wa_pw1.pw_imsk);
		wap->wa_pw.wa_pw2.w_border = wap->wa_pw.wa_pw1.pw_bord;
		wap->wa_pw.wa_pw2.w_symbl = ((struct ichrgen *)m_find(MR_FONT, 0))->ic_cgn;
		wap->wa_pw.wa_pw2.w_boxes = wap->wa_pw.wa_pw1.pw_box;
		wap->wa_pw.wa_pw2.w_flags = wap->wa_pw.wa_pw1.pw_flags &
					    ~(W_SBMAP | W_STEXT | W_CURON | W_BLNKON);
		wap->wa_pw.wa_pw2.w_flags |= W_IKYBRD;

		/*
		 * Create the window by calling the WDI.
		 */
		DIMCHECK();
		if ((rstat = -v_wopen(&wap->wa_pw.wa_pw2)) <= 0) {
			rstat = -rstat;
			G_wtowt[rstat] = lu;
			rstat = inipict(lu, rstat, tsp, &wap->wa_pw.wa_pw1);
		}
	}

	return(rstat);
}	/* end of pcreatwin() */



/*
 * Load the picture file for a new "Picture Window", do necessary
 * initializations, and finally draw the static part of the picture.
 * This function returns an appropriate value to use to terminate the
 * requests which caused the "Picture Window" to be created.
 */

int
inipict(lu, wn, tsp, winp)
int		lu;	/* logical unit number for the "Picture Window" */
int		wn;	/* WDI window number for the "Picture Window" */
struct	wtermin	*tsp;	/* pointer to window terminal status */
struct	pwindat	*winp;	/* pointer to data for the "Picture Window" */
{
	Register struct	wpictur	*psp;	/* pointer to internal "Picture Window" data */
	Register	char	*p;	/* pointer to allocated memory */
	Register	int	size;	/* size of data to read from file */
	Register	int	fd;	/* file descriptor */
	Register	char	*cp;	/* used to copy file name */
	Register	char	*p2;	/* various uses */
	char			*statp;	/* pointer to loaded static part */
	Register	int	shmid;	/* shared memory identifier */
	Register	int	tmp;	/* temporary */
	dpehead			phead;	/* used to read Picture file header */
	struct		stat	statbuf;/* used to get status of Picture Data Program */
	char			shmidbuf[16];	/* used to construct shared memory id. # */
	static		char	pictlib[] = PICTLIB;
	static		char	pdplib[] = PDPLIB;
	char			*itoa();
	char			*smattach();
	int			redpict();
	int			pclsig();

	/*
	 * Create the full path name for the Picture File.
	 */
	p = &pictlib[PICTLLEN];
	cp = &winp->pw_pict[0];
	if (*cp == '\0') {
		size = -V_ILPARA;	/* no Picture File name given */
		goto error4;
	}
	fd = DIRSIZ;			/* use as counter */
	do {
		if (*cp == '/') {
			size = -V_ILPARA;	/* illegal file name */
			goto error4;
		}
		*p++ = *cp++;
	} while (--fd > 0 && *cp != '\0');
	*p = '\0';

	/*
	 * Create the full path name for the Picture Data Program.
	 */
	p = &pdplib[PDPLLEN];
	cp = &winp->pw_pdp[0];
	if (*cp == '\0') {
		size = -V_ILPARA;
		goto error4;
	}
	fd = DIRSIZ;
	do {
		if (*cp == '/') {
			size = -V_ILPARA;
			goto error4;
		}
		*p++ = *cp++;
	} while (--fd > 0 && *cp != '\0');
	*p = '\0';

	/*
	 * Get the status of the Picture Data Program.
	 */
	if (stat(&pdplib[0], &statbuf) < 0) {
		size = -V_NOPDP;
		goto error4;
	}

	/*
	 * Make sure that the owner of the program is root.
	 */
	if (statbuf.st_uid != 0) {
		size = -V_ILOWN;	/* illegal owner */
		goto error4;
	}

	/*
	 * Open the Picture File.
	 */
	if ((fd = open(&pictlib[0], 0)) < 0) {
		size = -V_NOPICT;
		goto error4;
	}

	/*
	 * Read the file header and check that the header parameters are legal.
	 */
	if (sigread(fd, (char *)&phead, sizeof(dpehead)) != sizeof(dpehead) ||
	    phead.eh_magic != E_MAGIC || phead.eh_stat < 0 || phead.eh_dyn < 0 ||
	    phead.eh_pisz < 0 || phead.eh_csz < 0 || phead.eh_str < 0 ||
	    phead.eh_loc < 0 || phead.eh_assz < 0 || phead.eh_lssz < 0 ||
	    phead.eh_rind < 0 || phead.eh_rarg < 0 || phead.eh_sargs < 0) {
		size = -V_ILPICT;
		goto error3;
	}

	/*
	 * Compute the remaining size of the file.
	 */
	size = phead.eh_dyn * sizeof(pseudoc) + phead.eh_pisz * sizeof(struct pictdat) +
	       phead.eh_csz * sizeof(double) + phead.eh_str * sizeof(char);

	/*
	 * Allocate space to hold the "Picture Window" status, a buffer for
	 * the "root" picture arguments, the picture code and data, and work
	 * area used to interprete the picture code.
	 */
	tmp = sizeof(struct wpictur) + phead.eh_rarg * sizeof(double);
	if ((p = m_alloc((long)(tmp + size + (phead.eh_loc + phead.eh_assz + phead.eh_sargs) *
	     sizeof(double) + phead.eh_lssz * sizeof(char) + 2), MR_WPICT, lu)) == NULL) {
		size = -V_NOMEM;
		goto error3;
	}

	/*
	 * Allocate temporary space to hold the static picture part from the
	 * file.
	 */
	if ((statp = m_alloc((long)phead.eh_stat, MR_TEMP, lu)) == NULL) {
		size = -V_NOMEM;
		goto error1;
	}

	/*
	 * Compute all parameters in the internal "Picture Window" status
	 * structure.
	 */
	psp = (struct wpictur *)p;
	psp->p_wn = wn;
	psp->p_virt.s_x = winp->pw_vxsz;
	psp->p_virt.s_y = winp->pw_vysz;
	psp->p_bcol = winp->pw_wbcol;
	psp->p_fcol = winp->pw_wfcol;
	psp->p_pgid = tsp->t_pgid;
	psp->p_svsz = sizeof(struct strpr) + phead.eh_sargs * sizeof(double);
	psp->p_idyn = tmp;
	psp->p_ipi = psp->p_idyn + phead.eh_dyn * sizeof(pseudoc);
	psp->p_ic = psp->p_ipi + phead.eh_pisz * sizeof(struct pictdat);
	psp->p_istr = psp->p_ic + phead.eh_csz * sizeof(double);
	psp->p_iloc = psp->p_istr + phead.eh_str * sizeof(char);
	psp->p_isarg = psp->p_iloc + phead.eh_loc * sizeof(double);
	psp->p_ias = psp->p_isarg + phead.eh_sargs * sizeof(double);
	psp->p_ils = psp->p_ias + phead.eh_assz * sizeof(double);
	psp->p_irp = psp->p_ipi + phead.eh_rind * sizeof(struct pictdat);
	psp->p_dynprt = D_PART1;
	psp->p_stat.pc_dot = 0;
	psp->p_stat.pc_paint = 0;
	psp->p_stat.pc_str = 0;
	psp->p_stat.pc_line = 0;
	psp->p_stat.pc_box = 0;
	psp->p_stat.pc_fbox = 0;
	psp->p_stat.pc_ellip = 0;
	psp->p_dyn1.pc_dot = 0;
	psp->p_dyn1.pc_paint = 0;
	psp->p_dyn1.pc_str = 0;
	psp->p_dyn1.pc_line = 0;
	psp->p_dyn1.pc_box = 0;
	psp->p_dyn1.pc_fbox = 0;
	psp->p_dyn1.pc_ellip = 0;
	psp->p_dyn2.pc_dot = 0;
	psp->p_dyn2.pc_paint = 0;
	psp->p_dyn2.pc_str = 0;
	psp->p_dyn2.pc_line = 0;
	psp->p_dyn2.pc_box = 0;
	psp->p_dyn2.pc_fbox = 0;
	psp->p_dyn2.pc_ellip = 0;
	psp->p_nsrrq.q_cnt = 0;
	psp->p_inq.rc_cc = 0;
	psp->p_inq.rc_cf = 0;
	psp->p_inq.rc_cl = 0;

	/*
	 * Read the static part of the file.
	 */
	if (sigread(fd, statp, phead.eh_stat) != phead.eh_stat) {
		size = -V_ILPICT;
		goto error1;
	}

	/*
	 * Read the remaining part of the picture file.
	 */
	if (sigread(fd, p + tmp, size + 2) != size) {
		size = -V_ILPICT;
		goto error1;
	}

	/*
	 * We do not have to start the Picture Data Program if there is no
	 * dynamic part.
	 */
	cp = (char *)&G_pwstat[lu];
	((struct pdpstat *)cp)->ps_pid = 0;	/* no Picture Data Program running */
	if (phead.eh_pisz > 0) {

		/*
		 * Check if the Picture Data Program already is running.
		 * If that is the case we can use the old one.
		 */
		p2 = (char *)&G_pwstat[0];
		for (size = 0 ; size < MAXWINS ; size++) {
			if (G_oid[size] != 0 && G_wtype[size] == PICTWIN &&
			    ((struct pdpstat *)p2)->ps_args == phead.eh_rarg &&
			    ((struct pdpstat *)p2)->ps_mtime == statbuf.st_mtime &&
			    ((struct pdpstat *)p2)->ps_ino == statbuf.st_ino &&
			    ((struct pdpstat *)p2)->ps_pid > 0) {

				/*
				 * The Picture Data Program is already running.
				 */
				break;
			}
			p2 += sizeof(struct pdpstat);
		}

		/*
		 * Save the inode number and last modified time for the
		 * program.
		 */
		((struct pdpstat *)cp)->ps_args = phead.eh_rarg;
		((struct pdpstat *)cp)->ps_mtime = statbuf.st_mtime;
		((struct pdpstat *)cp)->ps_ino = statbuf.st_ino;

		if (size < MAXWINS) {

			/*
			 * The program is already running, so use the same
			 * shared memory page.
			 */
			((struct pdpstat *)cp)->ps_shmid = ((struct pdpstat *)p2)->ps_shmid;
			((struct pdpstat *)cp)->ps_pid = ((struct pdpstat *)p2)->ps_pid;
		}
		else {

			/*
			 * We have to open a new shared memory page and start
			 * the Picture Data Program.
			 */
			if ((shmid = shmget((key_t)IPC_PRIVATE, sizeof(struct com_mem) +
			    phead.eh_rarg * sizeof(double), IPC_CREAT | 0x1ff)) < 0) {
				size = -V_SHM;	/* shared memory failure */
				goto error2;
			}
			((struct pdpstat *)cp)->ps_shmid = shmid;

			/*
			 * Attach the memory segment.
			 */
			if ((p2 = smattach(shmid)) == NULL) {
				size = -V_SHM;
				goto error0;
			}
			((struct com_mem *)p2)->cm_args = phead.eh_rarg;
			((struct com_mem *)p2)->cm_flag = D_HNDRDY;

			/*
			 * Detach the memory segment again.
			 */
			shmdt(p2);

			/*
			 * Convert the shared memory identifier to a decimal
			 * ASCII string.
			 */
			*itoa(shmid, &shmidbuf[0]) = '\0';

			/*
			 * Now we are ready to start the new Picture Data
			 * Program.
			 */
			if ((tmp = fork()) < 0) {
				size = -V_FORK;		/* we failed to fork */
				goto error0;
			}
			else if (tmp != 0) {

				/*
				 * It is the father process. Save the process
				 * id. of the new process.
				 */
				((struct pdpstat *)cp)->ps_pid = tmp;
			}
			else {

				/*
				 * It is the child process. Set all signals to
				 * the default, close all files, and finally
				 * execute the Picture Data Program.
				 */
				for (fd = 1 ; fd < NSIG ; fd++) {
					signal(fd, SIG_DFL);
				}
				for (fd = 0 ; fd < _NFILE ; fd++) {
					close(fd);
				}
				execl(&pdplib[0], &pdplib[PDPLLEN], &shmidbuf[0], (char *)NULL);
				_exit(1);	/* we failed */
			}
		}
	}

	/*
	 * Close the Picture file.
	 */
	close(fd);

	/*
	 * Now we can free the terminal window status structure.
	 */
	m_free(MR_WTERM, lu);

	/*
	 * Set up the function to call when the picture has to be redrawn.
	 */
	v_chact(wn, redpict);

	/*
	 * Set up the function to call when the close box is used.
	 */
	if ((psp->p_clsig = winp->pw_clsig) != 0) {
		v_clact(wn, pclsig);
	}

	/*
	 * Calculate the static part of the picture.
	 */
	Lu = lu;
	Prcntp = &psp->p_stat;
	Type = MR_STAT;
	Svsz = psp->p_svsz;
	i_calcstat(psp->p_virt.s_x, psp->p_virt.s_y, statp, phead.eh_stat);

	/*
	 * Now we can free the temporary area.
	 */
	m_free(MR_TEMP, lu);

	/*
	 * Set up the palette appropriately.
	 */
	if (v_wtol(wn) == 0) {
		setuppal(wn);
	}

	/*
	 * Display the static part.
	 */
	ppdraw(wn, psp->p_bcol);
	dspgrph(wn, lu, &psp->p_stat, MR_STAT, psp->p_svsz, (char *)psp + psp->p_istr);
	v_edraw();

	/*
	 * Mark the window as a "Picture Window".
	 */
	G_wtype[lu] = PICTWIN;

	return(0);

error0:
	shmctl(shmid, IPC_RMID, (struct shmid_ds *)NULL);
error1:
	m_free(MR_TEMP, lu);
error2:
	m_free(MR_WPICT, lu);
error3:
	close(fd);
error4:
	v_wclose(wn);

	return(size);
}	/* end of inipict() */



/*
 * This function is called by the WDI when the close box on a "Picture Window"
 * has been used.
 */

pclsig(wn)
int	wn;		/* WDI window number */
{
	Register struct	wpictur	*psp;	/* pointer to internal "Picture Window" status */

	psp = (struct wpictur *)m_find(MR_WPICT, G_wtowt[wn]);
	SIGPGRP(psp->p_pgid, psp->p_clsig);

	return;
}	/* end of pclsig() */



/*
 * Close a "Picture Window".
 */

pictclos(lu)
Register int	lu;	/* logical unit number of "Picture Window" */
{
	Register struct	wpictur	*psp;	/* pointer to "Picture Window" status */
	Register struct	pdpstat	*pdp;	/* pointer to P.D.P. data */
	Register struct	pdpstat	*pdpr;	/* pointer to P.D.P. data for window to close */
	Register	int	i;	/* loop index */
	Register	int	cnt;	/* counter */

	psp = (struct wpictur *)m_find(MR_WPICT, lu);

	/*
	 * Send a signal to the Picture Data Program telling it to stop and
	 * remove the corresponding shared memory segment (but only if this
	 * program just serves exactly one Picture Window).
	 */
	pdpr = &G_pwstat[lu];
	if (pdpr->ps_pid > 0) {
		cnt = 0;
		pdp = &G_pwstat[0];
		for (i = 0 ; i < MAXWINS ; i++) {
			if (G_oid[i] != 0 && G_wtype[i] == PICTWIN && pdp->ps_pid == pdpr->ps_pid) {
				cnt++;
			}
			pdp++;
		}
		if (cnt == 1) {
			kill(pdpr->ps_pid, SIGSTOP);
			shmctl(pdpr->ps_shmid, IPC_RMID, (struct shmid_ds *)NULL);
		}
	}

	/*
	 * Free the window entry.
	 */
	G_oid[lu] = 0;

	/*
	 * Remove the "Picture Window".
	 */
	prmwin(psp, lu);

	/*
	 * Free the entries occupied by the graphic primitives.
	 */
	for (i = 0 ; i < MRP_CNT ; i++) {
		m_free(MR_STAT + i, lu);
		m_free(MR_DYN1 + i, lu);
		m_free(MR_DYN2 + i, lu);
	}

	return;
}	/* end of pictclos() */



/*
 * Remove a "Picture Window".
 */

prmwin(psp, lu)
Register struct	wpictur	*psp;	/* pointer to "Picture Window" status */
Register	int	lu;	/* lu number for "Picture Window" */
{
	DIMCHECK();
	v_wclose(psp->p_wn);
	freefont(psp->p_wn);
	gfreefont(psp->p_wn);

	/*
	 * Free memory.
	 */
	m_free(MR_WPICT, lu);
	m_free(MR_PALTAB, lu);
	m_free(MR_COLMAP, lu);
	m_free(MR_FNTMAP, lu);

	/*
	 * If this was the last window make sure that the global palette table
	 * is used and that the keyboard is dead.
	 */
	if (v_opncnt() == 0) {
		setuppal(MAXWINS);
		kb_quit();
	}

	return;
}	/* end of prmwin() */



/*
 * Serve a read request for a "Picture Window".
 */

pservrd(psp, rn, bc)
Register struct	wpictur	*psp;	/* pointer to internal "Picture Window" status */
int			rn;	/* request number */
int			bc;	/* number of characters to read */
{
	Register unsigned char	*cp1;	/* pointer to temporary area */
	Register unsigned char	*cp2;	/* pointer to input buffer for window */
	Register	  int	cnt;	/* number of characters to read */
	Register	  int	n;	/* counter */

	cnt = psp->p_inq.rc_cc;
	if (cnt > bc) {
		cnt = bc;
	}
	psp->p_inq.rc_cc -= cnt;
	cp1 = &G_work.wa_rdbuf[0];
	cp2 = &psp->p_inq.rc_cb[psp->p_inq.rc_cf];
	n = cnt;
	while (--n >= 0) {
		*cp1++ = *cp2++;
		psp->p_inq.rc_cf++;
		if (psp->p_inq.rc_cf >= TTYHOG) {
			psp->p_inq.rc_cf = 0;
			cp2 = &psp->p_inq.rc_cb[0];
		}
	}

	/*
	 * Write the characters to the users buffer and terminate the request.
	 */
	TERMREQ(rn, uwritbuf(rn, (char *)&G_work.wa_rdbuf[0], cnt * sizeof(unsigned char), 0), 0);

	return;
}	/* end of pservrd() */



/*
 * Put the characters pointed to by 'cp' on the input buffer for the "Picture
 * Window" whose status is pointed to by 'psp'.
 * If possible, pending read requests are served.
 */

pputque(psp, cp, len)
Register struct	  wpictur *psp;	/* pointer to internal "Picture Window" status */
Register unsigned char	  *cp;	/* pointer to characters to put on input buffer */
Register	  int	  len;	/* character count */
{
	Register unsigned char	*cp2;	/* pointer into input buffer */
	Register	  int	rn;	/* request number */
	struct	 ireq_hireq	irhi;	/* used to reread request */

	if (len > 0) {
		cp2 = &psp->p_inq.rc_cb[psp->p_inq.rc_cl];
		do {
			if (psp->p_inq.rc_cc > TTYHOG) {

				/*
				 * Input buffer overflow. Empty it.
				 */
				psp->p_inq.rc_cf = psp->p_inq.rc_cl;
				psp->p_inq.rc_cc = 0;
			}
			*cp2++ = *cp++;
			psp->p_inq.rc_cc++;
			psp->p_inq.rc_cl++;
			if (psp->p_inq.rc_cl >= TTYHOG) {
				psp->p_inq.rc_cl = 0;
				cp2 = &psp->p_inq.rc_cb[0];
			}
		} while (--len > 0);

		/*
		 * Check if there are any pending read requests.
		 */
		if (psp->p_nsrrq.q_cnt > 0) {
			psp->p_nsrrq.q_cnt--;
			rn = psp->p_nsrrq.q_next;
			if ((len = RERDRHI(rn, &irhi)) != sizeof(struct ireq_hireq)) {
				panicerr(HE_RRRQ, -len);
			}
			psp->p_nsrrq.q_next = irhi.hirpa.hir_1;
			pservrd(psp, rn, irhi.irpa.ir_bc);
		}
	}

	return;
}	/* end of pputque() */



/*
 * This function is called by the WDI when a "Picture Window" has to be
 * redrawn.
 */

redpict(wn)
int	wn;	/* WDI window number of the window which must be redrawn */
{
	Register struct	wpictur	*psp;	/* pointer to "Picture Window" status */
	Register struct	primcnt	*pcp;	/* pointer to primitive counts */
	Register	int	lu;	/* logical unit number of "Picture Window" */
	Register	int	part;	/* dynamic part to display */

	lu = G_wtowt[wn];
	psp = (struct wpictur *)m_find(MR_WPICT, lu);
	ppdraw(wn, psp->p_bcol);

	/*
	 * Display the static part.
	 */
	dspgrph(wn, lu, &psp->p_stat, MR_STAT, psp->p_svsz, (char *)psp + psp->p_istr);

	/*
	 * Display the lastly computed dynamic part.
	 */
	if (psp->p_dynprt == D_PART1) {
		pcp = &psp->p_dyn1;	/* dynamic part 1 */
		part = MR_DYN1;
	}
	else {
		pcp = &psp->p_dyn2;	/* dynamic part 2 */
		part = MR_DYN2;
	}
	dspgrph(wn, lu, pcp, part, psp->p_svsz, (char *)psp + psp->p_istr);
	v_edraw();

	return;
}	/* end of redpict() */



/*
 * Come here when one of the Picture Data Programs has died.
 */

childead()
{
	Register	int	i;		/* counter */
	Register	int	pid;		/* process id. */
	Register struct	pdpstat	*pdp;		/* pointer to P.D.P. data */
	int			s;		/* wait status */
	extern		int	errno;

	/*
	 * First find out the process id. of the dead process.
	 */
	while ((pid = wait(&s)) < 0 && errno == -(EINTR))
		;
	signal(SIGCLD, childead);
	if (pid > 0) {

		/*
		 * Mark the process as dead.
		 */
		pdp = &G_pwstat[0];
		i = MAXWINS;
		do {
			if (pdp->ps_pid == pid) {
				pdp->ps_pid = -pdp->ps_pid;
				break;
			}
			pdp++;
		} while (--i > 0);
		G_cld = YES;
	}

	return;
}	/* end of childead() */



/*
 * This function removes the shared memory segments for all dead processes.
 */

fixdead()
{
	Register struct	pdpstat	*pdp1;	/* pointer to data about running P.D.P.'s */
	Register struct	pdpstat	*pdp2;	/* pointer to data about running P.D.P.'s */
	Register	int	i;	/* loop index */
	Register	int	j;	/* loop index */

	G_cld = NO;
	pdp1 = &G_pwstat[0];
	for (i = 0 ; i < MAXWINS ; i++) {
		if (G_oid[i] != 0 && G_wtype[i] == PICTWIN && pdp1->ps_pid < 0) {

			/*
			 * This process is dead. Remove the shared memory
			 * segment.
			 */
			shmctl(pdp1->ps_shmid, IPC_RMID, (struct shmid_ds *)NULL);

			/*
			 * Go through the rest in order to find other Picture
			 * Windows which uses the same P.D.P.
			 */
			pdp2 = pdp1;
			for (j = i + 1 ; j < MAXWINS ; j++) {
				pdp2++;
				if (G_oid[j] != 0 && G_wtype[j] == PICTWIN &&
				    pdp2->ps_pid == -pdp1->ps_pid) {
					pdp2->ps_pid = 0;
				}
			}
			pdp1->ps_pid = 0;
		}
		pdp1++;
	}

	return;
}	/* end of fixdead() */



/*
 * Come here when a signal is received saying that new Picture Data is present.
 */

datatrap()
{
	signal(SIGDATA, datatrap);
	G_pictdata = YES;

	return;
}	/* end of datatrap() */



/*
 * This function goes through all the shared memory segments and looks for new
 * picture data.
 */

getpdata()
{
	Register struct	pdpstat	*pdp1;	/* pointer to data about P.D.P.'s */
	Register struct	pdpstat	*pdp2;	/* pointer to data about P.D.P.'s */
	Register	char	*p;	/* pointer to attached memory */
	Register	int	j;	/* index */
	Register	int	i;	/* index */
	Register	double	*dptmp1;/* used to copy picture data */
	Register	double	*dptmp2;/* used to copy picture data */
	double			*dp;	/* pointer to new picture data */
	short			flag;	/* save of handshaking flag */
	char			*smattach();

	G_pictdata = NO;
	pdp1 = &G_pwstat[0];
	for (i = 0 ; i < MAXWINS ; i++) {
		if (G_oid[i] != 0 && G_wtype[i] == PICTWIN && pdp1->ps_pid > 0) {

			/*
			 * Attach the shared memory segment.
			 */
			if ((p = smattach(pdp1->ps_shmid)) != NULL) {
				if ((flag = ((struct com_mem *)p)->cm_flag) == D_PDPRDY) {

					/*
					 * New data exist, copy it to a buffer
					 * so we can detach the memory before
					 * interpreting the picture.
					 */
					dp = dptmp1 = (double *)(m_find(MR_WPICT, i) +
						      sizeof(struct wpictur));
					dptmp2 = (double *)(p + sizeof(struct com_mem));
					j = pdp1->ps_args;
					while (--j >= 0) {
						*dptmp1 = *dptmp2;
						dptmp1++;
						dptmp2++;
					}
					((struct com_mem *)p)->cm_flag = D_HNDRDY;
				}

				/*
				 * Detach the memory.
				 */
				shmdt(p);

				if (flag == D_PDPRDY) {

					/*
					 * New data exist here.
					 */
					pdp2 = pdp1;
					for (j = i ; j < MAXWINS ; j++) {
						if (G_oid[j] != 0 && G_wtype[j] == PICTWIN &&
						    pdp2->ps_pid > 0 && pdp1->ps_shmid == pdp2->ps_shmid) {

							/*
							 * Interprete this
							 * picture.
							 */
							intpict(j, dp);
						}
						pdp2++;
					}
				}
			}
		}
		pdp1++;
	}

	return;
}	/* end of getpdata() */



/*
 * This function is called when there are new measurement data for a
 * "Picture Window". The interpreter is called and the dynamic part is
 * updated in the window.
 */

intpict(lu, datap)
int	lu;		/* logical unit number for "Picture Window" */
double	*datap;		/* pointer to new measurement data */
{
	Register struct	wpictur	*psp;	/* pointer to internal "Picture Window" data */
	Register struct	primcnt	*pcpnew;/* pointer to new primitive counts */
	Register struct	primcnt	*pcpold;/* pointer to old primitive counts */
	Register	int	i;	/* loop index */
	Register	int	typnew;	/* new type (MR_DYN1 or MR_DYN2) */
	Register	int	typold;	/* old type (MR_DYN1 or MR_DYN2) */
	Register	int	dynprt;	/* new dynamic part type flag */
	struct		intpdat	ipd;	/* to hold data for the interpreter */
	struct		primcnt	diffpc;	/* to hold primitive difference counts */
	extern		int	errno;
	int			fpetrap();
	int			timeout();

	psp = (struct wpictur *)m_find(MR_WPICT, lu);
	if (psp->p_dynprt == D_PART1) {

		/*
		 * Dynamic part 1 was lastly used.
		 */
		pcpold = &psp->p_dyn1;
		pcpnew = &psp->p_dyn2;
		dynprt = D_PART2;
		typold = MR_DYN1;
		typnew = MR_DYN2;
	}
	else {

		/*
		 * Dynamic part 2 was lastly used.
		 */
		pcpold = &psp->p_dyn2;
		pcpnew = &psp->p_dyn1;
		dynprt = D_PART1;
		typold = MR_DYN2;
		typnew = MR_DYN1;
	}

	Lu = lu;
	Prcntp = pcpnew;
	Type = typnew;
	Svsz = psp->p_svsz;
	pcpnew->pc_dot = 0;
	pcpnew->pc_paint = 0;
	pcpnew->pc_str = 0;
	pcpnew->pc_line = 0;
	pcpnew->pc_box = 0;
	pcpnew->pc_fbox = 0;
	pcpnew->pc_ellip = 0;

	/*
	 * Compute data for the interpreter.
	 */
	ipd.id_pdyn = (pseudoc *)((char *)psp + psp->p_idyn);
	ipd.id_pinf = (struct pictdat *)((char *)psp + psp->p_ipi);
	ipd.id_const = (double *)((char *)psp + psp->p_ic);
	ipd.id_str = (char *)((char *)psp + psp->p_istr);
	ipd.id_loc = (double *)((char *)psp + psp->p_iloc);
	ipd.id_astk = (double *)((char *)psp + psp->p_ias);
	ipd.id_lstk = (char *)((char *)psp + psp->p_ils);
	ipd.id_sargs = (double *)((char *)psp + psp->p_isarg);
	ipd.id_rpict = (struct pictdat *)((char *)psp + psp->p_irp);
	ipd.id_data = datap;
	ipd.id_xsize = psp->p_virt.s_x;
	ipd.id_ysize = psp->p_virt.s_y;

	/*
	 * Set up things so we can trap floating point errors.
	 * Also set up a timeout to take care of infinite loops in the
	 * pseudo code.
	 */
	signal(SIGFPE, fpetrap);
	Intperr = OK;
	errno = 0;
	signal(SIGALRM, timeout);
	alarm(5);

	/*
	 * Now we are ready to call the interpreter.
	 */
	i = i_interprete(&ipd);

	/*
	 * Restore the signals.
	 */
	alarm(0);
	signal(SIGFPE, SIG_DFL);
	signal(SIGALRM, SIG_DFL);

	if (i != 0) {

		/*
		 * Error, keep the old primitives.
		 */
		for (i = 0 ; i < MRP_CNT ; i++) {
			m_free(typnew + i, lu);
		}
	}
	else {
		psp->p_dynprt = dynprt;

		/*
		 * Find out which parts of the old primitives that must be
		 * removed.
		 */
		diffpc.pc_dot = 0;
		diffpc.pc_paint = 0;
		diffpc.pc_str = 0;
		diffpc.pc_line = 0;
		diffpc.pc_box = 0;
		diffpc.pc_fbox = 0;
		diffpc.pc_ellip = 0;
		Prcntp = &diffpc;
		Type = MR_PDIFF;
		rmfind(typnew, pcpnew, typold, pcpold, psp->p_svsz, (int)psp->p_bcol, lu);

		/*
		 * Remove the old primitives and then display the new ones.
		 */
		ppdraw(psp->p_wn, psp->p_bcol);
		dspgrph(psp->p_wn, lu, &diffpc, MR_PDIFF, psp->p_svsz, (char *)psp + psp->p_istr);
		dspgrph(psp->p_wn, lu, pcpnew, typnew, psp->p_svsz, (char *)psp + psp->p_istr);
		v_edraw();

		/*
		 * Free the old primitive lists and the temporary lists used
		 * to hold which parts of the old primitives that must be
		 * removed.
		 */
		for (i = 0 ; i < MRP_CNT ; i++) {
			m_free(typold + i, lu);
			m_free(MR_PDIFF + i, lu);
		}
	}

	return;
}	/* end of intpict() */



/*
 * Function used to trap floating point errors.
 */

fpetrap()
{
	signal(SIGFPE, fpetrap);
	Intperr = ERROR;	/* set error flag */

	return;
}	/* end of fpetrap() */



/*
 * Function used to trap the alarm signal if a timeout occurs.
 */

timeout()
{
	signal(SIGALRM, timeout);
	Intperr = ERROR;	/* set error flag */

	return;
}	/* end of timeout() */



/*
 * This function computes which parts of the old primitives that must be
 * removed before displaying the new ones.
 */

#define		DOTOLD		((struct dotpr *)ppold)
#define		DOTNEW		((struct dotpr *)ppnew)
#define		PNTOLD		((struct paintpr *)ppold)
#define		PNTNEW		((struct paintpr *)ppnew)
#define		STROLD		((struct strpr *)ppold)
#define		STRNEW		((struct strpr *)ppnew)
#define		LINOLD		((struct linepr *)ppold)
#define		LINNEW		((struct linepr *)ppnew)
#define		BOXOLD		((struct boxpr *)ppold)
#define		BOXNEW		((struct boxpr *)ppnew)
#define		FBXOLD		((struct fboxpr *)ppold)
#define		FBXNEW		((struct fboxpr *)ppnew)
#define		ELPOLD		((struct ellippr *)ppold)
#define		ELPNEW		((struct ellippr *)ppnew)

rmfind(typnew, pcpnew, typold, pcpold, svsz, bcol, lu)
int		typnew;		/* new type (MR_DYN1 or MR_DYN2) */
struct	primcnt	*pcpnew;	/* pointer to new primitive counts */
int		typold;		/* old type (MR_DYN1 or MR_DYN2) */
struct	primcnt	*pcpold;	/* pointer to old primitive counts */
int		svsz;		/* size of each string entry */
int		bcol;		/* background colour in the window */
int		lu;		/* logical unit number for the window */
{
	Register char	*ppnew;		/* pointer to new primitive data */
	Register char	*ppold;		/* pointer to old primitive data */
	Register int	nnew;		/* new primitives counter */
	Register int	nold;		/* old primitives counter */
	Register int	cntnew;		/* new primitives count */
	Register int	cntold;		/* old primitives count */
	Register char	*pnew;		/* pointer to start of memory block for new primitives */
	Register char	*pold;		/* pointer to start of memory block for old primitives */
	Register double	*dpnew;		/* pointer to new string values */
	Register double	*dpold;		/* pointer to old string values */
	Register int	cnt;		/* counter */

	/*
	 * Find out which of the old dot primitives that must be removed.
	 */
	pold = m_find(typold + MRO_DOT, lu);
	cntold = pcpold->pc_dot;
	while (cntold > 0) {
		ppold = pold;
		nold = PRIMBLK;
		if (nold > cntold) {
			nold = cntold;
		}
		cntold -= nold;
		do {
			pnew = m_find(typnew + MRO_DOT, lu);
			cntnew = pcpnew->pc_dot;
			while (cntnew > 0) {
				ppnew = pnew;
				nnew = PRIMBLK;
				if (nnew > cntnew) {
					nnew = cntnew;
				}
				cntnew -= nnew;
				do {
					if (DOTNEW->dp_x == DOTOLD->dp_x && DOTNEW->dp_y == DOTOLD->dp_y) {

						/*
						 * We do not need to remove
						 * this old dot.
						 */
						goto nrdot;
					}
					ppnew += sizeof(struct dotpr);
				} while (--nnew > 0);
				pnew = m_fnext(pnew);
			}

			/*
			 * Remove the old dot.
			 */
			ui_pdot(DOTOLD->dp_x, DOTOLD->dp_y, bcol);
nrdot:
			ppold += sizeof(struct dotpr);
		} while (--nold > 0);
		pold = m_fnext(pold);
	}

	/*
	 * The old paint primitives are very difficult to remove, so skip
	 * this.
	 */

	/*
	 * Find out which of the old string primitives that must be removed.
	 */
	pold = m_find(typold + MRO_STR, lu);
	cntold = pcpold->pc_str;
	while (cntold > 0) {
		ppold = pold;
		nold = PRIMBLK;
		if (nold > cntold) {
			nold = cntold;
		}
		cntold -= nold;
		do {
			pnew = m_find(typnew + MRO_STR, lu);
			cntnew = pcpnew->pc_str;
			while (cntnew > 0) {
				ppnew = pnew;
				nnew = PRIMBLK;
				if (nnew > cntnew) {
					nnew = cntnew;
				}
				cntnew -= nnew;
				do {
					if (STRNEW->sp_x == STROLD->sp_x && STRNEW->sp_y == STROLD->sp_y &&
					    STRNEW->sp_font == STROLD->sp_font &&
					    STRNEW->sp_index == STROLD->sp_index &&
					    STRNEW->sp_vcnt == STROLD->sp_vcnt) {

						/*
						 * Check if all the values are
						 * identical.
						 */
						dpold = (double *)(ppold + sizeof(struct strpr));
						dpnew = (double *)(ppnew + sizeof(struct strpr));
						cnt = STRNEW->sp_vcnt;
						while (--cnt >= 0) {
							if (*dpold != *dpnew) {
								goto rstr;
							}
							dpold++;
							dpnew++;
						}

						/*
						 * We do not need to remove
						 * this old string.
						 */
						goto nrstr;
					}
rstr:
					ppnew += svsz;
				} while (--nnew > 0);
				pnew = m_fnext(pnew);
			}

			/*
			 * Remove the old string.
			 */
			if (STROLD->sp_flag != NO) {
				ui_pfillbox(STROLD->sp_x, STROLD->sp_y, STROLD->sp_x2, STROLD->sp_y2, bcol);
			}
nrstr:
			ppold += svsz;
		} while (--nold > 0);
		pold = m_fnext(pold);
	}

	/*
	 * Find things to remove in the old line primitives.
	 */
	pold = m_find(typold + MRO_LINE, lu);
	cntold = pcpold->pc_line;
	while (cntold > 0) {
		ppold = pold;
		nold = PRIMBLK;
		if (nold > cntold) {
			nold = cntold;
		}
		cntold -= nold;
		do {
			pnew = m_find(typnew + MRO_LINE, lu);
			cntnew = pcpnew->pc_line;
			while (cntnew > 0) {
				ppnew = pnew;
				nnew = PRIMBLK;
				if (nnew > cntnew) {
					nnew = cntnew;
				}
				cntnew -= nnew;
				do {
					if (LINOLD->lp_x1 == LINOLD->lp_x2 &&
					    LINNEW->lp_x1 == LINNEW->lp_x2) {
						if (LINNEW->lp_x1 == LINOLD->lp_x1 &&
						    LINNEW->lp_y1 <= LINOLD->lp_y2 &&
						    LINNEW->lp_y2 >= LINOLD->lp_y1) {

							/*
							 * These two lines
							 * overlappes each
							 * other.
							 */
							if (LINNEW->lp_y1 > LINOLD->lp_y1) {
								ui_pline(LINOLD->lp_x1, LINOLD->lp_y1,
									 LINOLD->lp_x2, LINNEW->lp_y1 - 1,
									 bcol);
							}
							if (LINNEW->lp_y2 < LINOLD->lp_y2) {
								ui_pline(LINOLD->lp_x1, LINNEW->lp_y2 + 1,
									 LINOLD->lp_x2, LINOLD->lp_y2, bcol);
							}
							goto nrline;
						}
					}
					else if (LINOLD->lp_y1 == LINOLD->lp_y2 &&
						 LINNEW->lp_y1 == LINNEW->lp_y2) {
						if (LINNEW->lp_y1 == LINOLD->lp_y1 &&
						    LINNEW->lp_x1 <= LINOLD->lp_x2 &&
						    LINNEW->lp_x2 >= LINOLD->lp_x1) {

							/*
							 * These two lines
							 * overlappes each
							 * other.
							 */
							if (LINNEW->lp_x1 > LINOLD->lp_x1) {
								ui_pline(LINOLD->lp_x1, LINOLD->lp_y1,
									 LINNEW->lp_x1 - 1, LINOLD->lp_y2,
									 bcol);
							}
							if (LINNEW->lp_x2 < LINOLD->lp_x2) {
								ui_pline(LINNEW->lp_x2 + 1, LINOLD->lp_y1,
									 LINOLD->lp_x2, LINOLD->lp_y2, bcol);
							}
							goto nrline;
						}
					}
					else if (LINNEW->lp_x1 == LINOLD->lp_x1 &&
						 LINNEW->lp_y1 == LINOLD->lp_y1 &&
						 LINNEW->lp_x2 == LINOLD->lp_x2 &&
						 LINNEW->lp_y2 == LINOLD->lp_y2) {

						/*
						 * Identical lines, we do not
						 * need to remove the old one.
						 */
						goto nrline;
					}
					ppnew += sizeof(struct linepr);
				} while (--nnew > 0);
				pnew = m_fnext(pnew);
			}

			/*
			 * Remove the old line.
			 */
			ui_pline(LINOLD->lp_x1, LINOLD->lp_y1, LINOLD->lp_x2, LINOLD->lp_y2, bcol);
nrline:
			ppold += sizeof(struct linepr);
		} while (--nold > 0);
		pold = m_fnext(pold);
	}

	/*
	 * Find out which of the old box primitives that must be removed.
	 */
	pold = m_find(typold + MRO_BOX, lu);
	cntold = pcpold->pc_box;
	while (cntold > 0) {
		ppold = pold;
		nold = PRIMBLK;
		if (nold > cntold) {
			nold = cntold;
		}
		cntold -= nold;
		do {
			pnew = m_find(typnew + MRO_BOX, lu);
			cntnew = pcpnew->pc_box;
			while (cntnew > 0) {
				ppnew = pnew;
				nnew = PRIMBLK;
				if (nnew > cntnew) {
					nnew = cntnew;
				}
				cntnew -= nnew;
				do {
					if (BOXOLD->bp_x1 == BOXNEW->bp_x1 &&
					    BOXOLD->bp_y1 == BOXNEW->bp_y1 &&
					    BOXOLD->bp_x2 == BOXNEW->bp_x2 &&
					    BOXOLD->bp_y2 == BOXNEW->bp_y2) {

						/*
						 * This box does not have to
						 * be removed.
						 */
						goto nrbox;
					}
					ppnew += sizeof(struct boxpr);
				} while (--nnew > 0);
				pnew = m_fnext(pnew);
			}
			ui_pbox(BOXOLD->bp_x1, BOXOLD->bp_y1, BOXOLD->bp_x2, BOXOLD->bp_y2, bcol);
nrbox:
			ppold += sizeof(struct boxpr);
		} while (--nold > 0);
		pold = m_fnext(pold);
	}

	/*
	 * Find out which parts of the old fillbox primitives that must be
	 * removed.
	 */
	pold = m_find(typold + MRO_FBOX, lu);
	cntold = pcpold->pc_fbox;
	while (cntold > 0) {
		ppold = pold;
		nold = PRIMBLK;
		if (nold > cntold) {
			nold = cntold;
		}
		cntold -= nold;
		do {
			pnew = m_find(typnew + MRO_FBOX, lu);
			cntnew = pcpnew->pc_fbox;
			while (cntnew > 0) {
				ppnew = pnew;
				nnew = PRIMBLK;
				if (nnew > cntnew) {
					nnew = cntnew;
				}
				cntnew -= nnew;
				do {
					if (FBXNEW->fp_x1 <= FBXOLD->fp_x2 &&
					    FBXNEW->fp_x2 >= FBXOLD->fp_x1 &&
					    FBXNEW->fp_y1 <= FBXOLD->fp_y2 &&
					    FBXNEW->fp_y2 >= FBXOLD->fp_y1) {

						/*
						 * These two fillbox primitives
						 * overlappes each other.
						 */
						if (FBXNEW->fp_x1 > FBXOLD->fp_x1) {
							ui_pfillbox(FBXOLD->fp_x1, FBXOLD->fp_y1,
								    FBXNEW->fp_x1 - 1, FBXOLD->fp_y2, bcol);
							FBXOLD->fp_x1 = FBXNEW->fp_x1;
						}
						if (FBXNEW->fp_x2 < FBXOLD->fp_x2) {
							ui_pfillbox(FBXNEW->fp_x2 + 1, FBXOLD->fp_y1,
								    FBXOLD->fp_x2, FBXOLD->fp_y2, bcol);
							FBXOLD->fp_x2 = FBXNEW->fp_x2;
						}
						if (FBXNEW->fp_y1 > FBXOLD->fp_y1) {
							ui_pfillbox(FBXOLD->fp_x1, FBXOLD->fp_y1,
								    FBXOLD->fp_x2, FBXNEW->fp_y1 - 1, bcol);
						}
						if (FBXNEW->fp_y2 < FBXOLD->fp_y2) {
							ui_pfillbox(FBXOLD->fp_x1, FBXNEW->fp_y2 + 1,
								    FBXOLD->fp_x2, FBXOLD->fp_y2, bcol);
						}
						goto nrfbox;
					}
					ppnew += sizeof(struct fboxpr);
				} while (--nnew > 0);
				pnew = m_fnext(pnew);
			}

			/*
			 * Remove the old fillbox primitive.
			 */
			ui_pfillbox(FBXOLD->fp_x1, FBXOLD->fp_y1, FBXOLD->fp_x2, FBXOLD->fp_y2, bcol);
nrfbox:
			ppold += sizeof(struct fboxpr);
		} while (--nold > 0);
		pold = m_fnext(pold);
	}

	/*
	 * Find out which of the old ellipse primitives that must be removed.
	 */
	pold = m_find(typold + MRO_ELLP, lu);
	cntold = pcpold->pc_ellip;
	while (cntold > 0) {
		ppold = pold;
		nold = PRIMBLK;
		if (nold > cntold) {
			nold = cntold;
		}
		cntold -= nold;
		do {
			pnew = m_find(typnew + MRO_ELLP, lu);
			cntnew = pcpnew->pc_ellip;
			while (cntnew > 0) {
				ppnew = pnew;
				nnew = PRIMBLK;
				if (nnew > cntnew) {
					nnew = cntnew;
				}
				cntnew -= nnew;
				do {
					if (ELPOLD->ep_xc == ELPNEW->ep_xc &&
					    ELPOLD->ep_yc == ELPNEW->ep_yc &&
					    ELPOLD->ep_xs == ELPNEW->ep_xs &&
					    ELPOLD->ep_ys == ELPNEW->ep_ys) {

						/*
						 * We does not need to remove
						 * the old ellipse.
						 */
						goto nrellip;
					}
					ppnew += sizeof(struct ellippr);
				} while (--nnew > 0);
				pnew = m_fnext(pnew);
			}

			/*
			 * Remove the old ellipse.
			 */
			ui_pellipse(ELPOLD->ep_xc, ELPOLD->ep_yc, ELPOLD->ep_xs, ELPOLD->ep_ys, bcol);
nrellip:
			ppold += sizeof(struct ellippr);
		} while (--nold > 0);
		pold = m_fnext(pold);
	}

	return;
}	/* end of rmfind() */



/*
 * This function attaches the specified shared memory segment just above
 * the end of the currently allocated memory. Note that no memory allocation
 * is allowed until the memory segment has been detached using shmdt().
 * A pointer to the attached memory is returned or NULL if we fail.
 */

char *
smattach(shmid)
int	shmid;		/* shared memory identifier */
{
	Register char	*p;	/* pointer to attached memory segment */
	char		*shmat();

	if ((int)(p = shmat(shmid, (char *)NULL, 0)) < 0) {
		return((char *)NULL);
	}

	return(p);
}	/* end of smattach() */



/*
 * Prepare for drawing in a "Picture Window". To end drawing, use the WDI
 * function v_edraw().
 */

ppdraw(wn, bcol)
int	wn;		/* WDI window number */
int	bcol;		/* background colour of the window */
{
	Bcol = bcol;

	/*
	 * Set up a pointer to the colour map table for the window.
	 */
	if ((G_ccmtp = (struct colmap *)m_find(MR_COLMAP, G_wtowt[wn])) == NULL) {
		G_ccmtp = &G_cmt;	/* use global colour map table */
	}
	v_pdraw(wn);

	return;
}	/* end of ppdraw() */



/*
 * This function displays all graphic primitives for a window of a certain
 * type (MR_STAT, MR_DYN1, MR_DYN2, or MR_PDIFF).
 */

dspgrph(wn, lu, pcp, type, svsz, strp)
int		wn;		/* WDI window number */
int		lu;		/* logical unit number of "Picture Window" */
struct	primcnt	*pcp;		/* pointer to primitive counts */
int		type;		/* type of primitives */
int		svsz;		/* size of one string entry */
char		*strp;		/* pointer to string table */
{
	Register	char	*pp;	/* pointer to primitive data */
	Register	int	cnt2;	/* counter */
	Register	col_t	fcol;	/* last used colour */
	Register	col_t	fcol2;	/* new colour */
	Register	int	cnt1;	/* counter */
	Register	char	*p;	/* pointer to start of memory block */
	Register	int	len;	/* length of value string */
	Register struct	ichrgen	*cgenp;	/* pointer to font data */
	char			frmtbuf[MAXSFBUF];	/* string format buffer */

	/*
	 * Start by setting the foreground colour to a known value.
	 */
	fcol = 0;
	v_sfcolr((col_t)0);

	/*
	 * Display all the dot primitives.
	 */
	cnt1 = pcp->pc_dot;
	p = m_find(type + MRO_DOT, lu);
	while (cnt1 > 0) {
		pp = p;
		cnt2 = PRIMBLK;
		if (cnt2 > cnt1) {
			cnt2 = cnt1;
		}
		cnt1 -= cnt2;
		do {
			fcol2 = G_ccmtp->cm_tbl[((struct dotpr *)pp)->dp_col];
			if (fcol != fcol2) {
				fcol = fcol2;
				v_sfcolr(fcol);
			}
			v_dot(((struct dotpr *)pp)->dp_x, ((struct dotpr *)pp)->dp_y);
			pp += sizeof(struct dotpr);
		} while (--cnt2 > 0);
		p = m_fnext(p);
	}

	/*
	 * Display all the string primitives.
	 */
	cnt1 = pcp->pc_str;
	p = m_find(type + MRO_STR, lu);
	while (cnt1 > 0) {
		pp = p;
		cnt2 = PRIMBLK;
		if (cnt2 > cnt1) {
			cnt2 = cnt1;
		}
		cnt1 -= cnt2;
		do {
			((struct strpr *)pp)->sp_flag = NO;
			if (pldfont(((struct strpr *)pp)->sp_font, wn) == OK) {

				/*
				 * The font is present.
				 */
				fcol2 = G_ccmtp->cm_tbl[((struct strpr *)pp)->sp_col];
				if (fcol != fcol2) {
					fcol = fcol2;
					v_sfcolr(fcol);
				}
				len = sformat(strp + ((struct strpr *)pp)->sp_index,
					      ((struct strpr *)pp)->sp_vcnt,
					      (double *)(pp + sizeof(struct strpr)),
					      &frmtbuf[0], MAXSFBUF);
				v_gswrit(((struct isymgen *)m_find(MR_GFONT,
					 ((struct strpr *)pp)->sp_font))->is_sgn,
					 (unsigned char *)&frmtbuf[0], len,
					 ((struct strpr *)pp)->sp_x,
					 ((struct strpr *)pp)->sp_y, 9, 14, 0);

				/*
				 * Compute the upper right corner of the area
				 * occupied by the string.
				 */
/*
				cgenp = &G_cgen[((struct strpr *)pp)->sp_font];
				((struct strpr *)pp)->sp_x2 = ((struct strpr *)pp)->sp_x +
							      len * cgenp->ic_head.cg_xfbs - 1;
				((struct strpr *)pp)->sp_y2 = ((struct strpr *)pp)->sp_y +
							      cgenp->ic_head.cg_yfbs - 1;
*/
				((struct strpr *)pp)->sp_x2 = ((struct strpr *)pp)->sp_x + len * 9 - 1;
				((struct strpr *)pp)->sp_y2 = ((struct strpr *)pp)->sp_y + 14 - 1;
				((struct strpr *)pp)->sp_flag = YES;
			}
			pp += svsz;
		} while (--cnt2 > 0);
		p = m_fnext(p);
	}

	/*
	 * Display all the line primitives.
	 */
	cnt1 = pcp->pc_line;
	p = m_find(type + MRO_LINE, lu);
	while (cnt1 > 0) {
		pp = p;
		cnt2 = PRIMBLK;
		if (cnt2 > cnt1) {
			cnt2 = cnt1;
		}
		cnt1 -= cnt2;
		do {
			fcol2 = G_ccmtp->cm_tbl[((struct linepr *)pp)->lp_col];
			if (fcol != fcol2) {
				fcol = fcol2;
				v_sfcolr(fcol);
			}
			v_line(((struct linepr *)pp)->lp_x1, ((struct linepr *)pp)->lp_y1,
			       ((struct linepr *)pp)->lp_x2, ((struct linepr *)pp)->lp_y2);
			pp += sizeof(struct linepr);
		} while (--cnt2 > 0);
		p = m_fnext(p);
	}

	/*
	 * Display all the box primitives.
	 */
	cnt1 = pcp->pc_box;
	p = m_find(type + MRO_BOX, lu);
	while (cnt1 > 0) {
		pp = p;
		cnt2 = PRIMBLK;
		if (cnt2 > cnt1) {
			cnt2 = cnt1;
		}
		cnt1 -= cnt2;
		do {
			fcol2 = G_ccmtp->cm_tbl[((struct boxpr *)pp)->bp_col];
			if (fcol != fcol2) {
				fcol = fcol2;
				v_sfcolr(fcol);
			}
			v_rect(((struct boxpr *)pp)->bp_x1, ((struct boxpr *)pp)->bp_y1,
			       ((struct boxpr *)pp)->bp_x2, ((struct boxpr *)pp)->bp_y2);
			pp += sizeof(struct boxpr);
		} while (--cnt2 > 0);
		p = m_fnext(p);
	}

	/*
	 * Display all the fillbox primitives.
	 */
	cnt1 = pcp->pc_fbox;
	p = m_find(type + MRO_FBOX, lu);
	while (cnt1 > 0) {
		pp = p;
		cnt2 = PRIMBLK;
		if (cnt2 > cnt1) {
			cnt2 = cnt1;
		}
		cnt1 -= cnt2;
		do {
			fcol2 = G_ccmtp->cm_tbl[((struct fboxpr *)pp)->fp_col];
			if (fcol != fcol2) {
				fcol = fcol2;
				v_sfcolr(fcol);
			}
			v_fill(((struct fboxpr *)pp)->fp_x1, ((struct fboxpr *)pp)->fp_y1,
			       ((struct fboxpr *)pp)->fp_x2, ((struct fboxpr *)pp)->fp_y2);
			pp += sizeof(struct fboxpr);
		} while (--cnt2 > 0);
		p = m_fnext(p);
	}

	/*
	 * Display all the ellipse primitives.
	 */
	cnt1 = pcp->pc_ellip;
	p = m_find(type + MRO_ELLP, lu);
	while (cnt1 > 0) {
		pp = p;
		cnt2 = PRIMBLK;
		if (cnt2 > cnt1) {
			cnt2 = cnt1;
		}
		cnt1 -= cnt2;
		do {
			fcol2 = G_ccmtp->cm_tbl[((struct ellippr *)pp)->ep_col];
			if (fcol != fcol2) {
				fcol = fcol2;
				v_sfcolr(fcol);
			}
			v_ellip(((struct ellippr *)pp)->ep_xc, ((struct ellippr *)pp)->ep_yc,
				((struct ellippr *)pp)->ep_xs * ((struct ellippr *)pp)->ep_xs,
				((struct ellippr *)pp)->ep_ys * ((struct ellippr *)pp)->ep_ys,
				((struct ellippr *)pp)->ep_xs);
			pp += sizeof(struct ellippr);
		} while (--cnt2 > 0);
		p = m_fnext(p);
	}

	/*
	 * Display all the paint primitives.
	 */
	cnt1 = pcp->pc_paint;
	p = m_find(type + MRO_PNT, lu);
	while (cnt1 > 0) {
		pp = p;
		cnt2 = PRIMBLK;
		if (cnt2 > cnt1) {
			cnt2 = cnt1;
		}
		cnt1 -= cnt2;
		do {
			fcol2 = G_ccmtp->cm_tbl[((struct paintpr *)pp)->pp_col];
			if (fcol != fcol2) {
				fcol = fcol2;
				v_sfcolr(fcol);
			}

			/*
			 * Temporary set the background colour equal to the
			 * foreground. This prevents the v_paint() function
			 * to regard the original background colour as an
			 * edge colour.
			 */
			v_sbcolr(fcol);
			v_paint(((struct paintpr *)pp)->pp_x, ((struct paintpr *)pp)->pp_y, Bcol, 1);
			v_sbcolr(Bcol);		/* restore */
			pp += sizeof(struct paintpr);
		} while (--cnt2 > 0);
		p = m_fnext(p);
	}

	return;
}	/* end of dspgrph() */



/*
 * This function is used by a picture window when it wants to load a graphic
 * symbol font.
 * Note that this function supposes the font number to be legal.
 * OK is returned if the loading was successful or the font was already loaded,
 * otherwise ERROR.
 */

int
pldfont(fn, wn)
int	fn;		/* font number */
int	wn;		/* WDI window number */
{
	Register struct	isymgen	*sgenp;	/* pointer to font data header */
	Register	char	*p;	/* pointer to font data */
	Register	int	tmp1;	/* temporary */
	Register	int	tmp2;	/* temporary */
	Register	int	fd;	/* file descriptor */
	gsymghd			ghd;	/* graphic symbol generator header */

	if ((sgenp = (struct isymgen *)m_find(MR_GFONT, fn)) != NULL) {
		sgenp->is_use[wn] = 1;
		return(OK);
	}

	/*
	 * The font is not loaded from file.
	 */
	if ((sgenp = (struct isymgen *)m_alloc((long)sizeof(struct isymgen), MR_GFONT, fn)) == NULL) {
		return(ERROR);
	}
	sgenp->is_fno = fn;
	p = &sgenp->is_use[0];
	tmp1 = MAXWINS;
	do {
		*p++ = 0;
	} while (--tmp1 > 0);
	sgenp->is_use[wn] = 1;

	if ((fd = pfntopen(fn)) < 0) {
		goto error4;		/* failed to open */
	}
	if (sigread(fd, (char *)&sgenp->is_head, sizeof(struct gsymgen)) != sizeof(struct gsymgen) ||
	    sgenp->is_head.gs_magic != GS_MAGIC) {
		goto error3;		/* failed to read header */
	}

	/*
	 * Define the symbol generator.
	 */
	ghd.gsg_csz = sgenp->is_head.gs_csz;
	ghd.gsg_min = sgenp->is_head.gs_min;
	ghd.gsg_max = sgenp->is_head.gs_max;
	v_edraw();
	if ((sgenp->is_sgn = v_gdefsg(&ghd)) < 0) {
		goto error2;		/* failed to define generator */
	}

	/*
	 * Compute the number of bytes to load from file (character bitmaps).
	 */
	tmp1 = sgenp->is_head.gs_max - sgenp->is_head.gs_min + 1;
	tmp2 = tmp1 * sizeof(int) + sgenp->is_head.gs_csz * sizeof(pix_d);

	/*
	 * Now load the bitmaps for the font boxes.
	 */
	if ((p = m_alloc((long)(tmp2 + 2), MR_TEMP, 0)) == NULL) {
		goto error1;
	}
	if (sigread(fd, p, tmp2 + 2) != tmp2) {
		m_free(MR_TEMP, 0);
		goto error1;
	}

	/*
	 * Define the character bitmaps.
	 */
	if (v_defgsym(sgenp->is_sgn, (int *)p, (pix_d *)((int *)p + tmp1)) < 0) {
		m_free(MR_TEMP, 0);
		goto error1;
	}
	m_free(MR_TEMP, 0);
	v_pdraw(wn);

	/*
	 * Close the file and return.
	 */
	close(fd);
	return(OK);

error1:
	v_gfresg(sgenp->is_sgn);
	sgenp->is_sgn = -1;
error2:
	v_pdraw(wn);
error3:
	close(fd);
error4:
	m_free(MR_GFONT, fn);

	return(ERROR);
}	/* end of pldfont() */



/*
 * This function should be called each time a picture window is closed in
 * order to free all graphic fonts which have not been used by any of the
 * remaining windows.
 */

gfreefont(wn)
int	wn;	/* WDI window number for the window being closed */
{
	Register struct	isymgen	*sgenp;	/* pointer to graphic font data header */
	Register	char	*p;	/* pointer used for various purposes */
	Register	char	cllct;	/* used to check if any window have used a font */
	Register	int	i;	/* counter */

	sgenp = (struct isymgen *)m_fall(MR_GFONT);
	while (sgenp != NULL) {
		sgenp->is_use[wn] = 0;
		i = MAXWINS;
		p = &sgenp->is_use[0];
		cllct = 0;
		do {
			cllct |= *p++;
		} while (--i > 0);
		if (cllct == 0) {

			/*
			 * Tell the WDI to free the font.
			 * This should never fail. However in order to avoid
			 * that the handler grows all the time, check that we
			 * really succeeded to free the font.
			 */
			if (v_gfresg(sgenp->is_sgn) < 0) {
				cllct = 1;
			}
		}
		p = (char *)sgenp;	/* remember the pointer */
		sgenp = (struct isymgen *)m_fanext(p);
		if (cllct == 0) {
			m_free1(p);
		}
	}

	return;
}	/* end of gfreefont() */



/*
 * This function opens the graphic symbol font file corresponding to the
 * given font number.
 */

int
pfntopen(fn)
int	fn;	/* graphic symbol font number */
{
	Register char	*cp1;	/* pointer to start of file name */
	Register char	*cp2;	/* used to construct file name */

	/*
	 * Construct the font file name.
	 */
	cp1 = GSGENAME;
	cp2 = cp1 + GSGENLEN;
	*(cp2 + 2) = '0';
	*(cp2 + 3) = '0';
	*(cp2 + 4) = '0';
	do {
		*--cp2 = fn % 10 + '0';
	} while ((fn /= 10) > 0);

	return(open(cp1, 0));
}	/* end of pfntopen() */



/*
 * This function is called by the interpreter to check if any floating point
 * errors or if the timeout has been activated.
 * A zero value is returned if no errors, otherwise a non-zero value.
 */

int
ui_echk()
{
	extern	int	errno;

	if (Intperr != OK || errno != 0) {
		return(1);	/* an error has occured */
	}

	return(0);		/* no error */
}	/* end of ui_echk() */



/*
 * This function is called by the Picture Interpreter when it has computed
 * a dot primitive.
 */

ui_pdot(x, y, col)
int	x;		/* x coordinate of dot */
int	y;		/* y coordinate of dot */
int	col;		/* colour */
{
	Register struct	dotpr	*dpp;	/* pointer to dot save structure */
	static	 struct	dotpr	*dppsav;/* save of next entry */

	if ((Prcntp->pc_dot % PRIMBLK) == 0) {

		/*
		 * We must allocate a new block of memory.
		 */
		if ((dppsav = (struct dotpr *)m_alloc((long)(PRIMBLK * sizeof(struct dotpr)),
		     Type + MRO_DOT, Lu)) == NULL) {
			return;		/* failed to allocate memory */
		}
	}
	Prcntp->pc_dot++;
	dpp = dppsav;
	dpp->dp_x = x;
	dpp->dp_y = y;
	dpp->dp_col = col;
	dppsav = dpp + 1;

	return;
}	/* end of ui_pdot() */



/*
 * This function is called by the Picture Interpreter when it has computed
 * a paint primitive.
 */

ui_ppaint(x, y, col)
int	x;		/* x coordinate of start of paint */
int	y;		/* y coordinate of start of paint */
int	col;		/* colour */
{
	Register struct	paintpr	*ppp;	/* pointer to paint save structure */
	static	 struct	paintpr	*pppsav;/* save of next entry */

	if ((Prcntp->pc_paint % PRIMBLK) == 0) {

		/*
		 * We must allocate a new block of memory.
		 */
		if ((pppsav = (struct paintpr *)m_alloc((long)(PRIMBLK * sizeof(struct paintpr)),
		     Type + MRO_PNT, Lu)) == NULL) {
			return;		/* failed to allocate memory */
		}
	}
	Prcntp->pc_paint++;
	ppp = pppsav;
	ppp->pp_x = x;
	ppp->pp_y = y;
	ppp->pp_col = col;
	pppsav = ppp + 1;

	return;
}	/* end of ui_ppaint() */



/*
 * This function is called by the Picture Interpreter when it has computed
 * a string primitive.
 */

ui_pstring(x, y, col, font, index, vcnt, vp)
int	x;		/* x coordinate of lower left corner of value */
int	y;		/* y coordinate of lower left corner of value */
int	col;		/* colour */
int	font;		/* character font to use */
int	index;		/* index to string */
int	vcnt;		/* value count */
double	*vp;		/* pointer to array of values */
{
	Register char	*spp;	/* pointer to string save structure */
	Register double	*vp2;	/* pointer to destination of values */
	static	 char	*sppsav;/* save of next entry */

	if ((Prcntp->pc_str % PRIMBLK) == 0) {

		/*
		 * We must allocate a new block of memory.
		 */
		if ((sppsav = m_alloc((long)(PRIMBLK * Svsz), Type + MRO_STR, Lu)) == NULL) {
			return;		/* failed to allocate memory */
		}
	}
	Prcntp->pc_str++;
	spp = sppsav;
	((struct strpr *)spp)->sp_x = x;
	((struct strpr *)spp)->sp_y = y;
	((struct strpr *)spp)->sp_col = col;
	((struct strpr *)spp)->sp_font = font;
	((struct strpr *)spp)->sp_index = index;
	((struct strpr *)spp)->sp_vcnt = vcnt;

	/*
	 * Copy the values.
	 */
	vp2 = (double *)(spp + sizeof(struct strpr));
	while (--vcnt >= 0) {
		*vp2 = *vp;
		vp2++;
		vp++;
	}

	sppsav = spp + Svsz;

	return;
}	/* end of ui_pstring() */



/*
 * This function is called by the Picture Interpreter when it has computed
 * a line primitive.
 */

ui_pline(x1, y1, x2, y2, col)
int	x1;		/* x coordinate of start of line */
int	y1;		/* y coordinate of start of line */
int	x2;		/* x coordinate of end of line */
int	y2;		/* y coordinate of end of line */
int	col;		/* colour */
{
	Register struct	linepr	*lpp;	/* pointer to line save structure */
	static	 struct	linepr	*lppsav;/* save of next entry */

	if ((Prcntp->pc_line % PRIMBLK) == 0) {

		/*
		 * We must allocate a new block of memory.
		 */
		if ((lppsav = (struct linepr *)m_alloc((long)(PRIMBLK * sizeof(struct linepr)),
		     Type + MRO_LINE, Lu)) == NULL) {
			return;		/* failed to allocate memory */
		}
	}
	Prcntp->pc_line++;
	lpp = lppsav;

	/*
	 * If x1 == x2 make y1 <= y2 or if y1 == y2 make x1 <= x2.
	 * If both x1 != x2 and y1 != y2 make x1 < x2.
	 */
	if ((pix_d)x1 == (pix_d)x2) {
		lpp->lp_x1 = lpp->lp_x2 = x1;
		if ((pix_d)y1 <= (pix_d)y2) {
			lpp->lp_y1 = y1;
			lpp->lp_y2 = y2;
		}
		else {
			lpp->lp_y1 = y2;
			lpp->lp_y2 = y1;
		}
	}
	else if ((pix_d)y1 == (pix_d)y2) {
		lpp->lp_y1 = lpp->lp_y2 = y1;
		if ((pix_d)x1 <= (pix_d)x2) {
			lpp->lp_x1 = x1;
			lpp->lp_x2 = x2;
		}
		else {
			lpp->lp_x1 = x2;
			lpp->lp_x2 = x1;
		}
	}
	else {
		if ((pix_d)x1 < (pix_d)x2) {
			lpp->lp_x1 = x1;
			lpp->lp_y1 = y1;
			lpp->lp_x2 = x2;
			lpp->lp_y2 = y2;
		}
		else {
			lpp->lp_x1 = x2;
			lpp->lp_y1 = y2;
			lpp->lp_x2 = x1;
			lpp->lp_y2 = y1;
		}
	}
	lpp->lp_col = col;
	lppsav = lpp + 1;

	return;
}	/* end of ui_pline() */



/*
 * This function is called by the Picture Interpreter when it has computed
 * a box primitive.
 */

ui_pbox(x1, y1, x2, y2, col)
int	x1;		/* x coordinate of corner 1 */
int	y1;		/* y coordinate of corner 1 */
int	x2;		/* x coordinate of corner 2 */
int	y2;		/* y coordinate of corner 2 */
int	col;		/* colour */
{
	Register struct	boxpr	*bpp;	/* pointer to box save structure */
	static	 struct	boxpr	*bppsav;/* save of next entry */

	if ((Prcntp->pc_box % PRIMBLK) == 0) {

		/*
		 * We must allocate a new block of memory.
		 */
		if ((bppsav = (struct boxpr *)m_alloc((long)(PRIMBLK * sizeof(struct boxpr)),
		     Type + MRO_BOX, Lu)) == NULL) {
			return;		/* failed to allocate memory */
		}
	}
	Prcntp->pc_box++;
	bpp = bppsav;

	/*
	 * Make sure that x1,y1 is the lower left corner and x2,y2 is the
	 * upper right corner.
	 */
	if ((pix_d)x1 <= (pix_d)x2) {
		bpp->bp_x1 = x1;
		bpp->bp_x2 = x2;
	}
	else {
		bpp->bp_x1 = x2;
		bpp->bp_x2 = x1;
	}
	if ((pix_d)y1 <= (pix_d)y2) {
		bpp->bp_y1 = y1;
		bpp->bp_y2 = y2;
	}
	else {
		bpp->bp_y1 = y2;
		bpp->bp_y2 = y1;
	}
	bpp->bp_col = col;
	bppsav = bpp + 1;

	return;
}	/* end of ui_pbox() */



/*
 * This function is called by the Picture Interpreter when it has computed
 * a fillbox primitive.
 */

ui_pfillbox(x1, y1, x2, y2, col)
int	x1;		/* x coordinate of corner 1 */
int	y1;		/* y coordinate of corner 1 */
int	x2;		/* x coordinate of corner 2 */
int	y2;		/* y coordinate of corner 2 */
int	col;		/* colour */
{
	Register struct	fboxpr	*fpp;	/* pointer to fillbox save structure */
	static	 struct	fboxpr	*fppsav;/* save of next entry */

	if ((Prcntp->pc_fbox % PRIMBLK) == 0) {

		/*
		 * We must allocate a new block of memory.
		 */
		if ((fppsav = (struct fboxpr *)m_alloc((long)(PRIMBLK * sizeof(struct fboxpr)),
		     Type + MRO_FBOX, Lu)) == NULL) {
			return;		/* failed to allocate memory */
		}
	}
	Prcntp->pc_fbox++;
	fpp = fppsav;

	/*
	 * Make sure that x1,y1 is the lower left corner and x2,y2 is the
	 * upper right corner.
	 */
	if ((pix_d)x1 <= (pix_d)x2) {
		fpp->fp_x1 = x1;
		fpp->fp_x2 = x2;
	}
	else {
		fpp->fp_x1 = x2;
		fpp->fp_x2 = x1;
	}
	if ((pix_d)y1 <= (pix_d)y2) {
		fpp->fp_y1 = y1;
		fpp->fp_y2 = y2;
	}
	else {
		fpp->fp_y1 = y2;
		fpp->fp_y2 = y1;
	}
	fpp->fp_col = col;
	fppsav = fpp + 1;

	return;
}	/* end of ui_pfillbox() */



/*
 * This function is called by the Picture Interpreter when it has computed
 * an ellipse primitive.
 */

ui_pellipse(xc, yc, xs, ys, col)
int	xc;		/* x coordinate of center */
int	yc;		/* y coordinate of center */
int	xs;		/* x size */
int	ys;		/* y size */
int	col;		/* colour */
{
	Register struct	ellippr	*epp;	/* pointer to ellipse save structure */
	static	 struct	ellippr	*eppsav;/* save of next entry */

	if ((Prcntp->pc_ellip % PRIMBLK) == 0) {

		/*
		 * We must allocate a new block of memory.
		 */
		if ((eppsav = (struct ellippr *)m_alloc((long)(PRIMBLK * sizeof(struct ellippr)),
		     Type + MRO_ELLP, Lu)) == NULL) {
			return;		/* failed to allocate memory */
		}
	}
	Prcntp->pc_ellip++;
	epp = eppsav;
	epp->ep_xc = xc;
	epp->ep_yc = yc;
	epp->ep_xs = xs;
	epp->ep_ys = ys;
	epp->ep_col = col;
	eppsav = epp + 1;

	return;
}	/* end of ui_pellipse() */

#endif PICTINT
