/* tek4105.c */

/*
 * This file contains routines to process character strings written to a
 * window in a way that emulates a Tektronix 4105 terminal.
 */

/* 1986-06-03, Peter Andersson, Dataindustrier DIAB AB */

/*
 * Functions in this file:
 *	tek_out()
 *	vectmod()
 *	fixalpha()
 *	tekcreat()
 *	tekcrfail()
 *	tekitrm()
 *	tekkbrd()
 *	putkeys()
 *	tekmrep()
 *	tekclose()
 */

#include	"../h/terminal.h"
#include	<mmr.h>
#include	<wdi.h>
#include	<wdidraw.h>
#include	<grphcard.h>
#include	<sys/types.h>
#ifdef PICTINT
#include	<sys/dir.h>
#endif PICTINT
#include	<sys/termio.h>
#include	<sys/stat.h>
#include	<dnix/ireq.h>
#include	"../h/tektronix.h"
#include	"../h/keyboard.h"
#include	"../h/defs.h"
#include	"../h/termtypes.h"
#include	"../h/structs.h"
#include	"../h/globals.h"

#ifdef NOREGS
#define Register /* */
#else
#define Register register
#endif NOREGS



/*
 * Output characters, process escape sequences, etc.
 */

#define		TK	tsp->t_t.t_tk		/* Tektronix 4105 terminal status structure */

tek_out(tsp, cp, len)
Register struct	wtermin	*tsp;	/* pointer to window terminal status */
Register unsigned char	*cp;	/* pointer to string to output */
Register	  int	len;	/* length of string */
{
	Register	  int	c;		/* character */
	Register	  int	chrem;		/* remaining characters */
	int			x;		/* x coordinate */
	int			y;		/* y coordinate */
	long			cnv;		/* used to convert coordinates */
	unsigned	  short	oflag;		/* tty driver output flags */
	Register unsigned char	*cp2;
	Register unsigned char	*repp;		/* pointer into report buffer */
	byte			*tp;		/* pointer into tab stops array */
	byte			tmask;		/* used to found next tab stop */
	unsigned	  char	repbuf[8];	/* report buffer */
	unsigned	  char	*vectmod();
	unsigned	  char	*tekansi();
	extern		  int	tp_xi();
	extern		  int	tp_iii();
	extern		  int	tp_ccc();
	extern		  int	tp_i();
	extern		  int	tp_ia();
	extern		  int	tp_x();
	extern		  int	tp_c();
	extern		  int	tp_ixxx();
	extern		  int	tp_ic();
	extern		  int	tp_xxi();
	extern		  int	tp_chch();
	extern		  int	tp_a();
	extern		  int	tp_ii();
	extern		  int	tp_xx();
	extern		  int	tp_ix();
	extern		  int	tp_iixx();
	extern		  int	tp_cc();
	extern		  int	tp_cii();
	extern		  int	tp_ca();
	extern		  int	tp_ciii();
	extern		  int	tp_ci();
	extern		  int	tp_iaa();
	extern		  int	tp_irrrx();
	extern		  int	tp_aa();
	extern			ta_nimp();	/* not implemented */
	extern			ta_rsm();
	extern			ta_scod();
	extern			ta_iq();
	extern			ta_iu();
	extern			ta_jc();
	extern			ta_ka();
	extern			ta_kb();
	extern			ta_kc();
	extern			ta_kd();
	extern			ta_ke();
	extern			ta_kf();
	extern			ta_kg();
	extern			ta_ki();
	extern			ta_kl();
	extern			ta_ko();
	extern			ta_kq();
	extern			ta_kr();
	extern			ta_ks();
	extern			ta_kt();
	extern			ta_kv();
	extern			ta_kw();
	extern			ta_kx();
	extern			ta_ky();
	extern			ta_kz();
	extern			ta_lb();
	extern			ta_le();
	extern			ta_lf();
	extern			ta_lg();
	extern			ta_lh();
	extern			ta_li();
	extern			ta_ll();
	extern			ta_lm();
	extern			ta_lp();
	extern			ta_lt();
	extern			ta_lv();
	extern			ta_lz();
	extern			ta_mb();
	extern			ta_mc();
	extern			ta_mg();
	extern			ta_ml();
	extern			ta_mm();
	extern			ta_mn();
	extern			ta_mp();
	extern			ta_mr();
	extern			ta_mt();
	extern			ta_mv();
	extern			ta_nb();
	extern			ta_nc();
	extern			ta_nd();
	extern			ta_ne();
	extern			ta_nf();
	extern			ta_nk();
	extern			ta_nl();
	extern			ta_nm();
	extern			ta_np();
	extern			ta_nq();
	extern			ta_nr();
	extern			ta_ns();
	extern			ta_nt();
	extern			ta_nu();
	extern			ta_qa();
	extern			ta_qd();
	extern			ta_ql();
	extern			ta_ra();
	extern			ta_rh();
	extern			ta_rl();
	extern			ta_rp();
	extern			ta_rr();
	extern			ta_rs();
	extern			ta_ru();
	extern			ta_rw();
	extern			ta_rx();
	extern			ta_tb();
	extern			ta_tc();
	extern			ta_td();
	extern			ta_tf();
	extern			ta_tg();
	extern			ta_tm();

	while (len > 0) {

		if (TK.tk_tmod != TKM_TEK) {
			cp2 = tekansi(tsp, cp, len);
			len -= cp2 - cp;
			cp = cp2;
		}
		else if (TK.tk_stat & TS_BYPM) {

			/*
			 * Bypass mode.
			 */
			if ((*cp++ & CMASK) == TK.tk_bypass) {
				TK.tk_stat &= ~TS_BYPM;
			}
			len--;
		}
		else {

			/*
			 * Not bypass mode.
			 */
			if (TK.tk_stat & TS_CRNXT) {
				c = CC_CR;
				TK.tk_stat &= ~TS_CRNXT;
				len--;
			}
			else if (TK.tk_stat & TS_LFNXT) {
				c = CC_LF;
				TK.tk_stat &= ~TS_LFNXT;
				len--;
			}
			else {
				c = *cp++ & CMASK;
				if (TK.tk_stat & TS_LOCAL) {
					oflag = 0;
				}
				else {
					oflag = tsp->t_ttyd.t_oflag;
					if ((oflag & OPOST) == 0) {
						oflag = 0;
					}
					else if (c == '\r' && (oflag & OCRNL)) {
						c = '\n';
						oflag = 0;
					}
				}
				if (c == CC_CR && (TK.tk_flgs & TK_CRLF)) {
					TK.tk_stat |= TS_LFNXT;
				}
				else if (c == CC_LF && (TK.tk_flgs & TK_LFCR)) {
					TK.tk_stat |= TS_CRNXT;
				}
				else {
					len--;
				}
			}

			if (c == CC_RUB && (TK.tk_flgs & TK_DELIGN)) {
				continue;	/* ignore deletes */
			}

			else if (TK.tk_parf != NULL) {

				/*
				 * We are decoding parameters.
				 */
				if (TK.tk_stat & TS_ESCM) {

					/*
					 * We have received an ESCape while we
					 * were decoding parameters.
					 */
					if (c == '?') {
						c = CC_RUB;
						TK.tk_stat &= ~TS_ESCM;
					}
					else {

						/*
						 * A new escape sequence has
						 * been encountered while we
						 * were decoding parameters
						 * for another escape sequence.
						 * The manual says that all the
						 * parameters must be supplied,
						 * so through away the old
						 * escape sequence.
						 * However if one looks at what
						 * people writes to Tektronix
						 * terminals this may be wrong!
						 */
						TK.tk_parf = NULL;
						m_free(MR_ARRAY, tsp->t_wn);
						goto escstart;	/* it's difficult in an other way */
					}
				}

				if (c == CC_ESC) {
					TK.tk_stat |= TS_ESCM;
				}
				else if ((*TK.tk_parf)(tsp, c) != NO) {
					TK.tk_parf = NULL;

					/*
					 * Take appropriate action.
					 */
					if (TK.tk_actf != NULL) {
						(*TK.tk_actf)(tsp);
					}
				}
			}

			else if (TK.tk_stat & TS_2ESCM) {

				/*
				 * We have received the beginning of a
				 * sequence which starts with ESC followed
				 * by two capital letters.
				 */
				TK.tk_ech[1] = c;
				TK.tk_stat &= ~TS_2ESCM;
				TK.tk_actf = NULL;
				TK.tk_pno = 0;

				switch (TK.tk_ech[0]) {

				case '#':

					switch (c) {

					case '!':	/* report syntax mode */
						TK.tk_parf = tp_i;
						TK.tk_actf = ta_rsm;
						break;
					}
					break;

				case '%':

					switch (c) {

					case '!':	/* select code */
						TK.tk_parf = tp_i;
						TK.tk_actf = ta_scod;
						break;
					}
					break;

				case 'I':

					switch (c) {

					case 'A':	/* set pick aperture */
						TK.tk_parf = tp_ia;
						TK.tk_actf = ta_nimp;
						break;

					case 'C':	/* set GIN cursor */
						TK.tk_parf = tp_ii;
						TK.tk_actf = ta_nimp;
						break;

					case 'D':
						TK.tk_parf = tp_i;
						TK.tk_actf = ta_nimp;
						break;

					case 'E':	/* enable GIN */
						TK.tk_parf = tp_ii;
						TK.tk_actf = ta_nimp;
						break;

					case 'F':	/* set GIN stroke filtering */
						TK.tk_parf = tp_iii;
						TK.tk_actf = ta_nimp;
						break;

					case 'G':	/* set GIN gridding */
						TK.tk_parf = tp_iii;
						TK.tk_actf = ta_nimp;
						break;

					case 'H':	/* set tablet header characters */
						TK.tk_parf = tp_i;
						TK.tk_actf = ta_nimp;
						break;

					case 'I':	/* set GIN inking */
						TK.tk_parf = tp_ii;
						TK.tk_actf = ta_nimp;
						break;

					case 'L':	/* set report max line length */
						TK.tk_parf = tp_i;
						TK.tk_actf = ta_nimp;
						break;

					case 'M':	/* set report EOM frequency */
						TK.tk_parf = tp_i;
						TK.tk_actf = ta_nimp;
						break;

					case 'P':	/* report GIN point */
						TK.tk_parf = tp_i;
						TK.tk_actf = ta_nimp;
						break;

					case 'Q':	/* report terminal settings */
						TK.tk_parf = tp_chch;
						TK.tk_actf = ta_iq;
						break;

					case 'R':	/* set GIN rubberbanding */
						TK.tk_parf = tp_ii;
						TK.tk_actf = ta_nimp;
						break;

					case 'S':	/* set report sig characters */
						TK.tk_parf = tp_iii;
						TK.tk_actf = ta_nimp;
						break;

					case 'U':	/* set GIN cursor speed */
						TK.tk_parf = tp_ii;
						TK.tk_actf = ta_iu;
						break;

					case 'V':	/* set GIN area */
						TK.tk_parf = tp_iixx;
						TK.tk_actf = ta_nimp;
						break;

					case 'W':	/* set GIN window */
						TK.tk_parf = tp_xx;
						TK.tk_actf = ta_nimp;
						break;

					case 'X':	/* set GIN display start point */
						TK.tk_parf = tp_ix;
						TK.tk_actf = ta_nimp;
						break;
					}
					break;

				case 'J':

					switch (c) {

					case 'C':	/* copy */
						TK.tk_parf = tp_ccc;
						TK.tk_actf = ta_jc;
						break;

					case 'Q':	/* report device status */
						TK.tk_parf = tp_c;
						TK.tk_actf = ta_nimp;
						break;
					}
					break;

				case 'K':

					switch (c) {

					case 'A':	/* enable dialog area */
						TK.tk_parf = tp_i;
						TK.tk_actf = ta_ka;
						break;

					case 'B':	/* set tab stops */
						TK.tk_parf = tp_a;
						TK.tk_actf = ta_kb;
						break;

					case 'C':	/* cancel */
						ta_kc(tsp);
						break;

					case 'D':	/* define macro */
						TK.tk_parf = tp_ia;
						TK.tk_actf = ta_kd;
						break;

					case 'E':	/* set echo */
						TK.tk_parf = tp_i;
						TK.tk_actf = ta_ke;
						break;

					case 'F':	/* LFCR */
						TK.tk_parf = tp_i;
						TK.tk_actf = ta_kf;
						break;

					case 'G':	/* dim enable */
						TK.tk_parf = tp_i;
						TK.tk_actf = ta_kg;
						break;

					case 'H':	/* hardcopy */
						TK.tk_parf = tp_i;
						break;

					case 'I':	/* ignore deletes */
						TK.tk_parf = tp_i;
						TK.tk_actf = ta_ki;
						break;

					case 'L':	/* lock keyboard */
						TK.tk_parf = tp_i;
						TK.tk_actf = ta_kl;
						break;

					case 'N':	/* renew view */
						TK.tk_parf = tp_i;
						TK.tk_actf = ta_nimp;
						break;

					case 'O':	/* define nonvolatile macro */
						TK.tk_parf = tp_ia;
						TK.tk_actf = ta_ko;
						break;

					case 'Q':	/* report errors */
						ta_kq(tsp);
						break;

					case 'R':	/* CRLF */
						TK.tk_parf = tp_i;
						TK.tk_actf = ta_kr;
						break;

					case 'S':	/* set snoopy mode */
						TK.tk_parf = tp_i;
						TK.tk_actf = ta_ks;
						break;

					case 'T':	/* set error threshold */
						TK.tk_parf = tp_i;
						TK.tk_actf = ta_kt;
						break;

					case 'U':	/* save nonvolatile parameters */
						break;

					case 'V':	/* reset */
						ta_kv(tsp);
						break;

					case 'W':	/* enable key expansion */
						TK.tk_parf = tp_i;
						TK.tk_actf = ta_kw;
						break;

					case 'X':	/* expand macro */
						TK.tk_parf = tp_i;
						TK.tk_actf = ta_kx;
						break;

					case 'Y':	/* set key execute character */
						TK.tk_parf = tp_i;
						TK.tk_actf = ta_ky;
						break;

					case 'Z':	/* set edit chars */
						TK.tk_parf = tp_iii;
						TK.tk_actf = ta_kz;
						break;
					}
					break;

				case 'L':

					switch (c) {

					case 'B':	/* set dialog area buffer size */
						TK.tk_parf = tp_i;
						TK.tk_actf = ta_lb;
						break;

					case 'E':	/* end panel */
						ta_le(tsp);
						break;

					case 'F':	/* move */
						TK.tk_parf = tp_x;
						TK.tk_actf = ta_lf;
						break;

					case 'G':	/* draw */
						TK.tk_parf = tp_x;
						TK.tk_actf = ta_lg;
						break;

					case 'H':	/* draw marker */
						TK.tk_parf = tp_x;
						TK.tk_actf = ta_lh;
						break;

					case 'I':	/* set dialog area index */
						TK.tk_parf = tp_iii;
						TK.tk_actf = ta_li;
						break;

					case 'K':	/* include copy of segment */
						TK.tk_parf = tp_i;
						TK.tk_actf = ta_nimp;
						break;

					case 'L':	/* set dialog area lines */
						TK.tk_parf = tp_i;
						TK.tk_actf = ta_ll;
						break;

					case 'M':	/* set dialog area writing mode */
						TK.tk_parf = tp_i;
						TK.tk_actf = ta_lm;
						break;

					case 'P':	/* begin panel boundary */
						TK.tk_parf = tp_xi;
						TK.tk_actf = ta_lp;
						break;

					case 'T':	/* graphic text */
						TK.tk_parf = tp_c;
						TK.tk_actf = ta_lt;
						break;

					case 'V':	/* set dialog area visibility */
						TK.tk_parf = tp_i;
						TK.tk_actf = ta_lv;
						break;

					case 'Z':	/* clear dialog scroll */
						ta_lz(tsp);
						break;
					}
					break;

				case 'M':

					switch (c) {

					case 'A':	/* set graphtext slant */
						TK.tk_parf = tp_ii;
						TK.tk_actf = ta_nimp;
						break;

					case 'B':	/* set background indices */
						TK.tk_parf = tp_ii;
						TK.tk_actf = ta_mb;
						break;

					case 'C':	/* set graphtext size */
						TK.tk_parf = tp_iii;
						TK.tk_actf = ta_mc;
						break;

					case 'F':	/* set graphtext font */
						TK.tk_parf = tp_i;
						TK.tk_actf = ta_nimp;
						break;

					case 'G':	/* set graphics area writing mode */
						TK.tk_parf = tp_i;
						TK.tk_actf = ta_mg;
						break;

					case 'I':	/* set pick id */
						TK.tk_parf = tp_i;
						TK.tk_actf = ta_nimp;
						break;

					case 'L':	/* set line index */
						TK.tk_parf = tp_i;
						TK.tk_actf = ta_ml;
						break;

					case 'M':	/* set marker type */
						TK.tk_parf = tp_i;
						TK.tk_actf = ta_mm;
						break;

					case 'N':	/* set character path */
						TK.tk_parf = tp_i;
						TK.tk_actf = ta_mn;
						break;

					case 'P':	/* select fill pattern */
						TK.tk_parf = tp_i;
						TK.tk_actf = ta_mp;
						break;

					case 'Q':	/* set graphtext precision */
						TK.tk_parf = tp_i;
						TK.tk_actf = ta_nimp;
						break;

					case 'R':	/* set graphtext rotation */
						TK.tk_parf = tp_ii;
						TK.tk_actf = ta_mr;
						break;

					case 'T':	/* set text index */
						TK.tk_parf = tp_i;
						TK.tk_actf = ta_mt;
						break;

					case 'V':	/* set line style */
						TK.tk_parf = tp_i;
						TK.tk_actf = ta_mv;
						break;
					}
					break;

				case 'N':

					switch (c) {

					case 'B':	/* set stop bits */
						TK.tk_parf = tp_i;
						TK.tk_actf = ta_nb;
						break;

					case 'C':	/* set EOM characters */
						TK.tk_parf = tp_ii;
						TK.tk_actf = ta_nc;
						break;

					case 'D':	/* set transmit delay */
						TK.tk_parf = tp_i;
						TK.tk_actf = ta_nd;
						break;

					case 'E':	/* set EOF string */
						TK.tk_parf = tp_a;
						TK.tk_actf = ta_ne;
						break;

					case 'F':	/* set flagging mode */
						TK.tk_parf = tp_i;
						TK.tk_actf = ta_nf;
						break;

					case 'K':	/* set break time */
						TK.tk_parf = tp_i;
						TK.tk_actf = ta_nk;
						break;

					case 'L':	/* set transmit rate limit */
						TK.tk_parf = tp_i;
						TK.tk_actf = ta_nl;
						break;

					case 'M':	/* prompt mode */
						TK.tk_parf = tp_i;
						TK.tk_actf = ta_nm;
						break;

					case 'P':	/* set parity */
						TK.tk_parf = tp_i;
						TK.tk_actf = ta_np;
						break;

					case 'Q':	/* set queue size */
						TK.tk_parf = tp_i;
						TK.tk_actf = ta_nq;
						break;

					case 'R':	/* set baud rates */
						TK.tk_parf = tp_ii;
						TK.tk_actf = ta_nr;
						break;

					case 'S':	/* set prompt string */
						TK.tk_parf = tp_a;
						TK.tk_actf = ta_ns;
						break;

					case 'T':	/* set EOL string */
						TK.tk_parf = tp_a;
						TK.tk_actf = ta_nt;
						break;

					case 'U':	/* set bypass cancel character */
						TK.tk_parf = tp_i;
						TK.tk_actf = ta_nu;
						break;
					}
					break;

				case 'P':

					switch (c) {

					case 'A':	/* port assign */
						TK.tk_parf = tp_cc;
						TK.tk_actf = ta_nimp;
						break;

					case 'B':	/* set port stop bits */
						TK.tk_parf = tp_cii;
						TK.tk_actf = ta_nimp;
						break;

					case 'E':	/* set port EOF string */
						TK.tk_parf = tp_ca;
						TK.tk_actf = ta_nimp;
						break;

					case 'F':	/* set port flagging mode */
						TK.tk_parf = tp_ciii;
						TK.tk_actf = ta_nimp;
						break;

					case 'I':	/* map index to pen */
						TK.tk_parf = tp_cii;
						TK.tk_actf = ta_nimp;
						break;

					case 'L':	/* plot */
						TK.tk_parf = tp_cc;
						TK.tk_actf = ta_nimp;
						break;

					case 'P':	/* set port parity */
						TK.tk_parf = tp_ci;
						TK.tk_actf = ta_nimp;
						break;

					case 'Q':	/* report port status */
						TK.tk_parf = tp_c;
						TK.tk_actf = ta_nimp;
						break;

					case 'R':	/* set port baudrate */
						TK.tk_parf = tp_ci;
						TK.tk_actf = ta_nimp;
						break;
					}
					break;

				case 'Q':

					switch (c) {

					case 'A':	/* set copy size */
						TK.tk_parf = tp_i;
						TK.tk_actf = ta_qa;
						break;

					case 'D':	/* select hardcopy interface */
						TK.tk_parf = tp_i;
						TK.tk_actf = ta_qd;
						break;

					case 'L':	/* set dialog hardcopy attributes */
						TK.tk_parf = tp_iii;
						TK.tk_actf = ta_ql;
						break;
					}
					break;

				case 'R':

					switch (c) {

					case 'A':	/* set view attributes */
						TK.tk_parf = tp_iii;
						TK.tk_actf = ta_ra;
						break;

					case 'C':	/* select view */
						TK.tk_parf = tp_i;
						TK.tk_actf = ta_nimp;
						break;

					case 'D':	/* set surface definitions */
						TK.tk_parf = tp_a;
						TK.tk_actf = ta_nimp;
						break;

					case 'E':	/* set border visibility */
						TK.tk_parf = tp_i;
						TK.tk_actf = ta_nimp;
						break;

					case 'F':	/* set fixup level */
						TK.tk_parf = tp_i;
						TK.tk_actf = ta_nimp;
						break;

					case 'H':	/* set pixel beam position */
						TK.tk_parf = tp_x;
						TK.tk_actf = ta_rh;
						break;

					case 'I':	/* set surface visibility */
						TK.tk_parf = tp_a;
						TK.tk_actf = ta_nimp;
						break;

					case 'J':	/* lock viewing keys */
						TK.tk_parf = tp_i;
						TK.tk_actf = ta_nimp;
						break;

					case 'K':	/* delete view */
						TK.tk_parf = tp_i;
						TK.tk_actf = ta_nimp;
						break;

					case 'L':	/* runlength write */
						TK.tk_parf = tp_a;
						TK.tk_actf = ta_rl;
						break;

					case 'N':	/* set surface priorities */
						TK.tk_parf = tp_a;
						TK.tk_actf = ta_nimp;
						break;

					case 'P':	/* raster write */
						TK.tk_parf = tp_ic;
						TK.tk_actf = ta_rp;
						break;

					case 'Q':	/* set view display priorities */
						TK.tk_parf = tp_a;
						TK.tk_actf = ta_nimp;
						break;

					case 'R':	/* rectangle fill */
						TK.tk_parf = tp_xxi;
						TK.tk_actf = ta_rr;
						break;

					case 'S':	/* set pixel viewport */
						TK.tk_parf = tp_xx;
						TK.tk_actf = ta_rs;
						break;

					case 'U':	/* begin pixel operations */
						TK.tk_parf = tp_iii;
						TK.tk_actf = ta_ru;
						break;

					case 'V':	/* set viewport */
						TK.tk_parf = tp_xx;
						TK.tk_actf = ta_nimp;
						break;

					case 'W':	/* set window */
						TK.tk_parf = tp_xx;
						TK.tk_actf = ta_rw;
						break;

					case 'X':	/* pixel copy */
						TK.tk_parf = tp_ixxx;
						TK.tk_actf = ta_rx;
						break;
					}
					break;

				case 'S':

					switch (c) {

					case 'A':	/* set segment class */
						TK.tk_parf = tp_iaa;
						TK.tk_actf = ta_nimp;
						break;

					case 'B':	/* begin lower segment */
						ta_nimp(tsp);
						break;

					case 'C':	/* end segment */
						ta_nimp(tsp);
						break;

					case 'D':	/* set segment detectability */
						TK.tk_parf = tp_ii;
						TK.tk_actf = ta_nimp;
						break;

					case 'E':	/* begin new segment */
						TK.tk_parf = tp_i;
						TK.tk_actf = ta_nimp;
						break;

					case 'G':	/* set graphtext font grid */
						TK.tk_parf = tp_iii;
						TK.tk_actf = ta_nimp;
						break;

					case 'H':	/* set segment highlighting */
						TK.tk_parf = tp_ii;
						TK.tk_actf = ta_nimp;
						break;

					case 'I':	/* set segment image transform */
						TK.tk_parf = tp_irrrx;
						TK.tk_actf = ta_nimp;
						break;

					case 'K':	/* delete segment */
						TK.tk_parf = tp_i;
						TK.tk_actf = ta_nimp;
						break;

					case 'L':	/* set current matching class */
						TK.tk_parf = tp_aa;
						TK.tk_actf = ta_nimp;
						break;

					case 'M':	/* set segment writing mode */
						TK.tk_parf = tp_ii;
						TK.tk_actf = ta_nimp;
						break;

					case 'N':	/* begin higher segment */
						ta_nimp(tsp);
						break;

					case 'O':	/* begin segment */
						TK.tk_parf = tp_i;
						TK.tk_actf = ta_nimp;
						break;

					case 'P':	/* set pivot point */
						TK.tk_parf = tp_x;
						TK.tk_actf = ta_nimp;
						break;

					case 'Q':	/* report segment status */
						TK.tk_parf = tp_ic;
						TK.tk_actf = ta_nimp;
						break;

					case 'R':	/* rename segment */
						TK.tk_parf = tp_ii;
						TK.tk_actf = ta_nimp;
						break;

					case 'S':	/* set segment display priority */
						TK.tk_parf = tp_ii;
						TK.tk_actf = ta_nimp;
						break;

					case 'T':	/* begin graphtext character */
						TK.tk_parf = tp_ii;
						TK.tk_actf = ta_nimp;
						break;

					case 'U':	/* end graphtext character */
						ta_nimp(tsp);
						break;

					case 'V':	/* set segment visibility */
						TK.tk_parf = tp_ii;
						TK.tk_actf = ta_nimp;
						break;

					case 'X':	/* set segment position */
						TK.tk_parf = tp_ix;
						break;

					case 'Z':	/* delete graphtext character */
						TK.tk_parf = tp_ii;
						TK.tk_actf = ta_nimp;
						break;
					}
					break;

				case 'T':

					switch (c) {

					case 'B':	/* set background color */
						TK.tk_parf = tp_iii;
						TK.tk_actf = ta_tb;
						break;

					case 'C':	/* set GIN cursor color */
						TK.tk_parf = tp_iii;
						TK.tk_actf = ta_tc;
						break;

					case 'D':	/* set alpha cursor index */
						TK.tk_parf = tp_ii;
						TK.tk_actf = ta_td;
						break;

					case 'F':	/* set dialog area color map */
						TK.tk_parf = tp_a;
						TK.tk_actf = ta_tf;
						break;

					case 'G':	/* set surface color map */
						TK.tk_parf = tp_ia;
						TK.tk_actf = ta_tg;
						break;

					case 'M':	/* Set Color Mode */
						TK.tk_parf = tp_iii;
						TK.tk_actf = ta_tm;
						break;
					}
					break;
				}
			}

			else if (TK.tk_stat & TS_ESCM) {

				/*
				 * The previous character was ESCape.
				 */
escstart:
				switch (c) {

				case CC_ENQ:	/* report 4010 status */

					repp = &repbuf[0];
					if (TK.tk_stat & TS_GINM) {

						/*
						 * GIN mode.
						 */
						pc_to_lc(tsp, &x, &y);
						tekofhc(tsp);	/* remove hair cross */
					}
					else if (TK.tk_stat & TS_VECTM) {

						/*
						 * Vector mode.
						 */
						*repp++ = TR_TSTAT | TR_VECT;	/* terminal status */
						x = TK.tk_cur.p_x;
						y = TK.tk_cur.p_y;
					}
					else if (TK.tk_stat & TS_MARKM) {

						/*
						 * Marker mode.
						 */
						*repp++ = TR_TSTAT | TR_MARK;	/* terminal status */
						x = TK.tk_cur.p_x;
						y = TK.tk_cur.p_y;
					}
					else {

						/*
						 * Alpha mode.
						 */
						*repp++ = TR_TSTAT | TR_ALPHA;
						x = TK.tk_cur.p_x;
						y = TK.tk_cur.p_y;
					}
					TK.tk_stat &= ~(TS_GINM | TS_VECTM | TS_MARKM);
					v_scon();	/* make sure cursor on */

					/*
					 * Construct the report sequence.
					 */
					x /= 4;
					y /= 4;
					*repp++ = ((x >> 5) & FIVEBITS) + ' ';
					*repp++ = (x & FIVEBITS) + ' ';
					*repp++ = ((y >> 5) & FIVEBITS) + ' ';
					*repp++ = (y & FIVEBITS) + ' ';
					if (TK.tk_leol > 0) {
						*repp++ = TK.tk_eol[0];
						if (TK.tk_leol > 1) {
							*repp++ = TK.tk_eol[1];
						}
					}

					/*
					 * Put the report sequence on the raw
					 * input buffer.
					 */
					tekreport(tsp, &repbuf[0], repp - &repbuf[0]);
					break;

				case CC_FF:	/* page */

					/*
					 * Clear the whole screen and home
					 * the cursor.
					 */
					if ((TK.tk_flgs & TK_DIALG) == 0) {
						if (TK.tk_stat & TS_PANEL) {
							tekpnlpnt(tsp, 0, TK.tk_yhome);
						}
						else {
							lc_to_pc(tsp, 0, TK.tk_yhome);
						}
						v_scon();	/* enable text cursor */
						if (TK.tk_stat & TS_GINM) {

							/*
							 * Remove the
							 * haircross.
							 */
							tekofhc(tsp);
						}
						TK.tk_stat &= ~(TS_CRNXT | TS_LFNXT | TS_GINM |
								TS_VECTM | TS_MARKM);
						TK.tk_lstyle = 0;
						TK.tk_gstat = TG_NOTSU;
					}
					tekgrclr(tsp);
					break;

				case CC_ETB:	/* 4010 hardcopy */

					break;

				case CC_CAN:	/* enter bypass mode */

					if (TK.tk_bypass != CC_NUL) {
						TK.tk_stat |= TS_BYPM;
					}
					break;

				case CC_SUB:	/* enable 4010 GIN */

					if ((TK.tk_stat & TS_GINM) == 0) {

						/*
						 * Remove alpha cursor.
						 */
						v_scoff();

						/*
						 * Enable hair cross.
						 */
						tekonhc(tsp);

						/*
						 * Set GIN mode flag.
						 */
						TK.tk_stat |= TS_GINM;
					}
					break;

				case '?':	/* replacement for Lo-Y code RUBOUT or Extra byte */

					if (TK.tk_stat & (TS_VECTM | TS_MARKM)) {
						if ((TK.tk_stat & TS_LOYR) == 0) {

							/*
							 * Low y byte has not
							 * been received
							 * before.
							 */
							TK.tk_wcur.tk_loy = CC_RUB;
							TK.tk_stat |= TS_LOYR;
						}
						else {

							/*
							 * We have already
							 * received a Low y
							 * byte. That byte
							 * must have been the
							 * Extra byte.
							 */
							TK.tk_wcur.tk_xtra = TK.tk_wcur.tk_loy;
							TK.tk_wcur.tk_loy = CC_RUB;
						}
					}
					break;

				case '`':	/* set 4014 line style */
				case 'h':

					TK.tk_lstyle = 0;
					TK.tk_gstat = TG_NOTSU;
					break;

				case 'a':	/* set 4014 line style */
				case 'i':

					TK.tk_lstyle = 1;
					TK.tk_gstat = TG_NOTSU;
					break;

				case 'b':	/* set 4014 line style */
				case 'j':

					TK.tk_lstyle = 2;
					TK.tk_gstat = TG_NOTSU;
					break;

				case 'c':	/* set 4014 line style */
				case 'k':

					TK.tk_lstyle = 3;
					TK.tk_gstat = TG_NOTSU;
					break;

				case 'd':	/* set 4014 line style */
				case 'l':

					TK.tk_lstyle = 4;
					TK.tk_gstat = TG_NOTSU;
					break;

				case 'e':	/* set 4014 line style */
				case 'm':

					TK.tk_lstyle = 5;
					TK.tk_gstat = TG_NOTSU;
					break;

				case 'f':	/* set 4014 line style */
				case 'n':

					TK.tk_lstyle = 6;
					TK.tk_gstat = TG_NOTSU;
					break;

				case 'g':	/* set 4014 line style */
				case 'o':

					TK.tk_lstyle = 7;
					TK.tk_gstat = TG_NOTSU;
					break;

				case '#':
				case '%':
				case 'I':
				case 'J':
				case 'K':
				case 'L':
				case 'M':
				case 'N':
				case 'P':
				case 'Q':
				case 'R':
				case 'S':
				case 'T':

					/*
					 * It may be an escape sequence
					 * starting with ESC and 2 capital
					 * letters.
					 */
					TK.tk_stat |= TS_2ESCM;
					TK.tk_ech[0] = c;
					break;
				}

				/*
				 * Clear the ESCape flag.
				 */
				if (c != CC_ESC) {
					TK.tk_stat &= ~TS_ESCM;
				}
			}

			else if (TK.tk_stat & TS_GINM) {

				/*
				 * 4010 GIN mode.
				 */
				if (c == CC_ESC) {
					TK.tk_stat |= TS_ESCM;
				}
				else if (c == CC_CR) {
					if ((TK.tk_flgs & TK_DIALG) == 0) {
						tekofhc(tsp);	/* remove haircross */
						TK.tk_lstyle = 0;
						TK.tk_gstat = TG_NOTSU;
						TK.tk_stat &= ~(TS_GINM | TS_VECTM | TS_MARKM);
						v_scon();	/* enable text cursor again */
					}
				}
			}

			else if (TK.tk_stat & (TS_VECTM | TS_MARKM)) {

				/*
				 * We are in VECTOR or MARKER mode.
				 */
				if (c >= GSLIM) {

					/*
					 * Decode XY-coordinates.
					 */
					cp2 = vectmod(tsp, cp - 1, len + 1);
					len -= cp2 - cp;
					cp = cp2;
				}
				else {

					/*
					 * Control character.
					 */
					switch (c) {

					case CC_BEL:	/* do not skip first line */

						TK.tk_stat &= ~TS_LSKIP;
						break;

					case CC_CR:	/* exit VECTOR and MARKER mode */

						if ((TK.tk_flgs & TK_DIALG) == 0) {
							if (TK.tk_stat & TS_PANEL) {
								tekendpnl(tsp);
							}
							TK.tk_lstyle = 0;
							TK.tk_gstat = TG_NOTSU;
							lc_to_pc(tsp, 0, TK.tk_cur.p_y);
							TK.tk_stat &= ~(TS_VECTM | TS_MARKM);
							v_scon();
						}
						break;

					case CC_ESC:

						TK.tk_stat |= TS_ESCM;
						break;

					case CC_GS:	/* do a dark vector */

						TK.tk_stat |= TS_LSKIP;
						break;

					case CC_FS:	/* enter MARKER mode */

						TK.tk_stat |= TS_MARKM;
						break;

					case CC_US:	/* enter alpha mode */

						TK.tk_stat &= ~(TS_VECTM | TS_MARKM);
						v_scon();	/* enable alpha cursor */
						break;
					}
				}
			}

			else if ((TK.tk_flgs & TK_DIALG) == 0) {

				/*
				 * Alpha mode and the Dialog Area is disabled.
				 */
				switch (c) {

				case CC_BEL:	/* ring bell */

					kb_bell(tsp);
					break;

				case CC_BS:	/* move one space left */

					if (TK.tk_stat & TS_PANEL) {
						tekendpnl(tsp);
					}
					if ((TK.tk_cur.p_x -= TK.tk_fsz.s_x) < 0) {
						TK.tk_cur.p_x = 4096 / TK.tk_fsz.s_x - 1;
						TK.tk_cur.p_x *= TK.tk_fsz.s_x;
					}
					fixalpha(tsp);
					break;

				case CC_HT:	/* move one space right */

					if ((oflag & TABDLY) != TAB3) {
						if (TK.tk_stat & TS_PANEL) {
							tekendpnl(tsp);
						}
						TK.tk_cur.p_x += TK.tk_fsz.s_x;
						fixalpha(tsp);
					}
					else {

						/*
						 * Write spaces so the cursor
						 * moves to the next position
						 * which is a multiple of 8.
						 */
						chrem = TK.tk_cur.p_x / TK.tk_fsz.s_x;
						c = chrem / 8 + 1;

						/*
						 * The string contains 8
						 * spaces!
						 */
						tek_out(tsp, (unsigned char *)"        ", 8 * c - chrem);
					}
					break;

				case CC_LF:	/* move one line down */

					if (TK.tk_stat & TS_PANEL) {
						tekendpnl(tsp);
					}
					TK.tk_cur.p_y -= TK.tk_fsz.s_y;
					if (oflag & ONLCR) {
						TK.tk_cur.p_x = 0;
					}
					fixalpha(tsp);
					break;

				case CC_VT:	/* move one line up */

					if (TK.tk_stat & TS_PANEL) {
						tekendpnl(tsp);
					}
					TK.tk_cur.p_y += TK.tk_fsz.s_y;
					fixalpha(tsp);
					break;

				case CC_CR:	/* move to left margin */

					if (TK.tk_stat & TS_PANEL) {
						tekendpnl(tsp);
					}
					lc_to_pc(tsp, 0, TK.tk_cur.p_y);
					break;

				case CC_ESC:

					TK.tk_stat |= TS_ESCM;
					break;

				case CC_GS:	/* enter VECTOR mode */

					TK.tk_stat |= TS_VECTM | TS_LSKIP;
					v_scoff();	/* disable alpha cursor */
					break;

				case CC_FS:	/* enter MARKER mode */

					TK.tk_stat |= TS_MARKM;
					v_scoff();	/* disable alpha cursor */
					break;

				default:	/* printable character */

					/*
					 * Compute the number of characters
					 * that fits on the rest of the line.
					 */
					chrem = (4096 - TK.tk_cur.p_x) / TK.tk_fsz.s_x;
					if (chrem <= 0) {
						chrem = 1;	/* handles very small windows */
					}
					cp2 = --cp;
					len++;

					/*
					 * Compute the number of characters to
					 * output in one run.
					 */
					while (len > 0 && (*cp &= CMASK) >= TK.tk_minc &&
					       *cp <= TK.tk_maxc && chrem > 0) {
						cp++;
						len--;
						chrem--;
					}
					if ((chrem = cp - cp2) == 0) {
						cp++;
						len--;
					}
					else {

						/*
						 * Write the text.
						 */
						if (TK.tk_stat & TS_PANEL) {
							tekendpnl(tsp);
						}
						v_srot(0);
						v_sgincr(tsp->t_font.f_bsiz.s_x, 0);
						fixalpha(tsp);
						tektext(tsp, cp2, chrem);
						fixalpha(tsp);
					}
					break;
				}
			}
			else {

				/*
				 * Alpha mode and the Dialog Area is enabled.
				 */
				switch (c) {

				case CC_BEL:		/* ring bell */
					kb_bell(tsp);
					break;

				case CC_BS:		/* backspace */
					if (TK.tk_dcur.p_x > 0) {
						TK.tk_dcur.p_x--;
					}
					break;

				case CC_HT:		/* horizontal tab */
					if ((oflag & TABDLY) == TAB3) {

						/*
						 * Write spaces so the cursor
						 * moves to the next position
						 * which is a multiple of 8.
						 */
						c = TK.tk_dcur.p_x / 8 + 1;

						/*
						 * The string contains 8
						 * spaces!
						 */
						tek_out(tsp, (unsigned char *)"        ",
							8 * c - TK.tk_dcur.p_x);
					}
					else {
						c = TK.tk_dcur.p_x;
						tp = &TK.tk_tstop[(unsigned)c/TP_PER_EL];
						tmask = 1 << (c % TP_PER_EL);
						while (++c < TK.tk_dacols) {
							if ((tmask <<= 1) == 0) {
								tmask = 1;
								tp++;
							}
							if (*tp & tmask) {
								c++;
								break;	/* found tab stop */
							}
						}
						TK.tk_dcur.p_x = c - 1;
					}
					break;

				case CC_LF:		/* move one row down */
				case CC_VT:		/* move one row down */
					TK.tk_dcur.p_y++;
					if (c == CC_LF && (oflag & ONLCR)) {
						TK.tk_dcur.p_x = 0;
					}
					tekckscroll(tsp);
					break;

				case CC_CR:		/* move to left margin */
					TK.tk_dcur.p_x = 0;
					break;

				case CC_ESC:		/* escape sequence */
					TK.tk_stat |= TS_ESCM;
					break;

				case CC_GS:		/* enter VECTOR mode */
					TK.tk_stat |= TS_VECTM | TS_LSKIP;
					v_scoff();	/* turn off alpha cursor */
					break;

				case CC_FS:		/* enter MARKER mode */
					TK.tk_stat |= TS_MARKM;
					v_scoff();	/* turn off alpha cursor */
					break;

				default:		/* text */

					/*
					 * Compute the number of characters
					 * that fits on the rest of the line.
					 */
					c = NO;
					chrem = TK.tk_dacols - TK.tk_dcur.p_x;
					if (chrem == 1 && (TK.tk_stat & TS_ELIN)) {
						chrem = TK.tk_dacols;
						c = YES;
					}
					cp2 = --cp;
					len++;

					/*
					 * Compute the number of characters to
					 * output in one run.
					 */
					while (len > 0 && (*cp &= CMASK) >= TK.tk_minc &&
					       *cp <= TK.tk_maxc && chrem > 0) {
						cp++;
						len--;
						chrem--;
					}
					if ((chrem = cp - cp2) == 0) {

						/*
						 * Nothing to output.
						 */
						cp++;
						len--;
					}
					else {
						if (c != NO) {

							/*
							 * We must move to the
							 * next row.
							 */
							TK.tk_dcur.p_x = 0;
							TK.tk_dcur.p_y++;
							tekckscroll(tsp);
						}

						/*
						 * Write the text.
						 */
						tekdatxt(tsp, cp2, chrem);

						/*
						 * Update the alpha cursor
						 * position.
						 */
						TK.tk_dcur.p_x += chrem;
						if (TK.tk_dcur.p_x >= TK.tk_dacols) {
							TK.tk_dcur.p_x = TK.tk_dacols - 1;
							TK.tk_stat |= TS_ELIN;
						}
						else {
							TK.tk_stat &= ~TS_ELIN;
						}
						break;
					}
				}
			}
		}
	}

	/*
	 * Make sure the alpha cursor is correct positioned.
	 */
	if ((TK.tk_stat & (TS_VECTM | TS_MARKM | TS_GINM)) == 0) {
		if ((TK.tk_flgs & TK_DIALG) == 0) {
			v_mvscur(TK.tk_pxcur.p_x, TK.tk_pxcur.p_y);
		}
		else {
			v_mvscur(TK.tk_dcur.p_x * tsp->t_font.f_bsiz.s_x,
				 (TK.tk_dvlin - 1 - (TK.tk_dcur.p_y - TK.tk_d1lin)) * tsp->t_font.f_bsiz.s_y);
		}
	}

	/*
	 * Make sure the invert index is correctly set up.
	 */
	if ((TK.tk_flgs & TK_DIALG) == 0 || (TK.tk_stat & TS_GINM)) {
		v_invmsk(TK.tk_acmsk);
	}
	else {
		v_invmsk(TK.tk_dind.tk_cmsk);
	}

	return;
}	/* end of tek_out() */

#undef TK



/*
 * Decode XY coordinates and output lines, markers, or panel boundaries.
 */

#define		TK	tsp->t_t.t_tk		/* Tektronix 4105 terminal status structure */

#define		MAXLINE		16	/* max number of buffered lines */

static unsigned char *
vectmod(tsp, cp, len)
Register struct	  wtermin *tsp;	/* pointer to terminal window status */
Register unsigned char	  *cp;	/* pointer to string containing coordinates */
Register	  int	  len;	/* length of string */
{
	Register unsigned char	c;	/* next character in string */
	Register	  int	cx;	/* x coordinate */
	Register	  int	cy;	/* y coordinate */
	Register	  int	pcnt;	/* number of buffered line end points */
	Register	  pix_d	*pntp;	/* pointer to were to save next line end point */
	pix_d			lbuf[2*(MAXLINE+1)];	/* line end points buffer */

	/*
	 * Initialize the line end points buffer.
	 */
	pcnt = 1;
	pntp = &lbuf[2];
	*(pntp - 2) = TK.tk_pxcur.p_x;
	*(pntp - 1) = TK.tk_pxcur.p_y;

	while (len > 0 && ((c = *cp & CMASK) >= GSLIM || c == CC_GS)) {
		len--;
		cp++;
		if (c == CC_GS) {

			/*
			 * Do a dark vector.
			 */
			TK.tk_stat |= TS_LSKIP;

			/*
			 * Draw lines between the points collected so far.
			 */
			if (pcnt > 1) {
				if (pcnt == 2) {
					tekline(tsp, *(pntp - 4), *(pntp - 3), *(pntp - 2), *(pntp - 1));
				}
				else {
					tekpolyl(tsp, pcnt, &lbuf[0]);
				}

				/*
				 * Initialize the line endpoints buffer.
				 */
				pcnt = 1;
				pntp = &lbuf[2];
				*(pntp - 2) = TK.tk_pxcur.p_x;
				*(pntp - 1) = TK.tk_pxcur.p_y;
			}
		}
		else if (c >= LOWYLIM) {

			/*
			 * Low Y or Extra byte.
			 */
			if ((TK.tk_stat & TS_LOYR) == 0) {

				/*
				 * Low Y byte has not been received before.
				 */
				TK.tk_wcur.tk_loy = c;
				TK.tk_stat |= TS_LOYR;
			}
			else {

				/*
				 * We have already received a Low Y byte.
				 * That byte must have been the Extra byte.
				 */
				TK.tk_wcur.tk_xtra = TK.tk_wcur.tk_loy;
				TK.tk_wcur.tk_loy = c;
			}
		}
		else if (c >= LOWXLIM) {

			/*
			 * Low X byte.
			 */
			cx = TEKXCRD(TK.tk_wcur.tk_hix, (char)c, TK.tk_wcur.tk_xtra);
			cy = TEKYCRD(TK.tk_wcur.tk_hiy, TK.tk_wcur.tk_loy, TK.tk_wcur.tk_xtra);

			if (TK.tk_stat & TS_PANEL) {

				/*
				 * A panel is being defined.
				 */
				tekpnlpnt(tsp, cx, cy);
			}
			else if (TK.tk_stat & TS_MARKM) {

				/*
				 * Marker mode.
				 */
				tekmark(tsp, cx, cy);
			}
			else {

				/*
				 * Vector mode.
				 */
				if (TK.tk_stat & TS_LSKIP) {
					TK.tk_stat &= ~TS_LSKIP;
					lc_to_pc(tsp, cx, cy);

					/*
					 * Initialize the line endpoints
					 * buffer.
					 */
					pcnt = 1;
					pntp = &lbuf[2];
					*(pntp - 2) = TK.tk_pxcur.p_x;
					*(pntp - 1) = TK.tk_pxcur.p_y;
				}
				else {

					/*
					 * Save the end point of the line in
					 * the buffer.
					 */
					lc_to_pc(tsp, cx, cy);
					*pntp = TK.tk_pxcur.p_x;
					*(pntp + 1) = TK.tk_pxcur.p_y;
					pntp += 2;
					if (++pcnt >= MAXLINE + 1) {

						/*
						 * We must output the polyline
						 * collected so far.
						 */
						tekpolyl(tsp, pcnt, &lbuf[0]);
						pcnt = 1;
						pntp = &lbuf[2];
						*(pntp - 2) = TK.tk_pxcur.p_x;
						*(pntp - 1) = TK.tk_pxcur.p_y;
					}
				}
			}
			TK.tk_stat &= ~(TS_LOYR | TS_HIXR);
		}
		else {
			if (TK.tk_stat & TS_LOYR) {

				/*
				 * X high byte.
				 */
				if (TK.tk_stat & TS_HIXR) {
					TK.tk_wcur.tk_hiy = TK.tk_wcur.tk_hix;
				}
				TK.tk_wcur.tk_hix = c;
				TK.tk_stat |= TS_HIXR;
			}
			else {

				/*
				 * Y high byte.
				 */
				TK.tk_wcur.tk_hiy = c;
			}
		}
	}

	/*
	 * Draw lines between the collected points.
	 */
	if (pcnt > 1) {
		if (pcnt == 2) {
			tekline(tsp, *(pntp - 4), *(pntp - 3), *(pntp - 2), *(pntp - 1));
		}
		else {
			tekpolyl(tsp, pcnt, &lbuf[0]);
		}
	}

	return(cp);
}	/* end of vectmod() */

#undef TK



/*
 * This function if necessary adjusts the position of the alpha cursor.
 */

#define		TK	tsp->t_t.t_tk		/* Tektronix 4105 terminal status structure */

static
fixalpha(tsp)
Register struct	wtermin	*tsp;	/* pointer to terminal window status */
{
	Register pix_d	tmp;	/* temporary */

	tmp = 4096 - TK.tk_fsz.s_x;
	if (tmp < 0) {
		tmp = 0;	/* takes care of very small windows */
	}
	if (TK.tk_cur.p_x > tmp) {
		TK.tk_cur.p_x = 0;
		TK.tk_cur.p_y -= TK.tk_fsz.s_y;
	}
	else if (TK.tk_cur.p_x < 0) {
		TK.tk_cur.p_x = tmp;
	}

	if (TK.tk_cur.p_y > TK.tk_yhome) {
		TK.tk_cur.p_y = TK.tk_yhome;
	}
	else if (TK.tk_cur.p_y < 0) {
		TK.tk_cur.p_y = TK.tk_yhome;
	}
	lc_to_pc(tsp, TK.tk_cur.p_x, TK.tk_cur.p_y);

	return;
}	/* end of fixalpha() */

#undef TK



/*
 * This function is called before a Tektronix 4105 emulating window is
 * created.
 */

int
tekcreat(lu, tsp, wdp)
Register	int	lu;	/* logical unit number */
Register struct	wtermin	*tsp;	/* pointer to terminal window status */
Register struct	windat	*wdp;	/* pointer to data for window to create */
{
	if (wdp->wd_vxsz < 2 || wdp->wd_vysz < 2) {
		return(-V_SMALL);	/* virtual screen too small */
	}
	tekicols(tsp);		/* initialize colour intensities */
	if (tekpalette(lu, tsp, ON) != OK) {
		return(-V_NOMEM);
	}
	if (tekdalloc(lu, tsp) != OK) {
		m_free(MR_PALTAB, lu);
		return(-V_NOMEM);
	}
	wdp->wd_flags &= ~(W_STEXT | W_IEXBF);
	wdp->wd_wbcol = 0;
	wdp->wd_wfcol = 1;
	wdp->wd_imsk = 0 ^ 1;

	return(0);
}	/* end of tekcreat() */



/*
 * This function is called when the WDI v_wopen() routine failed to open
 * a window.
 */

tekcrfail(lu)
int	lu;		/* logical unit number */
{
	m_free(MR_PALTAB, lu);
	m_free(MR_DIALG, lu);

	return;
}	/* end of tekcrfail() */



/*
 * This function is called to initialize the Tektronix 4105 emulator status.
 */

#define		TK	tsp->t_t.t_tk		/* Tektronix 4105 terminal status structure */

tekitrm(tsp, winp, fn)
Register struct	wtermin	*tsp;	/* pointer to terminal window status */
struct		windat	*winp;	/* pointer to received window data */
int			fn;	/* font number */
{
	TK.tk_vm1sz.s_x = tsp->t_virt.s_x - 1;
	TK.tk_vm1sz.s_y = tsp->t_virt.s_y - 1;
	ts_gfont(tsp, fn);
	tekinit(tsp);
	TK.tk_tmod = TKM_TEK;
	if (tsp->t_ttyp == T_T4010) {
		TK.tk_eom[0] = 0;
		TK.tk_eom[1] = 0;
		TK.tk_flgs &= ~TK_DIALG;
	}

	return;
}	/* end of tekitrm() */

#undef TK



/*
 * This function is called when there has been something entered from the
 * keyboard.
 */

#define		TK	tsp->t_t.t_tk		/* Tektronix 4105 terminal status structure */

tekkbrd(tsp, cp, len, kflg)
Register struct	  wtermin *tsp;	/* pointer to terminal window status */
Register unsigned char	  *cp;	/* pointer to characters */
int			  len;	/* length of string */
int			  kflg;	/* keyboard type flag (NO = DIAB keyboard, YES = other) */
{
	Register		 int	len2;		/* string length */
	Register	unsigned char	*cp2;		/* pointer to modified string */
	unsigned		 char	*fkp;		/* pointer to programmed funtion key string */
	int				flen;		/* length of above */
	unsigned		 char	buf[128];	/* used to convert keyboard input */
	static	 const	unsigned char	kpnum[] = {	/* keypad numeric mode codes */
		'0', '1', '2', '3', '4', '5', '6', '7',
		'8', '9', '.', ',', '-', CC_CR
	};
	static	 const	unsigned char	kpappl[] = {	/* keypad application mode codes */
		'p', 'q', 'r', 's', 't', 'u', 'v', 'w',
		'x', 'y', 'n', 'l', 'm', 'M', 'P', 'Q',
		'R', 'S'
	};
	static	 const	unsigned char	curctl[] = {	/* cursor control codes */
		'A', 'B', 'C', 'D'
	};
	unsigned		 char	*ts_fnkey();

	if (TK.tk_flgs & TK_KYLOCK) {
		kb_bell(tsp);		/* keyboard is locked */
	}
	else {
		while (len > 0) {
			cp2 = &buf[0];
			while (len > 0 && cp2 < &buf[128-8]) {
				if (kflg != NO || *cp <= KB_MAXSTD) {
					if ((tsp->t_kbcmd & KC_CAPLK) &&
					    *cp >= G_kbd.kt_minlk && *cp <= G_kbd.kt_maxlk) {
						*cp += 'A' - 'a';
					}
					*cp2++ = *cp;
				}
				else if (*cp <= KB_MAXPAD) {
					if ((TK.tk_flgs & TK_KAPPL) == 0 && *cp < KB_MINPF) {
						*cp2++ = kpnum[*cp-KB_MINPAD];
					}
					else {
						*cp2 = CC_ESC;
						*(cp2 + 1) = 'O';
						*(cp2 + 2) = kpappl[*cp-KB_MINPAD];
						cp2 += 3;
					}
				}
				else if (*cp <= KB_MAXCUR) {
					*cp2 = CC_ESC;
					*(cp2 + 1) = '[';
					*(cp2 + 2) = curctl[*cp-KB_MINCUR];
					cp2 += 3;
				}
				else if (*cp >= KB_MINFN && *cp <= KB_MAXFN &&
					 (fkp = ts_fnkey(tsp, *cp, &flen)) != NULL) {
					if ((len2 = cp2 - &buf[0]) > 0) {
						cp2 = &buf[0];
						putkeys(tsp, cp2, len2);
					}
					putkeys(tsp, fkp, flen);
				}
				else if (*cp >= KB_F6 && *cp <= KB_MAXFN) {
					switch (*cp & ~(KB_FSHFT | KB_FCTRL)) {
					case KB_F11:
						*cp2++ = CC_ESC;
						break;
					case KB_F12:
						*cp2++ = CC_BS;
						break;
					case KB_F13:
						*cp2++ = CC_LF;
						break;
					}
				}
				else if (*cp == KB_CAPLK) {

					/*
					 * Toggle CAPs lock key.
					 */
					kb_tcap(tsp);
				}
				else if ((*cp & ~(KB_FSHFT | KB_FCTRL)) == KB_F1) {

					/*
					 * Hold Screen pressed.
					 */
					kb_thscr(tsp);
					if (tsp->t_kbcmd & KC_HOLD) {
						*cp2 = CC_D3;
					}
					else {
						*cp2 = CC_D1;
					}
					cp2++;
				}
				cp++;
				len--;
			}
			if ((len2 = cp2 - &buf[0]) > 0) {
				cp2 = &buf[0];
				putkeys(tsp, cp2, len2);
			}
		}
	}

	return;
}	/* end of tekkbrd() */

#undef TK



/*
 * This function is used by tekkbrd() to tell the TTY device driver emulator
 * that characters has been received from the keyboard. It also handles local
 * echo.
 */

#define		TK	tsp->t_t.t_tk		/* Tektronix 4105 terminal status structure */

static
putkeys(tsp, cp, len)
Register struct	  wtermin *tsp;		/* pointer to terminal window status */
Register unsigned char	  *cp;		/* pointer to characters */
Register	int	  len;		/* number of characters */
{
	if (TK.tk_flgs & TK_ECHO) {

		/*
		 * Local echo enabled.
		 */
		TK.tk_stat |= TS_LOCAL;
		v_pdraw(tsp->t_wn);
		tek_out(tsp, cp, len);
		v_edraw();
		TK.tk_stat &= ~TS_LOCAL;
	}
	if (TK.tk_flgs & TK_KYEXP) {
		tekkyexp(tsp, cp, len);
	}
	else {
		if (TK.tk_stat & TS_GINM) {
			tekginky(tsp, *cp++);
			len--;
		}
		if (len > 0) {
			ts_putchrs(tsp, cp, len);
		}
	}

	return;
}	/* end of putkeys() */

#undef TK



/*
 * This function is called when there a mouse change has occured.
 */

#define		TK	tsp->t_t.t_tk		/* Tektronix 4105 terminal status structure */

tekmrep(tsp, x, y, type)
Register struct	wtermin	*tsp;	/* pointer to terminal window status */
int			x;	/* x coordinate (not used) */
int			y;	/* y coordinate (not used) */
int			type;	/* type of change */
{
	Register byte	mbf;	/* to mouse button macro flags */
	Register int	mn;	/* macro number */

	switch (type) {
	case M_CMDBEG:		/* left button pressed */
		mbf = TK.tk_mmac[178-155];
		mn = -155;
		break;
	case M_CMDEND:		/* left button released */
		mbf = TK.tk_mmac[178-156];
		mn = -156;
		break;
	case M_CPBEG:		/* middle button pressed */
		mbf = TK.tk_mmac[178-157];
		mn = -157;
		break;
	case M_CPEND:		/* middle button released */
		mbf = TK.tk_mmac[178-158];
		mn = -158;
		break;
	default:
		return;
	}
	if (mbf != 0) {

		/*
		 * There is a macro defined for this mouse button.
		 */
		tekmkexp(tsp, mn, mbf);
	}

	return;
}	/* end of tekmrep() */

#undef TK



/*
 * This function must be called when a Tektronix 4105 window is closed in order
 * to free all allocated memory areas.
 */

tekclose(tsp)
struct	wtermin	*tsp;		/* pointer to terminal window status */
{
	Register int	wn;	/* WDI window number */

	wn = tsp->t_wn;
	m_free(MR_DIALG, tsp->t_lu);
	m_free(MR_ARRAY, wn);
	m_free(MR_MACRO, wn);
	m_free(MR_NMACRO, wn);
	m_free(MR_PANEL, wn);

	return;
}	/* end of tekclose() */
