/* requests.c */

/*
 * This file contains functions to serve different type of requests for the
 * D-WindowC window handler.
 */

/* 1986-02-17, Peter Andersson, Dataindustrier DIAB AB */

/*
 * Functions in this file:
 *	openwin()
 *	closewin()
 *	iocntrl()
 *	writewin()
 *	readwin()
 *	cancelreq()
 */

#include	<signal.h>
#include	"../h/terminal.h"
#include	<mmr.h>
#include	<wdi.h>
#include	<wdidraw.h>
#include	<grphcard.h>
#include	<bmapdump.h>
#include	<sys/types.h>
#ifdef PICTINT
#include	<sys/dir.h>
#endif PICTINT
#include	<sys/termio.h>
#include	<sys/ioctl.h>
#include	<sys/stat.h>
#include	<dnix/ireq.h>
#include	<dnix/errno.h>
#include	<dnix/fcodes.h>
#include	"../h/defs.h"
#include	"../h/termtypes.h"
#include	"../h/structs.h"
#include	"../h/globals.h"
#include	"../h/dnixmacros.h"
#include	"../h/undefs.h"

#ifdef NOREGS
#define Register /* */
#else
#define Register register
#endif NOREGS



/*
 * Serve an open request.
 */

openwin()
{
	Register	int	lu;	/* lu number */
	Register	int	i;	/* loop index */
	Register struct	wtermin	*tsp;	/* pointer to window terminal status */
	Register	int	*oidp;	/* pointer to array of own id's */

#ifdef DO_NOT_CHECK
	if (G_rqst.ir_bc > 0) {

		/*
		 * File name given, this is not allowed.
		 */
		i = ENOENT;
	}
	else
#endif /* DO_NOT_CHECK */
	if (G_state == ST_SLEEP) {

		/*
		 * We are in a sleeping state. Go to the terminal state by
		 * opening a window occupying the whole screen.
		 */
		if ((tsp = (struct wtermin *)m_alloc((long)sizeof(struct wtermin), MR_WTERM, 0)) == NULL) {
			i = ENOMEM;	/* failed to allocate memory */
		}
		else {
			initrm1(tsp);	/* initialize the structure */
#ifdef PICTINT
			G_wtype[0] = TERMWIN;	/* mark it as a "Terminal Window" */
#endif PICTINT

			/*
			 * Set up the global colour map table to the default.
			 */
			for (i = 0 ; i < CMAPSZ ; i++) {
				G_cmt.cm_tbl[i] = i;
			}

			/*
			 * Set up the global font table to the default.
			 */
			G_fmtflg = NO;

			/*
			 * Create the window.
			 */
			G_termwin.wd_symb = 0;
			if (creatwin(0, tsp, &G_termwin) != 0) {

				/*
				 * Supposing the 'G_termwin' structure contains
				 * legal data, the only reason to fail is that
				 * we failed to allocate memory.
				 */
				m_free(MR_WTERM, 0);
				i = ENOMEM;
			}
			else {
				i = newid();
				G_oid[MAXWINS] = i;
				G_state = ST_TERM;
				G_opncnt = 1;			/* one open received */
			}
		}
	}
	else if (G_state == ST_TERM) {

		/*
		 * We are in the terminal state. Simulate a "dup" by returning
		 * the same own id as that used for the terminal window.
		 */
		i = G_oid[MAXWINS];
		G_opncnt++;		/* one more open */
	}
	else {

		/*
		 * We are in window mode and want to open a new window.
		 * First find a free lu number.
		 */
		i = EMFILE;
		oidp = &G_oid[0];
		for (lu = 0 ; lu < MAXWINS ; lu++) {
			if (*oidp == 0) {

				/*
				 * Allocate memory for the window terminal
				 * status structure.
				 */
				if ((tsp = (struct wtermin *)m_alloc((long)sizeof(struct wtermin),
				     MR_WTERM, lu)) == NULL) {
					i = ENOMEM;
				}
				else {
					i = newid();
					initrm1(tsp);
					*oidp = i;
#ifdef PICTINT
					/*
					 * By default, suppose that it will be
					 * a "Terminal Window".
					 */
					G_wtype[lu] = TERMWIN;
#endif PICTINT
				}
				break;
			}
			oidp++;
		}
	}

	/*
	 * Terminate the request.
	 */
	TERMREQ(G_rqst.ir_rn, i, OP_READ | OP_WRIT | OP_STRM | OP_NRAD);

	return;
}	/* end of openwin() */



/*
 * Serve a close request.
 */

closewin()
{
	Register int	lu;		/* lu number to close */

	lu = cnvid(G_rqst.ir_opid);

	if (lu >= MAXWINS + 1) {

		/*
		 * It is a close of an lu returned to a locate open request.
		 */
		G_oid[lu] = 0;		/* free the entry */
	}
	else if (lu == MAXWINS || (lu == 0 && G_state == ST_TERM)) {
		if (--G_opncnt == 0) {

			/*
			 * In this case we shall go to the sleep state.
			 */
			terminate();		/* restore */
			G_oid[MAXWINS] = 0;
			G_state = ST_SLEEP;
		}
	}
	else if (lu >= 0 && G_state == ST_WIN) {

		/*
		 * Close a window.
		 */
#ifdef PICTINT
		if (G_wtype[lu] == PICTWIN) {

			/*
			 * Close the "Picture Window".
			 */
			pictclos(lu);
			return;
		}
#endif PICTINT
		if (lu == G_loglu) {
			G_loglu = -1;	/* we shall close the log window */
		}
		rmwin((struct wtermin *)m_find(MR_WTERM, lu), lu);
		G_oid[lu] = 0;
	}

	return;
}	/* end of closewin() */



/*
 * I/O control request.
 */

iocntrl()
{
	Register	int	rqn;	/* request number */
	Register	int	lu;	/* logical unit number */
	Register	int	cmd;	/* i/o control function code */
	Register	int	rstat;	/* terminate status */
	Register	int	tmp;	/* temporary */
	Register struct	wtermin	*tsp;	/* pointer to window terminal status */
	Register union	wrkarea	*wap;	/* pointer to work area */

	wap = &G_work;
	rqn = G_rqst.ir_rn;
	lu = cnvid(G_rqst.ir_opid);
	cmd = G_rqst.ir_upar;
	rstat = 0;

	if (cmd == SF_CTER) {

		/*
		 * It is a request from the OS to define the handler as
		 * controlling terminal, just terminate with "good" status.
		 */
	}
	else if (lu > MAXWINS) {
		rstat = EINVAL;
		if (cmd == SF_STAT) {

			/*
			 * It is a stat request on the directory we are
			 * mounted on.
			 */
			rstat = uwritbuf(rqn, (char *)(&G_mntstat), sizeof(struct stat), 0);
		}
	}
	else if (lu == MAXWINS) {

		/*
		 * We are in window mode and have received a request through
		 * the "super" channel.
		 */
		switch (cmd) {

		case WIOOFF:		/* disable window mode */

			terminate();
			G_state = ST_TERM;	/* go to terminal state */
			if ((tsp = (struct wtermin *)m_alloc((long)sizeof(struct wtermin),
							     MR_WTERM, 0)) == NULL) {
				rstat = 1;	/* set flag indicating failure */
			}
			else {

				/*
				 * Set up the global colour map table to the
				 * default.
				 */
				for (tmp = 0 ; tmp < CMAPSZ ; tmp++) {
					G_cmt.cm_tbl[tmp] = tmp;
				}

				/*
				 * Set up the global font map table to the
				 * default.
				 */
				G_fmtflg = NO;

				initrm1(tsp);

				/*
				 * Since we have closed all windows, we can
				 * not have a log window.
				 */
				G_loglu = -1;

				/*
				 * Create the "terminal" window.
				 */
				G_termwin.wd_symb = 0;
				if (creatwin(0, tsp, &G_termwin) != 0) {
					rstat = 1;	/* failed */
				}
			}
			if (rstat != 0) {
				panicerr(HE_TERM, 0);	/* failed to go to terminal state */
			}
#ifdef PICTINT
			G_wtype[0] = TERMWIN;
#endif PICTINT
			break;

		case WIOHTST:		/* test if it is a window handler */
		case WIOTEST:		/* test if window mode enabled */

			break;

		case WIOCNT:		/* get number of open and created windows */

			wap->wa_wcnt.o_open = 0;
			tmp = MAXWINS - 1;
			do {
				if (G_oid[tmp] != 0) {
					wap->wa_wcnt.o_open++;
				}
			} while (--tmp >= 0);
			wap->wa_wcnt.o_creat = v_opncnt();
			if ((rstat = uwritbuf(rqn, (char *)(&wap->wa_wcnt),
			     sizeof(struct opnstat), 0)) >= 0) {
				rstat = 0;
			}
			break;

		case WIORSTOR:		/* restore screen */

			DIMCHECK();
			v_restor();
			break;

		case WIOCHBG:		/* change background pattern */

			if ((rstat = ureadbuf(rqn, (char *)&wap->wa_bg, sizeof(struct bgdata), 0)) >= 0) {

				/*
				 * Map the colours and change the background.
				 */
				DIMCHECK();
				v_bground(&wap->wa_bg.bg_ptn[0],
					  G_cmt.cm_tbl[wap->wa_bg.bg_bcol%CMAPSZ],
					  G_cmt.cm_tbl[wap->wa_bg.bg_fcol%CMAPSZ],
					  G_cmt.cm_tbl[wap->wa_bg.bg_ccol%CMAPSZ]);
				rstat = 0;
			}
			break;

		case WIOMPNT:		/* change global mouse pointer */

			if ((rstat = ureadbuf(rqn, (char *)&wap->wa_md.wa_md1,
			     sizeof(struct mousdat), 0)) >= 0) {
				rstat = newmp(MAXWINS);
			}
			break;

		case WIOCMAP:	/* change global colour map table */

			rstat = ldckcmap(rqn, &G_cmt);
			break;

		case WIOFMAP:	/* change global font map table */

			if ((rstat = ldckfmap(rqn, &G_fmt)) == 0) {
				G_fmtflg = YES;
			}
			break;

		case BIOSTAT:	/* bitmap status */

			rstat = biostat(rqn, MAXWINS);
			break;

		case BIODUMP:	/* bitmap dump */

			rstat = biodump(rqn, MAXWINS);
			break;

		case SF_STAT:	/* it is a stat request on the "super channel" */

			rstat = uwritbuf(rqn, (char *)(&G_mntstat), sizeof(struct stat), 0);
			break;

		default:

			rstat = EINVAL;
			break;
		}
	}
#ifdef PICTINT
	else if (lu >= 0 && G_wtype[lu] == PICTWIN) {

		/*
		 * It is a "Picture Window".
		 */
		tmp = ((struct wpictur *)m_find(MR_WPICT, lu))->p_wn;

		switch (cmd) {

		case WIOALTER:	/* alter a "Picture Window" */

			if ((rstat = ureadbuf(rqn, (char *)&wap->wa_alt.wa_alt1,
			     sizeof(struct waltdat), 0)) >= 0) {
				rstat = alterwin(tmp);
			}
			break;

		case WIOLEVEL:	/* change level of a "Picture Window" */

			if (v_wtol(tmp) != 0) {
				DIMCHECK();
				if ((rstat = -v_wlevel(tmp)) <= 0) {
					rstat = 0;
				}
			}
			break;

		case WIOHEAD:	/* set up a header for a "Picture Window" */

			if ((rstat = ureadbuf(rqn, (char *)&wap->wa_hdr, sizeof(struct headata), 0)) >= 0) {
				if ((cmd = mapfont(lu, wap->wa_hdr.hd_sgn)) < 0) {
					rstat = -V_ILPARA;
				}
				else if (loadfont(cmd) != OK) {
					rstat = -V_NOSYMB;
				}
				else {
					DIMCHECK();
					if ((rstat = -v_whead(tmp, &wap->wa_hdr.hd_str[0],
					    ((struct ichrgen *)m_find(MR_FONT, cmd))->ic_cgn,
					    wap->wa_hdr.hd_flags)) < 0) {

						/*
						 * Remember that we have used
						 * this font.
						 */
						usefont(tmp, cmd);
						rstat = 0;
					}
				}
			}
			break;

		case WIOICON:	/* set up an icon for a "Picture Window" */

			if ((rstat = ureadbuf(rqn, (char *)&wap->wa_ic.wa_ic1,
			     sizeof(struct icondat), 0)) >= 0) {
				if ((rstat = creaticon(lu, tmp)) == 0) {
					if ((rstat = uwritbuf(rqn, (char *)&wap->wa_ic.wa_ic1,
					     sizeof(struct icondat), 0)) >= 0) {
						rstat = 0;
					}
				}
			}
			break;

		case WIORMIC:	/* remove all icons for a "Picture Window" */

			DIMCHECK();
			if ((rstat = -v_rmicon(tmp)) < 0) {
				rstat = 0;
			}
			break;

		case WIORM1IC:	/* remove 1 icon for a "Picture Window" */

			if ((rstat = ureadbuf(rqn, (char *)&wap->wa_int, sizeof(int), 0)) >= 0) {
				DIMCHECK();
				if ((rstat = -v_rm1icon(tmp, wap->wa_int)) < 0) {
					rstat = 0;
				}
			}
			break;

		case WIOFLGS:	/* alter "Picture Window" flags */

			if ((rstat = ureadbuf(rqn, (char *)&wap->wa_flg,
			     sizeof(struct flgdata), 0)) >= 0) {

				/*
				 * Set and clear some of the flags.
				 */
				DIMCHECK();
				wap->wa_flg.fl_flags |= W_IKYBRD;
				if ((rstat = -v_wflags(tmp, wap->wa_flg.fl_flags &
				     ~(W_CURON | W_BLNKON))) <= 0) {
					rstat = 0;
				}
			}
			break;

		case WIOMPNT:	/* define a new mouse pointer for a "Picture Window" */

			if ((rstat = ureadbuf(rqn, (char *)&wap->wa_md.wa_md1,
			     sizeof(struct mousdat), 0)) >= 0) {
				rstat = newmp(tmp);
			}
			break;

		case WIOCMAP:	/* change colour map table for window */

			rstat = ldcolmap(rqn, lu);
			break;

		case WIOFMAP:	/* change font map table for window */

			rstat = ldfontmap(rqn, lu);
			break;

		case WIOWPAL:	/* write palette table */

			rstat = wrpaltab(rqn, lu, tmp);
			break;

		case WIORPAL:	/* read palette table */

			rstat = rdpaltab(rqn, lu);
			break;

		case WIOHTST:	/* test if it is a window handler */
		case WIOTEST:	/* test if in window mode */

			break;

		case BIOSTAT:	/* bitmap status */

			rstat = biostat(rqn, tmp);
			break;

		case BIODUMP:	/* bitmap dump */

			rstat = biodump(rqn, tmp);
			break;

		default:

			rstat = EINVAL;
			break;
		}
	}
#endif PICTINT
	else if (lu >= 0 && (tsp = (struct wtermin *)m_find(MR_WTERM, lu)) != NULL) {

		/*
		 * The following requests (except the first) are legal both
		 * when we are in the terminal and in the window state.
		 */
		switch (cmd) {

		case WIOON:		/* enable window mode */

			if (G_state != ST_TERM) {
				rstat = EINVAL;
			}
			else {

				/*
				 * Go to window mode.
				 */
				rmwin(tsp, 0);

				/*
				 * Set up the global mouse pointer we want
				 * to use and enable the mouse pointer.
				 */
				v_mpnt(MAXWINS, &G_mglbl);
				v_mpenble();
				G_state = ST_WIN;
			}
			break;

		case IOCTYPE:

			rstat = TIOC;
			break;

		case TCSETAF:	/* first flush input and output queues */

			flushtty(tsp);

		case TCSETAW:		/* first flush output queue */

			flushout(tsp);

		case TCSETA:	/* set parameters for the terminal */

			if ((rstat = ureadbuf(rqn, (char *)(&wap->wa_tmio),
			    sizeof(struct termio), 0)) >= 0) {
				tsp->t_ttyd.t_iflag = wap->wa_tmio.c_iflag;
				tsp->t_ttyd.t_oflag = wap->wa_tmio.c_oflag;
				tsp->t_ttyd.t_cflag = wap->wa_tmio.c_cflag;
				tsp->t_ttyd.t_lflag = wap->wa_tmio.c_lflag;
				tsp->t_ttyd.t_ispeed = tsp->t_ttyd.t_ospeed = tsp->t_ttyd.t_cflag & CBAUD;
				v_cpmem((char *)&wap->wa_tmio.c_cc[0], (char *)&tsp->t_ttyd.t_ccs[0], NCC);
				cntdelim(tsp);
			}
			break;

		case TCGETA:	/* get terminal parameters */

			wap->wa_tmio.c_iflag = tsp->t_ttyd.t_iflag;
			wap->wa_tmio.c_oflag = tsp->t_ttyd.t_oflag;
			wap->wa_tmio.c_cflag = tsp->t_ttyd.t_cflag;
			wap->wa_tmio.c_lflag = tsp->t_ttyd.t_lflag;
			wap->wa_tmio.c_line = 0;
			v_cpmem((char *)&tsp->t_ttyd.t_ccs[0], (char *)&wap->wa_tmio.c_cc[0], NCC);
			rstat = uwritbuf(rqn, (char *)(&wap->wa_tmio), sizeof(struct termio), 0);
			break;

		/*
		 * TCSBRK not supported.
		 */
		/*
		case TCSBRK:
			break;
		 */

		case TCFLSH:	/* flush input and/or output queues */

			if ((rstat = ureadbuf(rqn, (char *)(&wap->wa_int), sizeof(int), 0)) >= 0) {
				if (wap->wa_int < 0 || wap->wa_int > 2) {
					rstat = EINVAL;
				}
				else {
					if (wap->wa_int != 1) {
						flushtty(tsp);
					}
					if (wap->wa_int >= 1) {
						flushout(tsp);
					}
				}
			}
			break;

		case TIOCEXCL:	/* set "exclusive-use" mode */

			tsp->t_ttyd.t_lflag |= XCLUDE;
			break;

		case TIOCNXCL:	/* turn off "exclusive-use" mode */

			tsp->t_ttyd.t_lflag &= ~XCLUDE;
			break;

		case TIOCSETP:	/* set the basic parameters, flush */

			flushout(tsp);
			flushtty(tsp);

		case TIOCSETN:	/* as TIOCSETP, but no flush */

			if ((rstat = ureadbuf(rqn, (char *)&wap->wa_par, sizeof(struct sgttyb), 0)) >= 0) {
				tsp->t_ttyd.t_ispeed = wap->wa_par.sg_ispeed;
				tsp->t_ttyd.t_ospeed = wap->wa_par.sg_ospeed;
				tsp->t_ttyd.t_ccs[VERASE] = wap->wa_par.sg_erase;
				tsp->t_ttyd.t_ccs[VKILL] = wap->wa_par.sg_kill;
				tsp->t_ttyd.t_oflag = 0;
				tsp->t_ttyd.t_iflag = 0;
				tsp->t_ttyd.t_lflag = 0;
				tsp->t_ttyd.t_cflag = (wap->wa_par.sg_ispeed & CBAUD) | CREAD
						    | (tsp->t_ttyd.t_cflag & (CLOCAL | HUPCL));
				if ((wap->wa_par.sg_ispeed & CBAUD) == B110) {
					tsp->t_ttyd.t_cflag |= CSTOPB;
				}
				tmp = wap->wa_par.sg_flags;
				if (tmp & O_XTABS) {
					tsp->t_ttyd.t_oflag |= TAB3;
				}
				else if (tmp & O_TBDELAY) {
					if (tmp & O_TAB1) {
						tsp->t_ttyd.t_oflag |= TAB1;
					}
					else {
						tsp->t_ttyd.t_oflag |= TAB2;
					}
				}
				if (tmp & O_LCASE) {
					tsp->t_ttyd.t_iflag |= IUCLC;
					tsp->t_ttyd.t_oflag |= OLCUC;
					tsp->t_ttyd.t_lflag |= XCASE;
				}
				if (tmp & O_ECHO) {
					tsp->t_ttyd.t_lflag |= ECHO | ECHOE;
				}
				tsp->t_ttyd.t_lflag |= ECHOK;
				if (tmp & O_CRMOD) {
					tsp->t_ttyd.t_iflag |= ICRNL;
					tsp->t_ttyd.t_oflag |= ONLCR;
					if (tmp & O_CR1) {
						tsp->t_ttyd.t_oflag |= CR1;
					}
					if (tmp & O_CR2) {
						tsp->t_ttyd.t_oflag |= ONOCR | CR2;
					}
				}
				else {
					tsp->t_ttyd.t_oflag |= ONLRET;
					if (tmp & O_NL1) {
						tsp->t_ttyd.t_oflag |= CR1;
					}
					if (tmp & O_NL2) {
						tsp->t_ttyd.t_oflag |= CR2;
					}
				}
				if (tmp & O_RAW) {
					tsp->t_ttyd.t_ccs[VTIME] = 0;
					tsp->t_ttyd.t_ccs[VMIN] = 1;
					tsp->t_ttyd.t_iflag &= ~(ICRNL | IUCLC);
					tsp->t_ttyd.t_oflag &= ~OCRNL;
					tsp->t_ttyd.t_cflag |= CS8;
				}
				else if (tmp & O_CBREAK) {
					tsp->t_ttyd.t_ccs[VTIME] = 0;
					tsp->t_ttyd.t_ccs[VMIN] = 1;
					tsp->t_ttyd.t_iflag |= BRKINT | IGNPAR | ISTRIP | IXON | IXANY;
					tsp->t_ttyd.t_oflag |= OPOST;
					tsp->t_ttyd.t_cflag |= CS7 | PARENB;
					tsp->t_ttyd.t_lflag |= ISIG;
				}
				else {
					tsp->t_ttyd.t_ccs[VEOF] = tsp->t_ttyd.t_ccs[VCEOF];
					tsp->t_ttyd.t_ccs[VEOL] = tsp->t_ttyd.t_ccs[VCEOL];
					tsp->t_ttyd.t_iflag |= BRKINT | IGNPAR | ISTRIP | IXON | IXANY;
					tsp->t_ttyd.t_oflag |= OPOST;
					tsp->t_ttyd.t_cflag |= CS7 | PARENB;
					tsp->t_ttyd.t_lflag |= ICANON | ISIG;
				}
				tsp->t_ttyd.t_iflag |= INPCK;
				if (tmp & O_ODDP) {
					if (tmp & O_EVENP) {
						tsp->t_ttyd.t_iflag &= ~INPCK;
					}
					else {
						tsp->t_ttyd.t_cflag |= PARODD;
					}
				}
				if (tmp & O_VTDELAY) {
					tsp->t_ttyd.t_oflag |= FFDLY;
				}
				if (tmp & O_BSDELAY) {
					tsp->t_ttyd.t_oflag |= BSDLY;
				}
				cntdelim(tsp);
			}
			break;

		case TIOCGETP:	/* fetch the basic parameters for the terminal */

			wap->wa_par.sg_ispeed = tsp->t_ttyd.t_ispeed;
			wap->wa_par.sg_ospeed = tsp->t_ttyd.t_ospeed;
			wap->wa_par.sg_erase = tsp->t_ttyd.t_ccs[VERASE];
			wap->wa_par.sg_kill = tsp->t_ttyd.t_ccs[VKILL];
			tmp = 0;
			if ((tsp->t_ttyd.t_lflag & ICANON) == 0) {
				if ((tsp->t_ttyd.t_oflag & OPOST) == 0) {
					tmp |= O_RAW;
				}
				else {
					tmp |= O_CBREAK;
				}
			}
			if (tsp->t_ttyd.t_lflag & XCASE) {
				tmp |= O_LCASE;
			}
			if (tsp->t_ttyd.t_lflag & ECHO) {
				tmp |= O_ECHO;
			}
			if (tsp->t_ttyd.t_cflag & PARODD) {
				tmp |= O_ODDP;
			}
			else if (tsp->t_ttyd.t_iflag & INPCK) {
				tmp |= O_EVENP;
			}
			else {
				tmp |= O_ODDP | O_EVENP;
			}
			if (tsp->t_ttyd.t_oflag & ONLCR) {
				tmp |= O_CRMOD;
				if (tsp->t_ttyd.t_oflag & CR1) {
					tmp |= O_CR1;
				}
				if (tsp->t_ttyd.t_oflag & CR2) {
					tmp |= O_CR2;
				}
			}
			else {
				if (tsp->t_ttyd.t_oflag & CR1) {
					tmp |= O_NL1;
				}
				if (tsp->t_ttyd.t_oflag & CR2) {
					tmp |= O_NL2;
				}
			}
			if ((tsp->t_ttyd.t_oflag & TABDLY) == TAB3) {
				tmp |= O_XTABS;
			}
			else if (tsp->t_ttyd.t_oflag & TAB1) {
				tmp |= O_TAB1;
			}
			else if (tsp->t_ttyd.t_oflag & TAB2) {
				tmp |= O_TAB2;
			}
			if (tsp->t_ttyd.t_oflag & FFDLY) {
				tmp |= O_VTDELAY;
			}
			if (tsp->t_ttyd.t_oflag & BSDLY) {
				tmp |= O_BSDELAY;
			}
			wap->wa_par.sg_flags = tmp;
			rstat = uwritbuf(rqn, (char *)&wap->wa_par, sizeof(struct sgttyb), 0);
			break;

		case TIOCHPCL:	/* hangup on disconnect */

			tsp->t_ttyd.t_cflag |= HUPCL;
			break;

		case TIOCFLUSH:	/* flush input and output queues */

			flushout(tsp);
			flushtty(tsp);
			break;

		case TIOCSETC:	/* set special characters */

			if ((rstat = ureadbuf(rqn, (char *)(&wap->wa_tchr),
			    sizeof(struct tchars), 0)) >= 0) {
				tsp->t_ttyd.t_ccs[VINTR] = wap->wa_tchr.t_intrc;
				tsp->t_ttyd.t_ccs[VQUIT] = wap->wa_tchr.t_quitc;
				tsp->t_ttyd.t_ccs[VCEOF] = wap->wa_tchr.t_eofc;
				tsp->t_ttyd.t_ccs[VCEOL] = wap->wa_tchr.t_brkc;
			}
			break;

		case TIOCGETC:	/* get special characters */

			wap->wa_tchr.t_intrc = tsp->t_ttyd.t_ccs[VINTR];
			wap->wa_tchr.t_quitc = tsp->t_ttyd.t_ccs[VQUIT];
			wap->wa_tchr.t_eofc = tsp->t_ttyd.t_ccs[VCEOF];
			wap->wa_tchr.t_brkc = tsp->t_ttyd.t_ccs[VCEOL];
			wap->wa_tchr.t_startc = CSTART;
			wap->wa_tchr.t_stopc = CSTOP;
			rstat = uwritbuf(rqn, (char *)(&wap->wa_tchr), sizeof(struct tchars), 0);
			break;

		case SF_RDCHK:
		case FIORDCHK:	/* check if character on input */

			if (tsp->t_ttyd.t_outq.nc_cc > 0 ||
			    (((tsp->t_ttyd.t_lflag & ICANON) == 0 &&
			    tsp->t_ttyd.t_inq.rc_cc > 0) ||
			     ((tsp->t_ttyd.t_lflag & ICANON) && tsp->t_ttyd.t_delct > 0))) {
				rstat = 1;	/* character to read */
			}
			break;

		case WIOKSIG:	/* set up keyboard signal */

			if ((rstat = ureadbuf(rqn, (char *)&wap->wa_int, sizeof(int), 0)) >= 0) {
				rstat = 0;
				if (wap->wa_int < 0 || wap->wa_int >= NSIG) {
					rstat = EINVAL;		/* illegal signal */
				}
				else if ((tsp->t_sigs.s_kysig = wap->wa_int) > 0) {

					/*
					 * If there already are something to
					 * read, send the signal immediately.
					 */
					if (tsp->t_ttyd.t_outq.nc_cc > 0 ||
					    (((tsp->t_ttyd.t_lflag & ICANON) == 0 &&
					     tsp->t_ttyd.t_inq.rc_cc > 0) ||
					     ((tsp->t_ttyd.t_lflag & ICANON) &&
					     tsp->t_ttyd.t_delct > 0))) {
						SIGPGRP(tsp->t_pgid, tsp->t_sigs.s_kysig);
						tsp->t_sigs.s_kysig = 0;
					}
				}
			}
			break;

		case WIOHTST:	/* test if it is a window handler */

			break;

		case WIOFNKEY:	/* top row function keys programming */

			if ((tsp->t_stat & CREATED) == 0) {
				rstat = -V_NOTCR;
			}
			else {
				rstat = fnkey(rqn, tsp->t_wn);
			}
			break;

		case BIOSTAT:	/* bitmap status */

			if ((tsp->t_stat & CREATED) == 0) {
				rstat = -V_NOTCR;
			}
			else {
				rstat = biostat(rqn, tsp->t_wn);
			}
			break;

		case BIODUMP:	/* bitmap dump */

			if ((tsp->t_stat & CREATED) == 0) {
				rstat = -V_NOTCR;
			}
			else {
				rstat = biodump(rqn, tsp->t_wn);
			}
			break;

		case SF_STAT:	/* it is a stat request on the window */

			rstat = uwritbuf(rqn, (char *)(&G_mntstat), sizeof(struct stat), 0);
			break;

		default:

			if (G_state != ST_WIN) {
				rstat = EINVAL;
			}
			else {

				/*
				 * Check if it is a window mode request.
				 */
				switch (cmd) {

				case WIOCREAT:	/* create a window */

					if (tsp->t_stat & CREATED) {
						rstat = -V_ALRCR;
					}
					else if ((rstat = ureadbuf(rqn, (char *)&wap->wa_win.wa_win1,
						  sizeof(struct windat), 0)) >= 0) {
						rstat = creatwin(lu, tsp, &wap->wa_win.wa_win1);
					}
					break;

#ifdef PICTINT
				case WIOPCREAT:	/* create a "Picture Window" */

					if (tsp->t_stat & CREATED) {
						rstat = -V_ALRCR;
					}
					else if ((rstat = ureadbuf(rqn, (char *)&wap->wa_pw.wa_pw1,
						  sizeof(struct pwindat), 0)) >= 0) {
						rstat = pcreatwin(lu, tsp);
					}
					break;
#endif PICTINT

				case WIOALTER:	/* alter a window */

					if ((tsp->t_stat & CREATED) == 0) {
						rstat = -V_NOTCR;
					}
					else if ((rstat = ureadbuf(rqn, (char *)&wap->wa_alt.wa_alt1,
						  sizeof(struct waltdat), 0)) >= 0) {
						rstat = alterwin(tsp->t_wn);
					}
					break;

				case WIOLEVEL:	/* change level of a window */

					if ((tsp->t_stat & CREATED) == 0) {
						rstat = -V_NOTCR;
					}
					else if (v_wtol(tsp->t_wn) != 0) {
						DIMCHECK();
						if ((rstat = -v_wlevel(tsp->t_wn)) <= 0) {
							rstat = 0;
						}
					}
					break;

				case WIOSTAT:	/* get status for a window */

					if ((tsp->t_stat & CREATED) == 0) {
						rstat = -V_NOTCR;
					}
					else if ((rstat = statwin(tsp)) == 0) {
						if ((rstat = uwritbuf(rqn, (char *)&wap->wa_win.wa_win1,
						     sizeof(struct windat), 0)) >= 0) {
							rstat = 0;
						}
					}
					break;

				case WIOHEAD:	/* set up a header for a window */

					if ((tsp->t_stat & CREATED) == 0) {
						rstat = -V_NOTCR;
					}
					else if ((rstat = ureadbuf(rqn, (char *)&wap->wa_hdr,
						  sizeof(struct headata), 0)) >= 0) {
						if ((cmd = mapfont(lu, wap->wa_hdr.hd_sgn)) < 0) {
							rstat = -V_ILPARA;
						}
						else if (loadfont(cmd) != OK) {
							rstat = -V_NOSYMB;
						}
						else {
							DIMCHECK();
							if ((rstat = -v_whead(tsp->t_wn,
							    &wap->wa_hdr.hd_str[0],
							    ((struct ichrgen *)m_find(MR_FONT, cmd))->ic_cgn,
							    wap->wa_hdr.hd_flags)) < 0) {

								/*
								 * Remember that we
								 * have used this
								 * font.
								 */
								usefont(tsp->t_wn, cmd);
								rstat = 0;
							}
						}
					}
					break;

				case WIOICON:	/* set up an icon */

					if ((tsp->t_stat & CREATED) == 0) {
						rstat = -V_NOTCR;
					}
					else if ((rstat = ureadbuf(rqn, (char *)&wap->wa_ic.wa_ic1,
						  sizeof(struct icondat), 0)) >= 0) {
						if ((rstat = creaticon(lu, tsp->t_wn)) == 0) {
							if ((rstat = uwritbuf(rqn,
							     (char *)&wap->wa_ic.wa_ic1,
							     sizeof(struct icondat), 0)) >= 0) {
								rstat = 0;
							}
						}
					}
					break;

				case WIORMIC:	/* remove all icons */

					if ((tsp->t_stat & CREATED) == 0) {
						rstat = -V_NOTCR;
					}
					else {
						DIMCHECK();
						if ((rstat = -v_rmicon(tsp->t_wn)) <= 0) {
							rstat = 0;
						}
					}
					break;

				case WIORM1IC:	/* remove 1 icon */

					if ((tsp->t_stat & CREATED) == 0) {
						rstat = -V_NOTCR;
					}
					else if ((rstat = ureadbuf(rqn, (char *)&wap->wa_int,
						  sizeof(int), 0)) >= 0) {
						DIMCHECK();
						if ((rstat = -v_rm1icon(tsp->t_wn, wap->wa_int)) < 0) {
							rstat = 0;
						}
					}
					break;

				case WIOFLGS:	/* alter window flags */

					if ((tsp->t_stat & CREATED) == 0) {
						rstat = -V_NOTCR;
					}
					else if ((rstat = ureadbuf(rqn, (char *)(&wap->wa_flg),
						  sizeof(struct flgdata), 0)) >= 0) {
						DIMCHECK();
						if ((rstat = -v_wflags(tsp->t_wn,
						     wap->wa_flg.fl_flags)) <= 0) {
							rstat = 0;
						}
					}
					break;

				case WIOMPNT:	/* define a new mouse pointer for a window */

					if ((tsp->t_stat & CREATED) == 0) {
						rstat = -V_NOTCR;
					}
					else if ((rstat = ureadbuf(rqn, (char *)&wap->wa_md.wa_md1,
						  sizeof(struct mousdat), 0)) >= 0) {
						rstat = newmp(tsp->t_wn);
					}
					break;

				case WIOCMAP:	/* change colour map table for window */

					rstat = ldcolmap(rqn, lu);
					break;

				case WIOFMAP:	/* change font map table for window */

					rstat = ldfontmap(rqn, lu);
					break;

				case WIOWPAL:	/* write palette table */

					rstat = wrpaltab(rqn, lu, tsp->t_wn);
					break;

				case WIORPAL:	/* read palette table */

					rstat = rdpaltab(rqn, lu);
					break;

				case WIOTEST:	/* test if in window mode */

					break;

				case WIOELOG:	/* enable window as log window */

					if (G_loglu >= 0) {
						rstat = -V_USED;	/* already set up */
					}
					else {
						G_loglu = lu;
					}
					break;

				case WIODLOG:	/* disable window as log window */

					if (G_loglu != lu) {
						rstat = -V_NOTDEF;	/* not a log window */
					}
					else {
						G_loglu = -1;
					}
					break;

				case WIOSZREL:	/* set window "size hint" */

					if ((tsp->t_stat & CREATED) == 0) {
						rstat = -V_NOTCR;
					}
					else if ((rstat = ureadbuf(rqn, (char *)&wap->wa_szrel,
								   sizeof(struct wszrel), 0)) >= 0) {
						if ((rstat = -v_szhint(tsp->t_wn, wap->wa_szrel.sz_xsz,
								       wap->wa_szrel.sz_ysz)) <= 0) {
							rstat = 0;
						}
					}
					break;

				default:

					rstat = EINVAL;
					break;
				}
			}
		}
	}

	/*
	 * Terminate the request.
	 */
	TERMREQ(rqn, rstat, 0);

	return;
}	/* end of iocntrl() */



/*
 * Serve a write request to a window.
 */

writewin()
{
	Register	int	lu;	/* logical unit number */
	Register	int	tmp;	/* temporary */
	Register struct	wtermin	*tsp;	/* pointer to window terminal status */
	Register struct	ireq	*rqstp;	/* pointer to request */
	struct		hireq	hi;	/* to write handler info */

	rqstp = &G_rqst;
	lu = cnvid(rqstp->ir_opid);

	if (lu < 0 || lu > MAXWINS) {
		tmp = EBADLU;
		goto termreq;
	}
#ifdef PICTINT
	if (lu < MAXWINS) {
		if (G_wtype[lu] == PICTWIN) {
			tmp = EINVAL;	/* illegal to write to "Picture Window" */
			goto termreq;
		}
	}
#endif PICTINT
	if (lu == MAXWINS || ((tsp = (struct wtermin *)m_find(MR_WTERM, lu))->t_stat & CREATED) == 0) {
		if ((lu = G_loglu) < 0 ||
		    ((tsp = (struct wtermin *)m_find(MR_WTERM, lu))->t_stat & CREATED) == 0) {
			tmp = EBADLU;
			goto termreq;
		}
	}
	if (rqstp->ir_bc < 0) {
		tmp = EINVAL;
		goto termreq;
	}
	if (rqstp->ir_bc == 0) {
		tmp = 0;
		goto termreq;
	}

	if ((tsp->t_stat & TTSTOP) == 0) {

		/*
		 * The output is not stopped by CTRL-S, so we can serve
		 * immediately.
		 */
		servewrit(tsp, NEWREQ);
	}
	else {

		/*
		 * The output is stopped so we have to put the request on the
		 * write queue.
		 */
		if (tsp->t_nswrq.q_cnt <= 0) {
			tsp->t_nswrq.q_cnt = 1;
			tsp->t_nswrq.q_next = rqstp->ir_rn;
		}
		else {
			tsp->t_nswrq.q_cnt++;
			hi.hir_1 = rqstp->ir_rn;
			tmp = WRHNDINF(tsp->t_nswrq.q_last, &hi);
			if (tmp != sizeof(struct hireq)) {
				panicerr(HE_WHINFO, -tmp);
			}
		}
		tsp->t_nswrq.q_last = rqstp->ir_rn;
	}

	return;

termreq:
	TERMREQ(rqstp->ir_rn, tmp, 0);
	return;
}	/* end of writewin() */



/*
 * Serve a read request to a window (if possible).
 */

readwin()
{
	Register struct	wtermin *tsp;	/* pointer to window terminal status */
	Register	int	lu;	/* lu number */
	Register	int	tmp;	/* temporary */
	Register struct	ireq	*rqstp;	/* pointer to request */
#ifdef PICTINT
	Register struct	wpictur	*psp;	/* pointer to internal "Picture Window" status */
#endif PICTINT
	struct		hireq	hi;	/* to write handler info */

	rqstp = &G_rqst;
	lu = cnvid(rqstp->ir_opid);

	if (lu < 0 || lu >= MAXWINS) {
		tmp = EBADLU;
		goto termreq;
	}
#ifdef PICTINT
	if (G_wtype[lu] == PICTWIN) {
		psp = (struct wpictur *)m_find(MR_WPICT, lu);
		if (rqstp->ir_bc < 0) {
			tmp = EINVAL;
			goto termreq;
		}
		if (rqstp->ir_bc == 0) {
			tmp = 0;
			goto termreq;
		}

		if (psp->p_nsrrq.q_cnt > 0) {

			/*
			 * We already have requests waiting. Put the
			 * request on the queue.
			 */
			psp->p_nsrrq.q_cnt++;
			hi.hir_1 = rqstp->ir_rn;
			if ((tmp = WRHNDINF(psp->p_nsrrq.q_last, &hi)) != sizeof(struct hireq)) {
				panicerr(HE_WHINFO, -tmp);
			}
			psp->p_nsrrq.q_last = rqstp->ir_rn;
		}
		else if (psp->p_inq.rc_cc > 0) {

			/*
			 * We can serve the request immediately.
			 */
			pservrd(psp, rqstp->ir_rn, rqstp->ir_bc);
		}
		else {

			/*
			 * We have to put the request on the queue.
			 */
			psp->p_nsrrq.q_cnt = 1;
			psp->p_nsrrq.q_next = psp->p_nsrrq.q_last = rqstp->ir_rn;
		}
		return;
	}
	else
#endif PICTINT
	if (((tsp = (struct wtermin *)m_find(MR_WTERM, lu))->t_stat & CREATED) == 0) {
		tmp = EBADLU;
		goto termreq;
	}
	if (rqstp->ir_bc < 0) {
		tmp = EINVAL;
		goto termreq;
	}
	if (rqstp->ir_bc == 0) {
		tmp = 0;
		goto termreq;
	}

	if (tsp->t_nsrrq.q_cnt > 0) {

		/*
		 * We already have read requests waiting. Put the request on
		 * the queue.
		 */
		tsp->t_nsrrq.q_cnt++;
		hi.hir_1 = rqstp->ir_rn;
		tmp = WRHNDINF(tsp->t_nsrrq.q_last, &hi);
		if (tmp != sizeof(struct hireq)) {
			panicerr(HE_WHINFO, -tmp);	/* cannot write handler info */
		}
		tsp->t_nsrrq.q_last = rqstp->ir_rn;
	}
	else if (tsp->t_ttyd.t_outq.nc_cc > 0 || ((tsp->t_ttyd.t_lflag & ICANON) == 0 &&
		 tsp->t_ttyd.t_inq.rc_cc > 0) || ((tsp->t_ttyd.t_lflag & ICANON) &&
		 tsp->t_ttyd.t_delct > 0)) {

		/*
		 * We can serve the request immediately.
		 */
		serveread(tsp, NEWREQ);
	}
	else {

		/*
		 * We have to put the request on the queue.
		 */
		tsp->t_nsrrq.q_cnt = 1;
		tsp->t_nsrrq.q_next = tsp->t_nsrrq.q_last = rqstp->ir_rn;

		/*
		 * Check if there is anything to copy from another window.
		 */
		wtowcp(tsp);
	}

	return;

termreq:
	TERMREQ(rqstp->ir_rn, tmp, 0);
	return;
}	/* end of readwin() */



/*
 * Cancel a request.
 */

cancelreq()
{
	Register struct wtermin	*tsp;	/* pointer to window terminal status */
#ifdef PICTINT
	Register struct	wpictur	*psp;	/* pointer to internal "Picture Window" status */
#endif PICTINT
	Register	int	i;	/* loop index */

	for (i = 0 ; i < MAXWINS ; i++) {
		if ((tsp = (struct wtermin *)m_find(MR_WTERM, i)) != NULL) {
			if (cancque(&tsp->t_nsrrq) != NO || cancque(&tsp->t_nswrq) != NO) {
				break;
			}
		}
#ifdef PICTINT
		else if ((psp = (struct wpictur *)m_find(MR_WPICT, i)) != NULL) {
			if (cancque(&psp->p_nsrrq) != NO) {
				break;
			}
		}
#endif PICTINT
	}

	return;
}	/* end of cancelreq() */
