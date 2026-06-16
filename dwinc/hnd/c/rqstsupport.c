/* rqstsupport.c */

/*
 * This file contains functions to support the functions taking care of
 * serving requests for the D-WindowC window handler.
 */

/* 1986-02-17, Peter Andersson, Dataindustrier DIAB AB */

/*
 * Functions in this file:
 *	cancque()
 *	servewrit()
 *	serveread()
 *	wtowcp()
 *	putonque()
 *	winecho()
 *	flushtty()
 *	flushout()
 *	cntdelim()
 *	creatwin()
 *	initrm1()
 *	initrm2()
 *	alterwin()
 *	statwin()
 *	rmwin()
 *	creaticon()
 *	newmp()
 *	ldcolmap()
 *	ldckcmap()
 *	ldfontmap()
 *	ldckfmap()
 *	mapfont()
 *	wrpaltab()
 *	rdpaltab()
 *	fnkey()
 *	biostat()
 *	biodump()
 *	terminate()
 *	termbad()
 *	term1que()
 *	newid()
 *	cnvid()
 *	ureadbuf()
 *	uwritbuf()
 *	clossig()
 *	chngsig()
 *	topsig()
 *	ntopsig()
 *	usefont()
 *	freefont()
 *	loadfont()
 *	fntopen()
 *	itoa()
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
#include	<com_mem.h>
#include	<sys/dir.h>
#include	<sys/ipc.h>
#endif PICTINT
#include	<sys/termio.h>
#include	<sys/stat.h>
#include	<dnix/ireq.h>
#include	<dnix/errno.h>
#include	<dnix/fcodes.h>
#include	"../h/keyboard.h"
#include	"../h/defs.h"
#include	"../h/termtypes.h"
#include	"../h/structs.h"
#include	"../h/globals.h"
#include	"../h/dnixmacros.h"

#ifdef PICTINT
#undef		IPC_RMID
#define		IPC_RMID	0x10		/* temporary fix */
#endif PICTINT

#ifdef NOREGS
#define Register /* */
#else
#define Register register
#endif NOREGS



/*
 * This function is a support function to cancelreq().
 * It checks one read or write request queue for a request to cancel and if
 * found terminates the request with cancel status.
 * YES is returned if the request was in the queue, otherwise NO.
 */

int
cancque(rq)
Register struct	rqque	*rq;	/* queue to check */
{
	Register	int	rn;	/* request to cancel               */
	Register	int	cnt;	/* number of requests in the queue */
	Register	int	s;	/* status                          */
	struct		hireq	hi;	/* to read and write handler info  */
	Register struct	hireq	*hip;	/* pointer to 'hi'                 */
	Register	int	rn1;	/* previous request in queue       */
	Register	int	rn2;	/* current request in queue        */
	Register	int	flag;	/* return value                    */

	hip = &hi;
	flag = NO;
	if ((cnt = rq->q_cnt) > 0) {

		/*
		 * There are requests on this queue.
		 */
		rn = G_rqst.ir_rn;	/* request to cancel */
		s = RDHNDINF(rq->q_next, hip);
		if (s != sizeof(struct hireq)) {
			panicerr(HE_RHINFO, -s);
		}
		if (rq->q_next == rn) {

			/*
			 * The first request in the queue shall be canceled.
			 */
			rq->q_next = hip->hir_1;
			flag = YES;
		}
		else {
			rn1 = rq->q_next;
			while (--cnt > 0) {
				rn2 = hip->hir_1;	/* save request number */
				s = RDHNDINF(rn2, hip);
				if (s != sizeof(struct hireq)) {
					panicerr(HE_RHINFO, -s);
				}
				if (rn2 == rn) {

					/*
					 * This request shall be canceled.
					 */
					s = WRHNDINF(rn1, hip);
					if (s != sizeof(struct hireq)) {
						panicerr(HE_WHINFO, -s);
					}

					/*
					 * If it is the last request in the
					 * queue, update the last pointer.
					 */
					if (rn == rq->q_last) {
						rq->q_last = rn1;
					}
					flag = YES;
					break;
				}
				rn1 = rn2;
			}
		}
		if (flag != NO) {
			rq->q_cnt--;
			TERMREQ(rn, ECANCL, 0);
		}
	}

	return(flag);
}	/* end of cancque() */



/*
 * Serve write requests. If 'flag' is NEWREQ the request is supposed to
 * has been read from the request queue, if it is OLDREQ all write requests
 * on the queue for the window terminal is served.
 */

servewrit(tsp, flag)
Register struct	wtermin	*tsp;	/* pointer to window terminal status */
int			flag;	/* new or old request flag */
{
	Register	int	 cnt;	/* number of characters to send */
	Register	int	 offset;/* offset into user buffer */
	Register	int	 size;	/* size of next chunk to write */
	Register	int	 rn;	/* request number */
	struct	ireq_hireq	 irhi;	/* to reread requests */

	/*
	 * If it is requests on the queue that shall be served, serve until
	 * no more left or the output is stopped by CTRL-S.
	 */
	DIMCHECK();
	do {
		if (flag == NEWREQ) {

			/*
			 * It is a new request coming in.
			 */
			rn = G_rqst.ir_rn;
			cnt = G_rqst.ir_bc;
		}
		else if (tsp->t_nswrq.q_cnt <= 0) {
			break;		/* nothing more to serve */
		}
		else {

			/*
			 * We have requests on the queue to serve.
			 */
			tsp->t_nswrq.q_cnt--;
			rn = tsp->t_nswrq.q_next;
			cnt = RERDRHI(rn, &irhi);
			if (cnt != sizeof(struct ireq_hireq)) {
				panicerr(HE_RRRQ, -cnt);
			}
			tsp->t_nswrq.q_next = irhi.hirpa.hir_1;
			cnt = irhi.irpa.ir_bc;
		}

		/*
		 * Prepare for drawing.
		 */
		(*tsp->t_emuf.ef_pdraw)(tsp);

		offset = 0;
		while (cnt > 0) {
			size = WRBUFSZ;
			if (cnt < size) {
				size = cnt;
			}
			cnt -= size;
			if (ureadbuf(rn, &G_work.wa_wrbuf[0], size, offset) >= 0) {

				/*
				 * Output the characters.
				 */
				(*tsp->t_emuf.ef_out)(tsp, (unsigned char *)(&G_work.wa_wrbuf[0]), size);
			}
			offset += size;
			if (cnt > 0 && (G_keyin != NO || G_mousin != NO)) {

				/*
				 * Take care of characters entered from the
				 * keyboard and/or mouse changes.
				 */
				(*tsp->t_emuf.ef_edraw)(tsp);
				if (G_keyin != NO) {
					ttyinput();
				}
				if (G_mousin != NO) {
					mousinput();
				}
				(*tsp->t_emuf.ef_pdraw)(tsp);
			}
		}

		/*
		 * End drawing.
		 */
		(*tsp->t_emuf.ef_edraw)(tsp);

		/*
		 * Terminate the write request.
		 */
		TERMREQ(rn, offset, 0);

	} while (flag != NEWREQ && (tsp->t_stat & TTSTOP) == 0);

	return;
}	/* end of servewrit() */



/*
 * Serve a possible read request from the window terminal whose status is
 * pointed to by 'tsp'.
 * On entry it is assumed that it exist an item to read in the raw input
 * character buffer. However, any pending read requests does not have to
 * exist if 'flag' is OLDREQ. If 'flag' is NEWREQ the request is assumed
 * to not be in the queue, instead the necessary data are taken from the
 * request buffer.
 */

serveread(tsp, flag)
Register struct	wtermin	*tsp;	/* pointer to window terminal status */
int			flag;	/* new or old request flag */
{
	Register	unsigned char	c;	/* character */
	Register	unsigned char	mc;	/* map character */
	Register		 int	rn;	/* request number */
	Register		 int	bc;	/* byte count */
	Register		 int	cnt;	/* temporary */
	struct		ireq_hireq 	irhi;	/* to reread request */

	static	const	unsigned char	maptab[] = {
		000,000,000,000,000,000,000,000,
		000,000,000,000,000,000,000,000,
		000,000,000,000,000,000,000,000,
		000,000,000,000,000,000,000,000,
		000,'|',000,000,000,000,000,'`',
		'{','}',000,000,000,000,000,000,
		000,000,000,000,000,000,000,000,
		000,000,000,000,000,000,000,000,
		000,000,000,000,000,000,000,000,
		000,000,000,000,000,000,000,000,
		000,000,000,000,000,000,000,000,
		000,000,000,000,000,000,'~',000,
		000,'A','B','C','D','E','F','G',
		'H','I','J','K','L','M','N','O',
		'P','Q','R','S','T','U','V','W',
		'X','Y','Z',000,000,000,000,000
	};

	if (flag == NEWREQ) {

		/*
		 * It is a new request coming in.
		 */
		rn = G_rqst.ir_rn;
		bc = G_rqst.ir_bc;
	}
	else if (tsp->t_nsrrq.q_cnt <= 0) {
		return;		/* no read requests to serve */
	}
	else {

		/*
		 * We have a request on the queue to serve.
		 */
		tsp->t_nsrrq.q_cnt--;	/* one request less on the queue */
		rn = tsp->t_nsrrq.q_next;
		cnt = RERDRHI(rn, &irhi);
		if (cnt != sizeof(struct ireq_hireq)) {
			panicerr(HE_RRRQ, -cnt);
		}
		tsp->t_nsrrq.q_next = irhi.hirpa.hir_1;	/* next request in the queue */
		bc = irhi.irpa.ir_bc;
	}

	/*
	 * If there are not anything on the "processed" input buffer we have
	 * to collect a new item from the raw input buffer.
	 */
	if (tsp->t_ttyd.t_outq.nc_cc <= 0) {

restart:		/* jump back here if kill line */
		tsp->t_ttyd.t_outq.nc_cb[0] = '\0';
		tsp->t_ttyd.t_outq.nc_cb[1] = '\0';
		cnt = 2;

		while (tsp->t_ttyd.t_inq.rc_cc > 0) {	/* while anything left */
			c = tsp->t_ttyd.t_inq.rc_cb[tsp->t_ttyd.t_inq.rc_cf++];
			tsp->t_ttyd.t_inq.rc_cc--;
			if (tsp->t_ttyd.t_inq.rc_cf >= TTYHOG) {
				tsp->t_ttyd.t_inq.rc_cf = 0;
			}

			/*
			 * If canonical mode we have to do some conversions.
			 */
			if (tsp->t_ttyd.t_lflag & ICANON) {
				if (c == 0377) {	/* if delimiter */
					tsp->t_ttyd.t_delct--;
					break;
				}
				if (tsp->t_ttyd.t_outq.nc_cb[cnt-1] != '\\') {
					if (c == tsp->t_ttyd.t_ccs[VERASE]) {
						if (cnt > 2) {
							cnt--;
						}
						continue;
					}
					if (c == tsp->t_ttyd.t_ccs[VKILL]) {
						goto restart;
					}
					if (c == tsp->t_ttyd.t_ccs[VEOF]) {
						continue;	/* skip EOF character */
					}
				}
				else {
					mc = maptab[c];
					if (c == tsp->t_ttyd.t_ccs[VERASE] ||
					    c == tsp->t_ttyd.t_ccs[VKILL]) {
						mc = c;
					}
					if (mc != 0 && (mc == c || (tsp->t_ttyd.t_iflag & IUCLC))) {
						if (tsp->t_ttyd.t_outq.nc_cb[cnt-2] != '\\') {
							c = mc;
						}
						cnt--;
					}
				}
			}

			/*
			 * Insert next character in output queue.
			 */
			tsp->t_ttyd.t_outq.nc_cb[cnt++] = c;
		}
		tsp->t_ttyd.t_outq.nc_cc = cnt - 2;
		tsp->t_ttyd.t_outq.nc_cn = 2;
	}

	cnt = tsp->t_ttyd.t_outq.nc_cc;
	if (bc < cnt) {
		cnt = bc;
	}
	bc = uwritbuf(rn, (char *)(&tsp->t_ttyd.t_outq.nc_cb[tsp->t_ttyd.t_outq.nc_cn]), cnt, 0);
	tsp->t_ttyd.t_outq.nc_cc -= cnt;
	tsp->t_ttyd.t_outq.nc_cn += cnt;

	/*
	 * Terminate the request.
	 */
	TERMREQ(rn, bc, 0);

	return;
}	/* end of serveread() */



/*
 * This function copies text from the window to window text copy buffer to
 * the keyboard buffer for the specified window.
 */

#define		CPBUFSZ		128	/* size of temporary text buffer */

wtowcp(tsp)
Register struct wtermin	*tsp;	/* pointer to status for destination terminal window */
{
	Register unsigned char	*cp1;		/* pointer to text to copy */
	Register unsigned char	*cp2;		/* used to discard trailing spaces */
	Register unsigned char	*cp;		/* pointer to WDI text copy buffer */
	Register	  int	maxchrs;	/* max number of characters to copy */
	Register	  int	n;		/* number of characters to copy */
	unsigned	  char	buf[CPBUFSZ];	/* temporary buffer */
	unsigned	  char	*v_gcptxt();

	if (tsp->t_stat & CPTEXT) {

		/*
		 * There are text to copy to this window.
		 * The code below avoids that the keyboard buffer becomes
		 * full.
		 */
		DIMCHECK();
		cp = v_gcptxt(tsp->t_wn);
		while ((maxchrs = (TTYHOG - 2 - tsp->t_ttyd.t_inq.rc_cc) / 2) > 0) {
			if (maxchrs > CPBUFSZ) {
				maxchrs = CPBUFSZ;
			}
			cp1 = cp + tsp->t_cpcur.p_y * tsp->t_cpsz.s_x;
			cp2 = cp1 + tsp->t_cpsz.s_x - 1;
			cp1 += tsp->t_cpcur.p_x;

			/*
			 * Skip trailing spaces.
			 */
			while (cp2 >= cp1 && *cp2 == ' ') {
				cp2--;
			}
			n = cp2 - cp1 + 1;
			if (n >= maxchrs) {
				n = maxchrs;
				tsp->t_cpcur.p_x += n;
			}
			else {
				tsp->t_cpcur.p_x = 0;
				tsp->t_cpcur.p_y++;
			}

			/*
			 * Copy the text to the temporary buffer and then put
			 * it on the keyboard input buffer.
			 */
			cp2 = &buf[0];
			while (--n >= 0) {
				*cp2++ = *cp1++;
			}
			if (tsp->t_cpcur.p_x == 0) {
				if ((tsp->t_ttyd.t_iflag & ICRNL) == 0) {
					*cp2 = '\r';
				}
				else {
					*cp2 = '\n';
				}
				cp2++;
			}
			putonque(tsp, &buf[0], cp2 - &buf[0]);

			/*
			 * Check if the whole buffer has been copied.
			 */
			if (tsp->t_cpcur.p_y >= tsp->t_cpsz.s_y) {
				tsp->t_stat &= ~CPTEXT;
				v_dcptxt(tsp->t_wn);
				break;
			}
		}
	}

	return;
}	/* end of wtowcp() */



/*
 * Put the characters in the string 'str' on the input buffer for the terminal
 * window whose status is pointed to by 'tsp'.
 * If possible, pending read requests for the window are served.
 * If the output previously was stopped and now will be started, all pending
 * write requests for the window are served.
 */

/*
 * Macro to put a character on the raw character input queue.
 * 'ch' is the character to insert and 'tsp' a pointer to the terminal window
 * status structure.
 */
#define	PUTC(ch,tsp)	{ (tsp)->t_ttyd.t_inq.rc_cb[(tsp)->t_ttyd.t_inq.rc_cl++] = (ch); \
			  (tsp)->t_ttyd.t_inq.rc_cc++; \
			  if ((tsp)->t_ttyd.t_inq.rc_cl >= TTYHOG) \
				(tsp)->t_ttyd.t_inq.rc_cl = 0; }

putonque(tsp, str, cnt)
Register struct	wtermin	*tsp;		/* pointer to window terminal status */
unsigned	char	*str;		/* input string */
Register	int	cnt;		/* # of chars in string */
{
	Register unsigned short	iflag;		/* input mode flags */
	Register unsigned short	lflag;		/* line discipline flags */
	Register	  int	c;		/* character */
	Register	  int	serveflg;	/* anything to serve flag */
	Register unsigned char	*bufp;		/* pointer into echo buffer */
	unsigned	  char	buf[32];	/* echo buffer */

	iflag = tsp->t_ttyd.t_iflag;
	lflag = tsp->t_ttyd.t_lflag;
	serveflg = NO;
	bufp = &buf[0];

	/*
	 * Now process the characters one by one.
	 */
	while (--cnt >= 0) {
		c = *str++ & 0377;
		if (iflag & ISTRIP) {
			c &= 0177;
		}

		if (iflag & IXON) {
			if (c == CSTOP) {

				/*
				 * The output shall be stopped.
				 */
				tsp->t_stat |= TTSTOP;
				continue;
			}
			else if (tsp->t_stat & TTSTOP) {

				/*
				 * The output has previously been stopped by
				 * CTRL-S.
				 * NOTE: Here the IXANY flag is always supposed
				 * to be set:
				 * The output shall be started again. Serve all
				 * requests waiting to write in this window.
				 */
				tsp->t_stat &= ~TTSTOP;
				servewrit(tsp, OLDREQ);
			}
			if (c == CSTART) {
				continue;	/* skip */
			}
		}	/* if (iflag & IXON) */

		if (lflag & ISIG) {
			if ((unsigned char)c == tsp->t_ttyd.t_ccs[VQUIT] ||
			    (unsigned char)c == tsp->t_ttyd.t_ccs[VINTR]) {

				/*
				 * An INTERRUPT or QUIT signal shall be
				 * generated, but first flush the input and
				 * output queues for this window.
				 */
				if ((lflag & NOFLSH) == 0) {
					flushout(tsp);
					flushtty(tsp);
					serveflg = NO;
				}
				if ((unsigned char)c == tsp->t_ttyd.t_ccs[VINTR]) {
					c = SIGINT;
				}
				else {
					c = SIGQUIT;
				}
				SIGPGRP(tsp->t_pgid, c);	/* send the signal */
				continue;			/* next character */
			}
		}

		if (c == '\n' && (iflag & INLCR)) {
			c = '\r';
		}
		else if (c == '\r') {
			if (iflag & IGNCR) {
				continue;	/* skip CR */
			}
			if (iflag & ICRNL) {
				c = '\n';
			}
		}

		if (tsp->t_ttyd.t_inq.rc_cc >= TTYHOG - 1) {
			flushtty(tsp);		/* flush buffer if full */
			serveflg = NO;
		}

		if ((iflag & IUCLC) && c >= 'A' && c <= 'Z') {
			c += 'a' - 'A';		/* convert to lower case */
		}

		/*
		 * Now we are ready to put the character on the input queue.
		 */
		PUTC(c, tsp);

		/*
		 * If it isn't canonical input or it is a character which
		 * completes an input line, we have one more item to serve
		 * read requests.
		 */
		if ((lflag & ICANON) == 0 || c == '\n' || (unsigned char)c == tsp->t_ttyd.t_ccs[VEOF]) {
			if (lflag & ICANON) {
				PUTC(0377, tsp);	/* put in delimiter */
				tsp->t_ttyd.t_delct++;	/* one more item */
			}
			serveflg = YES;			/* we have something to serve with */
		}

		/*
		 * Finish by echo the character (if echo on).
		 */
		if ((unsigned char)c == tsp->t_ttyd.t_ccs[VERASE] &&
		    (lflag & (ICANON | ECHOE) == (ICANON | ECHOE))) {
			c = '\b';
		}
		if (bufp >= &buf[32-4]) {
			winecho(tsp, &buf[0], bufp - &buf[0]);
			bufp = &buf[0];
		}
		if (lflag & ECHO) {

			/*
			 * Echo the character.
			 */
			*bufp++ = c;
		}
		if (lflag & ICANON) {
			if ((c == '\n' && (lflag & (ECHO | ECHONL)) == ECHONL) ||
			    ((unsigned char)c == tsp->t_ttyd.t_ccs[VKILL] && (lflag & ECHOK))) {
				*bufp++ = '\n';
			}
			if ((unsigned char)c == tsp->t_ttyd.t_ccs[VERASE] && (lflag & ECHOE)) {
				*bufp++ = ' ';
				*bufp++ = '\b';
			}
		}
	}	/* while (--cnt >= 0) */
	if ((cnt = bufp - &buf[0]) > 0) {
		winecho(tsp, &buf[0], cnt);
	}

	/*
	 * Serve old requests if we have anything to serve with.
	 */
	if (serveflg != NO) {
		if (tsp->t_sigs.s_kysig > 0 && tsp->t_nsrrq.q_cnt <= 0) {

			/*
			 * Send the keyboard signal.
			 */
			SIGPGRP(tsp->t_pgid, tsp->t_sigs.s_kysig);
			tsp->t_sigs.s_kysig = 0;
		}
		serveread(tsp, OLDREQ);
	}

	return;
}	/* end of putonque() */

#undef	PUTC()



/*
 * Echo characters in a window.
 */

static
winecho(tsp, cp, len)
struct	wtermin	*tsp;		/* pointer to terminal window status */
unsigned char	*cp;		/* pointer to characters to echo */
int		len;		/* number of characters to echo */
{
	/*
	 * Prepare for drawing in the window.
	 */
	(*tsp->t_emuf.ef_pdraw)(tsp);

	/*
	 * Now echo the characters.
	 */
	(*tsp->t_emuf.ef_out)(tsp, cp, len);

	/*
	 * Drawing is finished.
	 */
	(*tsp->t_emuf.ef_edraw)(tsp);

	return;
}	/* end of winecho() */



/*
 * Flush both the character input buffers for a window terminal.
 */

flushtty(tsp)
Register struct	wtermin	*tsp;	/* pointer to window terminal status */
{
	tsp->t_ttyd.t_inq.rc_cc = 0;
	tsp->t_ttyd.t_inq.rc_cf = tsp->t_ttyd.t_inq.rc_cl = 0;
	tsp->t_ttyd.t_outq.nc_cc = 0;
	tsp->t_ttyd.t_delct = 0;

	return;
}	/* end of flushtty() */



/*
 * Flush the write requests for a window terminal.
 */

flushout(tsp)
Register struct	wtermin	*tsp;	/* pointer to window terminal status */
{
	while (tsp->t_nswrq.q_cnt > 0) {
		tsp->t_stat &= ~TTSTOP;
		servewrit(tsp, OLDREQ);
	}

	return;
}	/* end of flushout() */



/*
 * This function sets the raw input buffer delimiter count to the correct
 * value. This must be done when switching from canonical to non-canonical
 * modes and back again. This function is always called when the ICANON
 * flag may has changed.
 */

cntdelim(tsp)
Register struct	wtermin	*tsp;	/* pointer to window terminal status */
{
	Register unsigned char	*cp;	/* pointer into raw input buffer */
	Register	  int	cnt;	/* counter */

	cnt = tsp->t_ttyd.t_inq.rc_cc;
	cp = &tsp->t_ttyd.t_inq.rc_cb[tsp->t_ttyd.t_inq.rc_cf];
	tsp->t_ttyd.t_delct = 0;
	while (--cnt >= 0) {
		if (*cp == 0377) {
			tsp->t_ttyd.t_delct++;
		}
		cp++;
		if (cp >= &tsp->t_ttyd.t_inq.rc_cb[TTYHOG]) {
			cp = &tsp->t_ttyd.t_inq.rc_cb[0];
		}
	}

	return;
}	/* end of cntdelim() */



/*
 * Create a new window. An appropriate value to terminate the create
 * request is returned.
 */

int
creatwin(lu, tsp, wdp)
Register	int	lu;	/* logical unit number for the window */
Register struct	wtermin	*tsp;	/* pointer to terminal window status */
Register struct	windat	*wdp;	/* pointer to data for window to create */
{
	Register int	 rstat;	/* return status */
	Register int	 tmp;	/* temporary */
	Register window	 *winp;	/* pointer to WDI window data */
	col_t		 ts_mapcol();

	/*
	 * Map the font number for the window to the corresponding symbol
	 * number and check that the specified signals are OK.
	 */
	if ((tmp = mapfont(lu, wdp->wd_symb)) < 0 ||
	    wdp->wd_clsig < 0 || wdp->wd_clsig >= NSIG ||
	    wdp->wd_chsig < 0 || wdp->wd_chsig >= NSIG ||
	    wdp->wd_tsig < 0 || wdp->wd_tsig >= NSIG ||
	    wdp->wd_ntsig < 0 || wdp->wd_ntsig >= NSIG ||
	    wdp->wd_ttyp < 0 || wdp->wd_ttyp > T_MAXTRM ||
	    G_emuf[wdp->wd_ttyp].ef_creat == NULL) {
		return(-V_ILPARA);
	}
	v_cpmem((char *)&G_emuf[wdp->wd_ttyp], (char *)&tsp->t_emuf, sizeof(struct temuf));
	if (loadfont(tmp) != OK) {
		return(-V_NOSYMB);
	}
	if ((rstat = (*tsp->t_emuf.ef_creat)(lu, tsp, wdp)) == 0) {

		/*
		 * Copy the data to the WDI 'window' structure.
		 */
		winp = &G_work.wa_win.wa_win2;
		winp->w_virt.r_o.p_x = wdp->wd_vxorg;
		winp->w_virt.r_o.p_y = wdp->wd_vyorg;
		winp->w_virt.r_s.s_x = wdp->wd_vxsz;
		winp->w_virt.r_s.s_y = wdp->wd_vysz;
		winp->w_wind.r_o.p_x = wdp->wd_wxorg;
		winp->w_wind.r_o.p_y = wdp->wd_wyorg;
		winp->w_wind.r_s.s_x = wdp->wd_wxsz;
		winp->w_wind.r_s.s_y = wdp->wd_wysz;
		winp->w_bcolr = ts_mapcol(lu, wdp->wd_bbcol);
		winp->w_fcolr = ts_mapcol(lu, wdp->wd_bfcol);
		winp->w_cbcolr = wdp->wd_wbcol;
		winp->w_cfcolr = wdp->wd_wfcol;
		winp->w_invmsk = wdp->wd_imsk;
		winp->w_border = wdp->wd_bord;
		winp->w_symbl = ((struct ichrgen *)m_find(MR_FONT, tmp))->ic_cgn;
		winp->w_boxes = wdp->wd_box;
		winp->w_flags = wdp->wd_flags;

		/*
		 * Now we are ready to create the window.
		 */
		DIMCHECK();
		if ((rstat = -v_wopen(winp)) <= 0) {
			tsp->t_wn = -rstat;
			tsp->t_lu = lu;
			G_wtowt[tsp->t_wn] = lu;

			/*
			 * Remember that this window has used the initial
			 * font.
			 */
			usefont(tsp->t_wn, tmp);

			/*
			 * Find the size in units of pixels.
			 */
			v_wstat(tsp->t_wn, winp);
			tsp->t_virt.s_x = winp->w_virt.r_s.s_x;
			tsp->t_virt.s_y = winp->w_virt.r_s.s_y;

			initrm2(tsp, wdp, tmp);
			rstat = 0;
		}
		else if (tsp->t_emuf.ef_crfail != NULL) {
			(*tsp->t_emuf.ef_crfail)(lu);
		}
	}

	return(rstat);
}	/* end of creatwin() */



/*
 * Initialize the window terminal status structure for a window (this must be
 * done when the window is opened).
 */

initrm1(tsp)
Register struct	wtermin	*tsp;	/* pointer to window terminal status */
{
	tsp->t_stat = 0;
	tsp->t_pgid = -GETPGID(G_rqst.ir_rn);
	tsp->t_sigs.s_kysig = 0;
	tsp->t_nsrrq.q_cnt = 0;
	tsp->t_nswrq.q_cnt = 0;
	tsp->t_ttyd.t_delct = 0;
	tsp->t_ttyd.t_iflag = BRKINT | IGNPAR | ISTRIP | ICRNL | IXON | IXANY;
	tsp->t_ttyd.t_oflag = OPOST | ONLCR | TAB1 | TAB2;
	tsp->t_ttyd.t_cflag = B9600 | CS7 | CREAD | PARENB | HUPCL;
	tsp->t_ttyd.t_lflag = ISIG | ICANON | ECHO | ECHOE | ECHOK;

	/*
	 * The control characters VERASE and VKILL which normally are set to
	 * '#' and '@' by default have been replaced by BACKSPACE and CTRL-X.
	 */
	v_cpmem("\177\034\b\030\004\0\0\0\004\0", (char *)&tsp->t_ttyd.t_ccs[0], NCC + 2);
	tsp->t_ttyd.t_ispeed = tsp->t_ttyd.t_ospeed = B9600;
	tsp->t_ttyd.t_inq.rc_cc = 0;
	tsp->t_ttyd.t_inq.rc_cf = 0;
	tsp->t_ttyd.t_inq.rc_cl = 0;
	tsp->t_ttyd.t_outq.nc_cc = 0;

	return;
}	/* end of initrm1() */



/*
 * More initialization of the window terminal status structure (this must be
 * done immediately after the window has been created).
 */

static
initrm2(tsp, winp, fn)
Register struct	wtermin	*tsp;	/* pointer to window terminal status */
Register struct	windat	*winp;	/* pointer to obtained window data */
int			fn;	/* font number */
{
	Register int	wn;		/* window number */
	Register int	(*ntfunc)();	/* function to call when moved from top */
	int		clossig();
	int		chngsig();
	int		topsig();
	int		ntopsig();

	wn = tsp->t_wn;
	tsp->t_stat |= CREATED;
	if (winp->wd_flags & W_STEXT) {
		tsp->t_stat |= TXTSAV;
	}
	tsp->t_bcol = winp->wd_wbcol;
	tsp->t_fcol = winp->wd_wfcol;
	tsp->t_font.f_font = -1;		/* impossible font */
	tsp->t_ttyp = winp->wd_ttyp;
	tsp->t_tflgs = winp->wd_tflgs;
	(*tsp->t_emuf.ef_init)(tsp, winp, fn);

	/*
	 * Set up the keyboard to the initial state.
	 */
	kb_init(tsp);

	/*
	 * Adjust the palette.
	 */
	if (v_wtol(wn) == 0) {
		setuppal(wn);
	}

	if ((tsp->t_sigs.s_clsig = winp->wd_clsig) != 0) {
		v_clact(wn, clossig);
	}
	if ((tsp->t_sigs.s_chsig = winp->wd_chsig) != 0) {
		v_chact(wn, chngsig);
	}
	tsp->t_sigs.s_tsig = winp->wd_tsig;
	ntfunc = NULL;
	if ((tsp->t_sigs.s_ntsig = winp->wd_ntsig) != 0) {
		ntfunc = ntopsig;
	}
	v_levact(wn, topsig, ntfunc);

	return;
}	/* end of initrm2() */



/*
 * This function is used to serve WIOALTER I/O-control requests.
 * An appropriate value to terminate the request with is returned.
 */

int
alterwin(wn)
int	wn;	/* WDI window number */
{
	Register	int	rstat;		/* return status */
	Register union	wrkarea	*wap;		/* pointer to work area */

	/*
	 * Copy the data obtained from the request to an appropriate
	 * structure.
	 */
	wap = &G_work;
	wap->wa_alt.wa_alt2.w_virt.r_o.p_x = wap->wa_alt.wa_alt1.ad_vxorg;
	wap->wa_alt.wa_alt2.w_virt.r_o.p_y = wap->wa_alt.wa_alt1.ad_vyorg;
	wap->wa_alt.wa_alt2.w_wind.r_o.p_x = wap->wa_alt.wa_alt1.ad_wxorg;
	wap->wa_alt.wa_alt2.w_wind.r_o.p_y = wap->wa_alt.wa_alt1.ad_wyorg;
	wap->wa_alt.wa_alt2.w_wind.r_s.s_x = wap->wa_alt.wa_alt1.ad_wxsz;
	wap->wa_alt.wa_alt2.w_wind.r_s.s_y = wap->wa_alt.wa_alt1.ad_wysz;

	/*
	 * Call the WDI.
	 */
	DIMCHECK();
	if ((rstat = -v_walter(wn, &wap->wa_alt.wa_alt2)) < 0) {
		rstat = 0;
	}

	return(rstat);
}	/* end of alterwin() */


/*
 * This function is used to serve WIOSTAT I/O-control requests.
 * Zero is returned if no errors, otherwise an appropriate value to terminate
 * the request with.
 */

int
statwin(tsp)
Register struct	wtermin	*tsp;	/* pointer to terminal window status */
{
	Register	int	rstat;	/* return status */
	Register union	wrkarea	*wap;	/* pointer to work area */

	wap = &G_work;

	/*
	 * Get the window status from the WDI and then move it to an
	 * appropriate structure.
	 */
	if ((rstat = -v_wstat(tsp->t_wn, &wap->wa_win.wa_win2)) <= 0) {
		wap->wa_win.wa_win1.wd_vxorg = wap->wa_win.wa_win2.w_virt.r_o.p_x;
		wap->wa_win.wa_win1.wd_vyorg = wap->wa_win.wa_win2.w_virt.r_o.p_y;
		wap->wa_win.wa_win1.wd_vxsz = wap->wa_win.wa_win2.w_virt.r_s.s_x;
		wap->wa_win.wa_win1.wd_vysz = wap->wa_win.wa_win2.w_virt.r_s.s_y;
		wap->wa_win.wa_win1.wd_wxorg = wap->wa_win.wa_win2.w_wind.r_o.p_x;
		wap->wa_win.wa_win1.wd_wyorg = wap->wa_win.wa_win2.w_wind.r_o.p_y;
		wap->wa_win.wa_win1.wd_wxsz = wap->wa_win.wa_win2.w_wind.r_s.s_x;
		wap->wa_win.wa_win1.wd_wysz = wap->wa_win.wa_win2.w_wind.r_s.s_y;
		wap->wa_win.wa_win1.wd_bbcol = wap->wa_win.wa_win2.w_bcolr;
		wap->wa_win.wa_win1.wd_bfcol = wap->wa_win.wa_win2.w_fcolr;
		wap->wa_win.wa_win1.wd_wbcol = wap->wa_win.wa_win2.w_cbcolr;
		wap->wa_win.wa_win1.wd_wfcol = wap->wa_win.wa_win2.w_cfcolr;
		wap->wa_win.wa_win1.wd_imsk = wap->wa_win.wa_win2.w_invmsk;
		wap->wa_win.wa_win1.wd_bord = wap->wa_win.wa_win2.w_border;
		wap->wa_win.wa_win1.wd_symb = wap->wa_win.wa_win2.w_symbl;
		wap->wa_win.wa_win1.wd_box = wap->wa_win.wa_win2.w_boxes;
		wap->wa_win.wa_win1.wd_flags = wap->wa_win.wa_win2.w_flags;
		wap->wa_win.wa_win1.wd_ttyp = tsp->t_ttyp;
		wap->wa_win.wa_win1.wd_tflgs = tsp->t_tflgs;
		wap->wa_win.wa_win1.wd_clsig = tsp->t_sigs.s_clsig;
		wap->wa_win.wa_win1.wd_chsig = tsp->t_sigs.s_chsig;
		wap->wa_win.wa_win1.wd_tsig = tsp->t_sigs.s_tsig;
		wap->wa_win.wa_win1.wd_ntsig = tsp->t_sigs.s_ntsig;
		rstat = 0;
	}

	return(rstat);
}	/* end of statwin() */



/*
 * This function closes a window and does some clean up.
 */

rmwin(tsp, lu)
Register struct	wtermin	*tsp;	/* pointer to window terminal status */
Register	int	lu;	/* lu number for the window */
{
	termbad(tsp);		/* terminate requests with bad status */
	if (tsp->t_stat & CREATED) {
		DIMCHECK();
		v_wclose(tsp->t_wn);
		freefont(tsp->t_wn);
		m_free(MR_FNKEY, tsp->t_wn);
		if (tsp->t_emuf.ef_close != NULL) {
			(*tsp->t_emuf.ef_close)(tsp);
		}
	}

	/*
	 * Free memory.
	 */
	m_free(MR_WTERM, lu);
	m_free(MR_PALTAB, lu);
	m_free(MR_FLASH, lu);
	m_free(MR_COLMAP, lu);
	m_free(MR_FNTMAP, lu);

	/*
	 * If no more windows remains make sure that the global palette table
	 * is set up and turn off everything on the keyboard.
	 */
	if (v_opncnt() == 0) {
		setuppal(MAXWINS);
		kb_quit();
	}

	return;
}	/* end of rmwin() */



/*
 * This function is used to serve WIOICON I/O-control requests.
 * Zero is returned if no errors, otherwise an appropriate value to terminate
 * the request with.
 */

int
creaticon(lu, wn)
int	lu;		/* logical unit number */
int	wn;		/* WDI window number */
{
	Register	int	rstat;	/* return status */
	Register union	wrkarea	*wap;	/* pointer to work area */
	col_t			ts_mapcol();

	/*
	 * Copy the data received from the request to an appropriate
	 * structure.
	 */
	wap = &G_work;
	wap->wa_ic.wa_ic2.i_area.r_o.p_x = wap->wa_ic.wa_ic1.id_xorg;
	wap->wa_ic.wa_ic2.i_area.r_o.p_y = wap->wa_ic.wa_ic1.id_yorg;
	wap->wa_ic.wa_ic2.i_area.r_s.s_x = wap->wa_ic.wa_ic1.id_xsz;
	wap->wa_ic.wa_ic2.i_area.r_s.s_y = wap->wa_ic.wa_ic1.id_ysz;
	v_cpmem(&wap->wa_ic.wa_ic1.id_seq[0], &wap->wa_ic.wa_ic2.i_seq[0], ISEQLEN);
	wap->wa_ic.wa_ic2.i_invmsk = ts_mapcol(lu, wap->wa_ic.wa_ic1.id_imsk);
	wap->wa_ic.wa_ic2.i_flags = wap->wa_ic.wa_ic1.id_flags;

	/*
	 * Now we are ready to call the WDI.
	 */
	DIMCHECK();
	if ((rstat = -v_wicon(wn, &wap->wa_ic.wa_ic2)) <= 0) {
		wap->wa_ic.wa_ic1.id_id = -rstat;
		rstat = 0;
	}

	return(rstat);
}	/* end of creaticon() */



/*
 * This function is used to serve the WIOMPNT I/O-control request.
 * An appropriate value to terminate the request with is returned.
 */

int
newmp(wn)
Register int	wn;	/* window number or MAXWINS */
{
	Register	int	tmp;	/* various uses */
	Register union	wrkarea	*wap;	/* pointer to mouse pointer data */
	col_t			ts_mapcol();

	wap = &G_work;

	/*
	 * Map the colours.
	 */
	if (wn == MAXWINS) {
		wap->wa_md.wa_md2.m_bcolr = G_cmt.cm_tbl[wap->wa_md.wa_md1.md_bcol%CMAPSZ];
		wap->wa_md.wa_md2.m_fcolr = G_cmt.cm_tbl[wap->wa_md.wa_md1.md_fcol%CMAPSZ];
	}
	else {
		tmp = G_wtowt[wn];
		wap->wa_md.wa_md2.m_bcolr = ts_mapcol(tmp, wap->wa_md.wa_md1.md_bcol);
		wap->wa_md.wa_md2.m_fcolr = ts_mapcol(tmp, wap->wa_md.wa_md1.md_fcol);
	}

	/*
	 * Copy the rest of the mouse pointer data.
	 */
	wap->wa_md.wa_md2.m_size.s_x = wap->wa_md.wa_md1.md_xsz;
	wap->wa_md.wa_md2.m_size.s_y = wap->wa_md.wa_md1.md_ysz;
	wap->wa_md.wa_md2.m_point.p_x = wap->wa_md.wa_md1.md_xpnt;
	wap->wa_md.wa_md2.m_point.p_y = wap->wa_md.wa_md1.md_ypnt;
	v_cpmem((char *)&wap->wa_md.wa_md1.md_bg[0], (char *)&wap->wa_md.wa_md2.m_bg[0],
		32 * sizeof(dword));
	v_cpmem((char *)&wap->wa_md.wa_md1.md_fg[0], (char *)&wap->wa_md.wa_md2.m_fg[0],
		32 * sizeof(dword));

	/*
	 * Now we are ready to call the WDI.
	 */
	DIMCHECK();
	if ((tmp = -v_mpnt(wn, &wap->wa_md.wa_md2)) < 0) {
		tmp = 0;
	}

	return(tmp);
}	/* end of newmp() */



/*
 * Load a new colour map table for a window.
 * An appropriate value to terminate the request with is returned.
 */

int
ldcolmap(rqn, lu)
int	rqn;		/* request number */
int	lu;		/* logical unit number */
{
	Register struct	colmap	*cmp;	/* pointer to colour map table */
	Register	int	flag;	/* flag */
	Register	int	rstat;	/* return status */

	flag = NO;
	if ((cmp = (struct colmap *)m_find(MR_COLMAP, lu)) == NULL) {

		/*
		 * We have to allocate space for the colour map table.
		 */
		flag = YES;
		if ((cmp = (struct colmap *)m_alloc((long)sizeof(struct colmap), MR_COLMAP, lu)) == NULL) {
			return(-V_NOMEM);
		}
	}
	if ((rstat = ldckcmap(rqn, cmp)) != 0) {

		/*
		 * Failed to load new colour map table.
		 */
		if (flag != NO) {
			m_free(MR_COLMAP, lu);
		}
	}

	return(rstat);
}	/* end of ldcolmap() */



/*
 * Read a colour map table from the users memory and check if the table
 * contains legal colour numbers. If so copy the colour table to the
 * specified location.
 * An appropriate value to terminate the request with is returned.
 */

int
ldckcmap(rqn, cmp)
int		rqn;		/* request number */
struct	colmap	*cmp;		/* pointer to destination of colour map table */
{
	Register col_t	*cp;	/* pointer into colour map table */
	Register int	i;	/* counter */
	Register int	rstat;	/* return status */

	if ((rstat = ureadbuf(rqn, (char *)&G_work.wa_cmap, sizeof(struct colmap), 0)) >= 0) {
		i = CMAPSZ;
		rstat = 0;
		cp = &G_work.wa_cmap.cm_tbl[0];
		do {
			if (*cp >= CMAPSZ) {
				return(-V_ILPARA);
			}
			cp++;
		} while (--i > 0);
		v_cpmem((char *)&G_work.wa_cmap, (char *)cmp, sizeof(struct colmap));
	}

	return(rstat);
}	/* end of ldckcmap() */



/*
 * Load a new font map table for a window.
 * An appropriate value to terminate the request with is returned.
 */

int
ldfontmap(rqn, lu)
int	rqn;		/* request number */
int	lu;		/* logical unit number for window */
{
	Register struct	fontmap	*fmp;	/* pointer to font map table */
	Register	int	flag;	/* flag */
	Register	int	rstat;	/* return status */

	flag = NO;
	if ((fmp = (struct fontmap *)m_find(MR_FNTMAP, lu)) == NULL) {
		flag = YES;
		if ((fmp = (struct fontmap *)m_alloc((long)sizeof(struct fontmap), MR_FNTMAP, lu)) == NULL) {
			return(-V_NOMEM);
		}
	}
	if ((rstat = ldckfmap(rqn, fmp)) != 0) {

		/*
		 * Failed to load the font map table.
		 */
		if (flag != NO) {
			m_free(MR_FNTMAP, lu);
		}
	}

	return(rstat);
}	/* end of ldfontmap() */



/*
 * Read a font map table from the users memory and check if the table
 * contains legal font numbers. If so copy the font table to the specified
 * location.
 * An appropriate value to terminate the request with is returned.
 */

int
ldckfmap(rqn, fmp)
int		rqn;		/* request number */
struct	fontmap	*fmp;		/* pointer to destination of font map table */
{
	Register short	*fp;	/* pointer into font map table */
	Register int	i;	/* counter */
	Register int	rstat;	/* return status */

	if ((rstat = ureadbuf(rqn, (char *)&G_work.wa_fmap, sizeof(struct fontmap), 0)) >= 0) {
		i = 2 * FMAPSZ;
		rstat = 0;
		fp = &G_work.wa_fmap.fm_tbl[0];
		do {
			if (*fp < 0 || *fp > FMAXNO) {
				return(-V_ILPARA);
			}
			fp++;
		} while (--i > 0);
		v_cpmem((char *)&G_work.wa_fmap, (char *)fmp, sizeof(struct fontmap));
	}

	return(rstat);
}	/* end of ldckfmap() */



/*
 * Map a font number for the window with the specified logical unit number.
 */

int
mapfont(lu, fn)
int		lu;		/* logical unit number for window */
Register int	fn;		/* font number to map */
{
	Register struct	fontmap	*fmp;	/* pointer to font map table */
	Register	short	*fp;	/* pointer into font map table */
	Register	int	i;	/* counter */

	if (fn < 0 || fn > FMAXNO) {

		/*
		 * Illegal font number.
		 */
		return(-1);
	}
	if ((fmp = (struct fontmap *)m_find(MR_FNTMAP, lu)) == NULL) {
		if (G_fmtflg == NO) {
			return(fn);	/* global font table is the default */
		}
		fmp = &G_fmt;
	}
	fp = &fmp->fm_tbl[0];
	i = FMAPSZ;
	do {
		if (*fp == (short)fn) {
			return(*(fp + 1));	/* found the mapping */
		}
		fp += 2;
	} while (--i > 0);

	return(fn);
}	/* end of mapfont() */



/*
 * This function is used to serve the I/O-control request to write (change)
 * the whole palette table for a window.
 * An appropriate value to terminate the request with is returned.
 */

int
wrpaltab(rn, lu, wn)
int	rn;		/* request number */
int	lu;		/* logical unit number */
int	wn;		/* WDI window number */
{
	Register unsigned char	*ptp;	/* pointer to palette table for window */
	Register	  int	rstat;	/* return status */

	if ((rstat = ureadbuf(rn, (char *)&G_work.wa_palt[0], 3 * 256 * sizeof(unsigned char), 0)) >= 0) {
		if ((ptp = (unsigned char *)m_find(MR_PALTAB, lu)) == NULL &&
		    (ptp = (unsigned char *)m_alloc((long)(3 * 256 * sizeof(unsigned char)),
		     MR_PALTAB, lu)) == NULL) {

			/*
			 * We failed to allocate memory for the table.
			 */
			rstat = -V_NOMEM;
		}
		else {
			v_cpmem((char *)&G_work.wa_palt[0], (char *)ptp, 3 * 256 * sizeof(unsigned char));
			rstat = 0;

			/*
			 * If it is the top level window, modify the palette.
			 */
			if (v_wtol(wn) == 0) {
				DIMCHECK();
				setuppal(wn);
			}
		}
	}

	return(rstat);
}	/* end of wrpaltab() */



/*
 * This function is used to serve the I/O-control request to read the whole
 * palette table for a window.
 * An appropriate value to terminate the request with is returned.
 */

int
rdpaltab(rn, lu)
int	rn;		/* request number */
int	lu;		/* logical unit number */
{
	Register	  int	rstat;	/* return status */
	Register unsigned char	*ptp;	/* pointer to palette table for window */

	if ((ptp = (unsigned char *)m_find(MR_PALTAB, lu)) == NULL) {

		/*
		 * This window uses the global palette table.
		 */
		ptp = &G_paldata[0];
	}

	/*
	 * Write the table to the users buffer and return.
	 */
	if ((rstat = uwritbuf(rn, (char *)ptp, 3 * 256 * sizeof(unsigned char), 0)) > 0) {
		rstat = 0;
	}

	return(rstat);
}	/* end of rdpaltab() */



/*
 * This function is used to serve the I/O-control request to program the top
 * row function keys.
 * An appropriate value to terminate the request with is returned.
 */

int
fnkey(rn, wn)
int	rn;		/* request number */
int	wn;		/* WDI window number */
{
	Register		 int	tmp;		/* various uses */
	Register		 char	*oldp;		/* pointer to old function key string */
	Register		 char	*newp;		/* pointer to new function key string */
	struct			 wfnkey	fk;		/* function key header */
	static	 const	unsigned char	fkeymap[] = {	/* function key map table */
		KB_F1,  KB_F2,  KB_F3,  KB_F4,  KB_F5,
		KB_F6,  KB_F7,  KB_F8,  KB_F9,  KB_F10,
		KB_F11, KB_F12, KB_F13, KB_F14, KB_F15,
		KB_F16, KB_F17, KB_F18, KB_F19, KB_F20
	};

	/*
	 * Get the function key header from the user.
	 */
	if ((tmp = ureadbuf(rn, (char *)&fk, sizeof(struct wfnkey), 0)) < 0) {
		return(tmp);
	}

	/*
	 * Check that the parameters are OK. The maximal length of the string
	 * is arbitrary.
	 */
	if (fk.wfn_key < 1 || fk.wfn_key > 20 || fk.wfn_len < 0 || fk.wfn_len > 1024) {
		return(-V_ILPARA);
	}

	/*
	 * Compute the code used internally for the function key.
	 */
	tmp = fkeymap[fk.wfn_key-1];
	switch (fk.wfn_kstat) {
	case WFN_N:		/* not shift, not control */
		break;
	case WFN_S:		/* shift, not control */
		tmp |= KB_FSHFT;
		break;
	case WFN_C:		/* not shift, control */
		tmp |= KB_FCTRL;
		break;
	case WFN_SC:		/* shift, control */
		tmp |= KB_FSHFT | KB_FCTRL;
		break;
	default:		/* illegal */
		return(-V_ILPARA);
	}

	/*
	 * Find a possible old programming of the key.
	 */
	oldp = m_find(MR_FNKEY, wn);
	while (oldp != NULL && *((int *)oldp) != tmp) {
		oldp = m_fnext(oldp);
	}

	/*
	 * If length is greater than zero. Copy the string from the user.
	 */
	if (fk.wfn_len > 0) {
		if ((newp = m_alloc((long)(2 * sizeof(int) + fk.wfn_len), MR_FNKEY, wn)) == NULL) {
			return(-V_NOMEM);
		}
		*((int *)newp) = tmp;
		*((int *)newp + 1) = fk.wfn_len;
		if ((tmp = ureadbuf(rn, newp + 2 * sizeof(int), fk.wfn_len, sizeof(struct wfnkey))) < 0) {
			m_free1(newp);
			return(tmp);
		}
	}

	/*
	 * If the key has been programmed before, free the corresponding
	 * string.
	 */
	if (oldp != NULL) {
		m_free1(oldp);
	}

	return(0);
}	/* end of fnkey() */



/*
 * This function is used to serve the bitmap status I/O-control request.
 * An appropriate value to terminate the request with is returned.
 */

int
biostat(rn, wn)
int	rn;		/* request number */
int	wn;		/* WDI window number */
{
	Register int	  rstat;	/* return status */
	int		  width;	/* bitmap pixel width */
	int		  height;	/* bitmap pixel height */
	int		  bpp;		/* bits per pixel */
	struct	 bmapstat bmstat;	/* bitmap status structure */

	if ((rstat = -v_bmstat(wn, &width, &height, &bpp)) <= 0) {
		bmstat.bs_mwidth = width;
		bmstat.bs_mheight = height;
		bmstat.bs_bpp = bpp;
		if ((rstat = uwritbuf(rn, (char *)&bmstat, sizeof(struct bmapstat), 0)) > 0) {
			rstat = 0;
		}
	}

	return(rstat);
}	/* end of biostat() */



/*
 * This function is used to serve the bitmap status I/O-control request.
 * An appropriate value to terminate the request with is returned.
 */

int
biodump(rn, wn)
int	rn;		/* request number */
int	wn;		/* WDI window number */
{
	Register	  int	  rstat;	/* return status */
	Register	  long	  size;		/* amount to allocate */
	Register unsigned char	  *p;		/* pointer to bitmap dump area */
	struct		  bmappar bmpar;	/* bitmap parameter structure */

	if ((rstat = ureadbuf(rn, (char *)&bmpar, sizeof(struct bmappar), 0)) >= 0) {
		if ((size = bmpar.bm_xsz * bmpar.bm_ysz) < 0) {
			rstat = -V_ILPARA;
		}
		else if ((p = (unsigned char *)m_alloc(size, MR_TEMP, 0)) == NULL) {
			rstat = -V_NOMEM;
		}
		else {
			if ((rstat = -v_bmdump(wn, bmpar.bm_xorg, bmpar.bm_yorg,
					       bmpar.bm_xsz, bmpar.bm_ysz, p)) <= 0) {
				if ((rstat = uwritbuf(rn, (char *)p, (int)size,
				     sizeof(struct bmappar))) > 0) {
				     	rstat = 0;
				}
			}
			m_free(MR_TEMP, 0);
		}
	}

	return(rstat);
}	/* end of biodump() */



/*
 * Routine used to clean up when a terminate signal is received or the
 * "super" channel is closed.
 */

terminate()
{
	Register	int	lu;	/* logical unit number */
	Register struct	wtermin	*tsp;	/* pointer to window terminal status */
#ifdef PICTINT
	Register struct	wpictur	*psp;	/* pointer to "Picture Window" status */
	Register struct	pdpstat	*pdp;	/* pointer to P.D.P. data */
	Register struct	pdpstat	*pdp2;	/* pointer to P.D.P. data */
	Register	int	j;	/* loop counter */
	Register	int	pid;	/* process id. */
#endif PICTINT

	/*
	 * Terminate all pending read and write requests with bad status and
	 * send hang up signals to all processes running in the windows.
	 */
#ifdef PICTINT
	pdp = &G_pwstat[0];
#endif PICTINT
	for (lu = 0 ; lu < MAXWINS ; lu++) {
#ifdef PICTINT
		if (G_oid[lu] != 0 || (lu == 0 && G_state == ST_TERM)) {
			if ((tsp = (struct wtermin *)m_find(MR_WTERM, lu)) != NULL) {
				SIGPGRP(tsp->t_pgid, SIGHUP);
				rmwin(tsp, lu);
			}
			else {

				/*
				 * It is a "Picture Window".
				 */
				psp = (struct wpictur *)m_find(MR_WPICT, lu);
				SIGPGRP(psp->p_pgid, SIGHUP);
				if (pdp->ps_pid != 0) {
					if ((pid = pdp->ps_pid) > 0) {
						kill(pid, SIGSTOP);
					}
					else {
						pid = -pid;
					}
					shmctl(pdp->ps_shmid, IPC_RMID, (struct shmid_ds *)NULL);

					/*
					 * Find the remaining Picture Windows
					 * which uses the same P.D.P.
					 */
					pdp2 = pdp;
					for (j = lu + 1 ; j < MAXWINS ; j++) {
						pdp2++;
						if (pdp2->ps_pid == pid) {
							pdp2->ps_pid = 0;
						}
					}
				}

				/*
				 * Remove the "Picture Window".
				 */
				prmwin(psp, lu);

				/*
				 * Free the entries occupied by the graphic
				 * primitives.
				 */
				for (j = 0 ; j < MRP_CNT ; j++) {
					m_free(MR_STAT + j, lu);
					m_free(MR_DYN1 + j, lu);
					m_free(MR_DYN2 + j, lu);
				}
			}
			G_oid[lu] = 0;
		}
		pdp++;
#else  NOT PICTINT
		G_oid[lu] = 0;
		if ((tsp = (struct wtermin *)m_find(MR_WTERM, lu)) != NULL) {
			SIGPGRP(tsp->t_pgid, SIGHUP);
			rmwin(tsp, lu);
		}
#endif PICTINT
	}

	/*
	 * Remove the mouse pointer.
	 */
	v_mpdisble();

	return;
}	/* end of terminate() */



/*
 * Terminate all waiting read and write requests for a window terminal with
 * bad status.
 */

static
termbad(tsp)
struct	wtermin	*tsp;	/* pointer to window terminal status */
{
	/*
	 * Terminate read requests.
	 */
	term1que(&tsp->t_nsrrq);

	/*
	 * Terminate write requests.
	 */
	term1que(&tsp->t_nswrq);

	return;
}	/* end of termbad() */



/*
 * Terminate all requests in one queue.
 */

static
term1que(rqp)
Register struct	rqque	*rqp;	/* pointer to data describing queue */
{
	Register int	s;	/* status                    */
	struct	 hireq	hi;	/* used to read handler info */

	while (--(rqp->q_cnt) >= 0) {
		s = RDHNDINF(rqp->q_next, &hi);
		if (s != sizeof(struct hireq)) {
			panicerr(HE_RHINFO, -s);
		}
		TERMREQ(rqp->q_next, EINVAL, 0);
		rqp->q_next = hi.hir_1;
	}

	return;
}	/* end of term1que() */



/*
 * This function returns an id to be used as own id when terminating a
 * request.
 */

int
newid()
{
	Register int	i;	/* counter */
	Register int	*oidp;	/* pointer to array with used id's */
	static	 int	nxtid;	/* last used id */

restart:
	if (++nxtid <= 0) {
		nxtid = 1;	/* make sure the id is positive */
	}

	/*
	 * Go through the used id list and check if this id is used.
	 */
	i = MAXWINS + MAXLOC + 1;
	oidp = &G_oid[0];
	do {
		if (*oidp++ == nxtid) {
			goto restart;	/* already used */
		}
	} while (--i > 0);

	return(nxtid);
}	/* end of newid() */



/*
 * Convert an own id number to a number used internally in the handler (logical
 * unit number (LU)).
 * If the own id is illegal a negative number is returned.
 */

int
cnvid(oid)
Register int	oid;		/* own id to convert */
{
	Register int	i;	/* loop index */
	Register int	*oidp;	/* pointer to array with used id's */

	if (oid > 0) {
		i = 0;
		if (G_state == ST_SLEEP) {
			i = MAXWINS + 1;
		}

		/*
		 * Scan the id list for a hit.
		 */
		oidp = &G_oid[i];
		for ( ; i < MAXWINS + MAXLOC + 1 ; i++) {
			if (*oidp++ == oid) {

				/*
				 * Found it.
				 */
				if (G_state == ST_TERM) {
					if (i == MAXWINS) {
						return(0);	/* terminal mode */
					}
					else if (i < MAXWINS) {
						break;
					}
				}
				return(i);
			}
		}
	}

	return(-1);		/* id does not exist */
}	/* end of cnvid() */



/*
 * Read data from another process. Returns EFAULT if it failed, otherwise the
 * size of the data.
 * The reason for doing it in this way is as follows: The type 1 request used
 * to read another process's data will lead to wait if the process is swapped.
 * Hence it can be interrupted by a signal (i.e. SIGCHAR). Therefore it is
 * better to use a type 2 request and retry with a type 1 request if we fail.
 * Generally the type 2 requests are 5-6 times faster than type 1.
 */

int
ureadbuf(rqn, bp, bc, offs)
int		rqn;		/* request number */
char		*bp;		/* pointer to area to receive the data */
Register int	bc;		/* size of the data */
int		offs;		/* offset from start of the process buffer */
{
	Register int	r;		/* temporary */

	if (RDUBUF2(rqn, bp, bc, offs) != bc) {

		/*
		 * We failed, probably because the process is swapped. Use
		 * a type 1 request instead.
		 */
		while ((r = RDUBUF1(rqn, bp, bc, offs)) != bc) {
			if (r != EINTR) {
				bc = EFAULT;		/* we failed again */
				break;
			}
		}
	}

	return(bc);
}	/* end of ureadbuf() */



/*
 * Write data to another process. Returns EFAULT if it failed, otherwise the
 * size of the written data. Se also ureadbuf().
 */

int
uwritbuf(rqn, bp, bc, offs)
int		rqn;		/* request number */
char		*bp;		/* pointer to area to copy data from */
Register int	bc;		/* size of the data */
int		offs;		/* offset from start of the process buffer */
{
	Register int	r;		/* temporary */

	if (WRUBUF2(rqn, bp, bc, offs) != bc) {

		/*
		 * We failed, probably because the process is swapped. Use
		 * a type 1 request instead.
		 */
		while ((r = WRUBUF1(rqn, bp, bc, offs)) != bc) {
			if (r != EINTR) {
				bc = EFAULT;		/* we failed again */
				break;
			}
		}
	}

	return(bc);
}	/* end of uwritbuf() */



/*
 * This function is called by the WDI when the close box is used.
 */

static
clossig(wn)
int	wn;	/* window number */
{
	Register struct	wtermin	*tsp;	/* pointer to internal window status */

	tsp = (struct wtermin *)m_find(MR_WTERM, G_wtowt[wn]);
	SIGPGRP(tsp->t_pgid, tsp->t_sigs.s_clsig);

	return;
}	/* end of clossig() */



/*
 * This function is called by the WDI when a window has changed.
 */

static
chngsig(wn)
int	wn;	/* window number */
{
	Register struct	wtermin	*tsp;	/* pointer to internal window status */

	tsp = (struct wtermin *)m_find(MR_WTERM, G_wtowt[wn]);
	SIGPGRP(tsp->t_pgid, tsp->t_sigs.s_chsig);

	return;
}	/* end of chngsig() */



/*
 * This function is called by the WDI when a window has moved to the top.
 */

static
topsig(wn)
int	wn;	/* window number */
{
	Register struct	wtermin	*tsp;	/* pointer to internal window status */

	/*
	 * Fix the palette.
	 */
	setuppal(wn);

	/*
	 * Send a signal if desired.
	 */
	tsp = (struct wtermin *)m_find(MR_WTERM, G_wtowt[wn]);
	if (tsp->t_sigs.s_tsig != 0) {
		SIGPGRP(tsp->t_pgid, tsp->t_sigs.s_tsig);
	}
	kb_cmd(&tsp->t_kbcmd);

	return;
}	/* end of topsig() */



/*
 * This function is called by the WDI when a window has moved from the top.
 */

static
ntopsig(wn)
int	wn;	/* window number */
{
	Register struct	wtermin	*tsp;	/* pointer to internal window status */

	tsp = (struct wtermin *)m_find(MR_WTERM, G_wtowt[wn]);
	SIGPGRP(tsp->t_pgid, tsp->t_sigs.s_ntsig);

	return;
}	/* end of ntopsig() */



/*
 * This function must be called every time when loadfont() has been called in
 * order to remember that the window has used the specified font.
 */

usefont(wn, fn)
int	wn;	/* WDI window number for window using the font */
int	fn;	/* font number */
{
	((struct ichrgen *)m_find(MR_FONT, fn))->ic_use[wn] = 1;

	return;
}	/* end of usefont() */



/*
 * This function should be called each time a window is closed in order to
 * free all fonts which have not been used by any of the remaining windows.
 * Note that this function never releases font 0.
 */

freefont(wn)
int	wn;	/* WDI window number for the window being closed */
{
	Register struct	ichrgen	*cgenp;	/* pointer to font data header */
	Register	char	*p;	/* pointer used for various purposes */
	Register	char	cllct;	/* used to check if any window have used a font */
	Register	int	i;	/* counter */

	cgenp = (struct ichrgen *)m_fall(MR_FONT);
	while (cgenp != NULL) {
		if (cgenp->ic_fno == 0) {
			cllct = 1;	/* do not release font zero */
		}
		else {
			cgenp->ic_use[wn] = 0;
			i = MAXWINS;
			p = &cgenp->ic_use[0];
			cllct = 0;
			do {
				cllct |= *p++;
			} while (--i > 0);
			if (cllct == 0) {

				/*
				 * Tell the WDI to free the font.
				 * This should never fail. However in order
				 * to avoid that the handler grows all the
				 * time, check that we really succeed to free
				 * the font.
				 */
				if (v_freesgen(cgenp->ic_cgn) < 0) {
					cllct = 1;
				}
			}
			p = (char *)cgenp;	/* remember the pointer */
		}
		cgenp = (struct ichrgen *)m_fanext((char *)cgenp);
		if (cllct == 0) {
			m_free1(p);
		}
	}

	return;
}	/* end of freefont() */



/*
 * This function loads the specified font from file (if it has not been loaded
 * yet). OK is returned if the loading was successful, otherwise ERROR.
 */

int
loadfont(fn)
Register int	fn;	/* number of the font to load */
{
	Register struct	ichrgen	*cgenp;	/* pointer to font data save area */
	Register	word	*wp;	/* pointer to font box bitmaps */
	Register	char	*ufp;	/* pointer to used font flags */
	Register	int	tmp;	/* temporary */
	Register	int	fd;	/* file descriptor */
	symbghd			sgh;	/* used to define a symbol generator */

	if (fn < 0 || fn > FMAXNO) {
		return(ERROR);		/* illegal font number */
	}
	if ((cgenp = (struct ichrgen *)m_find(MR_FONT, fn)) != NULL) {
		return(OK);		/* the font is already loaded */
	}

	/*
	 * Allocate memory for the font header.
	 */
	if ((cgenp = (struct ichrgen *)m_alloc((long)sizeof(struct ichrgen), MR_FONT, fn)) == NULL) {
		return(ERROR);
	}

	/*
	 * Now open the file and load the font.
	 */
	if ((fd = fntopen(fn)) < 0) {
		goto error3;
	}
	else if (sigread(fd, (char *)&cgenp->ic_head, sizeof(struct chargen)) != sizeof(struct chargen) ||
		 cgenp->ic_head.cg_magic != CG_MAGIC) {
		goto error2;
	}
	else {

		/*
		 * Set up the structure used to define a new symbol generator.
		 */
		sgh.sh_fbs.s_x = cgenp->ic_head.cg_xfbs;
		sgh.sh_fbs.s_y = cgenp->ic_head.cg_yfbs;
		sgh.sh_min = cgenp->ic_head.cg_min;
		sgh.sh_max = cgenp->ic_head.cg_max;
		if (cgenp->ic_head.cg_bas < 0 || cgenp->ic_head.cg_bas >= cgenp->ic_head.cg_yfbs) {
			goto error2;
		}
		if ((cgenp->ic_cgn = v_defsgen(&sgh)) < 0) {
			goto error2;
		}

		/*
		 * Compute the number of bytes to load from file (character
		 * bitmaps).
		 */
		tmp = (cgenp->ic_head.cg_xfbs + sizeof(word) * 8 - 1) / (sizeof(word) * 8);
		tmp *= sizeof(word) * cgenp->ic_head.cg_yfbs;
		tmp *= cgenp->ic_head.cg_max - cgenp->ic_head.cg_min + 1;

		/*
		 * Now load the bitmaps for the font boxes.
		 */
		if ((wp = (word *)m_alloc((long)(tmp + 2), MR_TEMP, 0)) == NULL) {
			goto error1;
		}
		else if (sigread(fd, (char *)wp, tmp + 2) != tmp) {
			m_free(MR_TEMP, 0);
			goto error1;
		}
		else {

			/*
			 * Define the bitmaps for the characters.
			 */
			v_defsymb(cgenp->ic_cgn, cgenp->ic_head.cg_min, cgenp->ic_head.cg_max, wp);
			m_free(MR_TEMP, 0);

			/*
			 * Initialize some things in the font data header.
			 */
			cgenp->ic_fno = fn;
			ufp = &cgenp->ic_use[0];
			tmp = MAXWINS;
			do {
				*ufp++ = 0;
			} while (--tmp > 0);
		}
	}

	/*
	 * Close the file and return.
	 */
	close(fd);
	return(OK);

error1:
	v_freesgen(cgenp->ic_cgn);
	cgenp->ic_cgn = -1;
error2:
	close(fd);
error3:
	m_free(MR_FONT, fn);

	return(ERROR);
}	/* end of loadfont() */



/*
 * This function opens the font file corresponding to the given font number.
 */

static int
fntopen(fn)
int	fn;		/* font number */
{
	Register char	*cp1;	/* pointer to start of file name */
	Register char	*cp2;	/* used to construct filename */

	/*
	 * Construct the font file name.
	 */
	cp1 = CGENAME;
	cp2 = cp1 + CGENLEN;
	*(cp2 - 2) = '0';
	*(cp2 - 3) = '0';
	*(cp2 - 4) = '0';
	do {
		*--cp2 = fn % 10 + '0';
	} while ((fn /= 10) > 0);

	return(open(cp1, 0));
}	/* end of fntopen() */



/*
 * This function converts a positive integer to an ASCII string.
 * A pointer beyond the ASCII string is returned.
 * For sequrity reasons it is checked if the integer is positive, and if not
 * it is converted to a '0'.
 */

char *
itoa(val, cp)
Register int	val;		/* integer to convert */
Register char	*cp;		/* where to put the string */
{
	Register char	*tmpcp;			/* temporary pointer */
	char		tmpbuf[3*sizeof(int)];	/* temporary conversion buffer */

	tmpcp = &tmpbuf[3*sizeof(int)];
	if (val <= 0) {
		*--tmpcp = '0';
	}
	else {
		do {
			*--tmpcp = val % 10 + '0';
		} while ((val /= 10) > 0);
	}

	/*
	 * Copy the result to the desired destination.
	 */
	do {
		*cp++ = *tmpcp++;
	} while (tmpcp < &tmpbuf[3*sizeof(int)]);

	return(cp);
}	/* end of itoa() */
