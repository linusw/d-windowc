/* adm3a.c */

/*
 * This file contains a Lear Siegler ADM-3A terminal emulator.
 */

/* 1986-07-20, Peter Andersson, Dataindustrier DIAB AB */

/*
 * Functions in this file:
 *	adm_out()
 *	admitrm()
 *	admkbrd()
 *	putkeys()
 */

#include	"../h/terminal.h"
#include	<wdi.h>
#include	<wdidraw.h>
#include	<grphcard.h>
#include	<adm3a.h>
#include	<sys/types.h>
#ifdef PICTINT
#include	<sys/dir.h>
#endif PICTINT
#include	<sys/termio.h>
#include	<sys/stat.h>
#include	<dnix/ireq.h>
#include	"../h/adm3adefs.h"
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
 * Output characters, process control characters, etc.
 */

#define		A3	tsp->t_t.t_a3		/* ADM-3A terminal status structure */

adm_out(tsp, cp, len)
Register struct	wtermin	*tsp;	/* pointer to terminal window status */
Register unsigned char	*cp;	/* pointer to string to output */
Register	  int	len;	/* length of string */
{
	Register	  int	c;	/* character code and various uses */
	Register	  pix_d	xpos;	/* cursor position - x */
	Register unsigned char	minc;	/* code of min. printable character */
	Register	  int	tmp;	/* various uses */
	Register unsigned short	oflag;	/* terminal driver output mode flags */
	Register unsigned char	*cp2;	/* save of 'cp' */

	while (len > 0) {
		if (A3.a3_stat & AS_CURP) {

			/*
			 * We are decoding a Load Cursor escape sequence.
			 */
			switch (A3.a3_cpstate) {

			case ASCP_1:		/* just ESCape received */
				if (*cp != '=') {
					A3.a3_stat &= ~AS_CURP;
				}
				else {
					A3.a3_cpstate = ASCP_2;
				}
				break;

			case ASCP_2:		/* ESC and '=' received */
				if (*cp < ' ') {
					A3.a3_stat &= ~AS_CURP;
				}
				else {
					A3.a3_ycsav = *cp;
					A3.a3_cpstate = ASCP_3;
				}
				break;

			case ASCP_3:		/* the y coordinate received */
				if (*cp >= ' ') {
					A3.a3_cur.p_x = (*cp - ' ') * tsp->t_font.f_bsiz.s_x;
					A3.a3_cur.p_y = tsp->t_virt.s_y -
							(A3.a3_ycsav - ' ' + 1) * tsp->t_font.f_bsiz.s_y;
					if (A3.a3_cur.p_x > A3.a3_mcur.p_x) {
						A3.a3_cur.p_x = A3.a3_mcur.p_x;
					}
					if (A3.a3_cur.p_y < A3.a3_lryc) {
						A3.a3_cur.p_y = A3.a3_lryc;
					}
					v_mvscur(A3.a3_cur.p_x, A3.a3_cur.p_y);
				}
				A3.a3_stat &= ~AS_CURP;
				break;
			}
			cp++;
			len--;
		}
		else {

			/*
			 * Determine how many displayable characters we can
			 * output in one run.
			 */
			xpos = A3.a3_cur.p_x;
			minc = A3.a3_minc;
			if ((A3.a3_stat & AS_ADV) && minc == ' ') {
				minc++;
			}
			cp2 = cp;
			while (len > 0 && *cp >= minc && *cp <= A3.a3_maxc && xpos <= A3.a3_mcur.p_x) {
				cp++;
				len--;
				xpos += tsp->t_font.f_bsiz.s_x;
			}

			/*
			 * If there were any displayable characters, display
			 * them.
			 */
			if ((c = cp - cp2) > 0) {
				v_swrit(cp2, c);

				/*
				 * Update the cursor position.
				 */
				if (xpos > A3.a3_mcur.p_x) {
					if ((A3.a3_tsw & A3_AUTONL) == 0) {
						xpos = A3.a3_mcur.p_x;
					}
					else {
						xpos = 0;
						if ((A3.a3_cur.p_y -= tsp->t_font.f_bsiz.s_y) < A3.a3_lryc) {
							v_scroll(A3.a3_lryc, tsp->t_virt.s_y - 1,
								 tsp->t_font.f_bsiz.s_y);
							A3.a3_cur.p_y += tsp->t_font.f_bsiz.s_y;
						}
					}
					v_mvscur(xpos, A3.a3_cur.p_y);
				}
				A3.a3_cur.p_x = xpos;
			}

			/*
			 * Now take care of control characters.
			 */
			if (len > 0) {
				if ((c = *cp) > A3.a3_maxc) {
					cp++;
					len--;
				}
				else if (c < minc) {
					cp++;
					len--;
					if ((A3.a3_stat & AS_KYBRD) == 0) {
						oflag = tsp->t_ttyd.t_oflag;
						if ((oflag & OPOST) == 0) {
							oflag = 0;
						}
						else if (c == '\r' && (oflag & OCRNL)) {
							c = '\n';
							oflag = 0;
						}
					}

					switch (c) {

					case '\0':

						/*
						 * Nulls are sometimes used for
						 * padding so some programs
						 * sends a lot of them.
						 */
						while (len > 0 && *cp == '\0') {
							cp++;
							len--;
						}
						break;

					case AC_BEL:	/* sound audiable beep */
						if (A3.a3_tsw & A3_BEEP) {
							kb_bell(tsp);
						}
						break;

					case AC_BS:	/* backspace */
						if (A3.a3_cur.p_x > 0) {
							A3.a3_cur.p_x -= tsp->t_font.f_bsiz.s_x;
							v_mvscur(A3.a3_cur.p_x, A3.a3_cur.p_y);
						}
						break;

					case '\t':	/* tab character may be expanded */
						if ((A3.a3_stat & AS_KYBRD) == 0 &&
						    (oflag & TABDLY) == TAB3) {

							/*
							 * Write spaces so the
							 * cursor moves to the
							 * next position which
							 * is a multiple of 8.
							 */
							tmp = A3.a3_cur.p_x / tsp->t_font.f_bsiz.s_x;
							c = tmp / 8 + 1;

							/*
							 * The string contains
							 * 8 spaces.
							 */
							adm_out(tsp, (unsigned char *)"        ",
								8 * c - tmp);
						}
						break;

					case AC_LF:	/* linefeed */
						if ((A3.a3_stat & AS_KYBRD) == 0 && (oflag & ONLCR)) {
							A3.a3_cur.p_x = 0;
						}
						A3.a3_stat &= ~AS_ADV;
						if ((A3.a3_cur.p_y -= tsp->t_font.f_bsiz.s_y) < A3.a3_lryc) {
							v_scroll(A3.a3_lryc, tsp->t_virt.s_y - 1,
								 tsp->t_font.f_bsiz.s_y);
							A3.a3_cur.p_y += tsp->t_font.f_bsiz.s_y;
						}
						v_mvscur(A3.a3_cur.p_x, A3.a3_cur.p_y);
						break;

					case AC_CR:	/* return */
						if (A3.a3_tsw & A3_ADV) {
							A3.a3_stat |= AS_ADV;
						}
						A3.a3_cur.p_x = 0;
						v_mvscur(0, A3.a3_cur.p_y);
						break;

					case AC_VT:	/* upline */
						if (A3.a3_tsw & A3_CURCTL) {
							if ((A3.a3_cur.p_y += tsp->t_font.f_bsiz.s_y) >
							    A3.a3_mcur.p_y) {
								A3.a3_cur.p_y -= tsp->t_font.f_bsiz.s_y;
							}
							else {
								v_mvscur(A3.a3_cur.p_x, A3.a3_cur.p_y);
							}
						}
						break;

					case AC_FF:	/* forward space */
						if (A3.a3_tsw & A3_CURCTL) {
							if ((A3.a3_cur.p_x += tsp->t_font.f_bsiz.s_x) >
							    A3.a3_mcur.p_x) {
								A3.a3_cur.p_x = 0;
								if ((A3.a3_cur.p_y -=
								    tsp->t_font.f_bsiz.s_y) < A3.a3_lryc) {
									v_scroll(A3.a3_lryc,
										 tsp->t_virt.s_y - 1,
									         tsp->t_font.f_bsiz.s_y);
									A3.a3_cur.p_y +=
									        tsp->t_font.f_bsiz.s_y;
								}
							}
							v_mvscur(A3.a3_cur.p_x, A3.a3_cur.p_y);
						}
						break;

					case AC_SO:	/* unlock keyboard */
						A3.a3_stat &= ~AS_KYLOCK;
						kb_ulock(tsp);
						break;

					case AC_SI:	/* lock keyboard */
						if ((A3.a3_tsw & A3_LOCK) && (A3.a3_stat & AS_KYBRD) == 0) {
							A3.a3_stat |= AS_KYLOCK;
							kb_lock(tsp);
						}
						break;

					case AC_SUB:	/* clear screen */
						if ((A3.a3_tsw & A3_CLRSCR) == 0) {
							break;
						}
						v_clrall();
						/* fall through */

					case AC_RS:	/* home cursor */
						if (A3.a3_tsw & A3_CURCTL) {
							A3.a3_cur.p_y = A3.a3_mcur.p_y;
						}
						else {
							A3.a3_cur.p_y = A3.a3_lryc;
						}
						A3.a3_cur.p_x = 0;
						v_mvscur(0, A3.a3_cur.p_y);
						break;

					case AC_ESC:	/* start of Load Cursor sequence */
						if (A3.a3_tsw & A3_CURCTL) {
							A3.a3_stat |= AS_CURP;
							A3.a3_cpstate = ASCP_1;
						}
						break;

					case ' ':	/* advance cursor */
						if (A3.a3_stat & AS_ADV) {
							if ((A3.a3_cur.p_x += tsp->t_font.f_bsiz.s_x) >
							    A3.a3_mcur.p_x) {
								A3.a3_cur.p_x = 0;
								if ((A3.a3_cur.p_y -=
								     tsp->t_font.f_bsiz.s_y) < A3.a3_lryc) {
									v_scroll(A3.a3_lryc,
									         tsp->t_virt.s_y - 1,
									         tsp->t_font.f_bsiz.s_y);
									A3.a3_cur.p_y +=
									        tsp->t_font.f_bsiz.s_y;
								}
							}
							v_mvscur(A3.a3_cur.p_x, A3.a3_cur.p_y);
						}
						break;
					}
				}
			}
		}
	}

	return;
}	/* end of adm_out() */

#undef A3



/*
 * This function is called to initialize the Lear Siegler ADM-3A terminal
 * emulator.
 */

#define		A3	tsp->t_t.t_a3		/* ADM-3A terminal status structure */

admitrm(tsp, winp, fn)
Register struct	wtermin	*tsp;	/* pointer to terminal window status */
struct		windat	*winp;	/* pointer to obtained window data */
int			fn;	/* font number */
{
	Register int	tmp;	/* temporary */

	ts_gfont(tsp, fn);
	if ((A3.a3_mcur.p_x = tsp->t_virt.s_x / tsp->t_font.f_bsiz.s_x - 1) < 0) {
		A3.a3_mcur.p_x = 0;
	}
	A3.a3_mcur.p_x *= tsp->t_font.f_bsiz.s_x;
	A3.a3_mcur.p_y = tsp->t_virt.s_y - tsp->t_font.f_bsiz.s_y;
	tmp = tsp->t_virt.s_y / tsp->t_font.f_bsiz.s_y;
	A3.a3_lryc = tsp->t_virt.s_y - tmp * tsp->t_font.f_bsiz.s_y;
	A3.a3_tsw = winp->wd_tflgs;
	A3.a3_cur.p_x = 0;
	if (A3.a3_tsw & A3_CURCTL) {
		A3.a3_cur.p_y = A3.a3_mcur.p_y;
	}
	else {
		A3.a3_cur.p_y = A3.a3_lryc;
		v_pdraw(tsp->t_wn);
		v_mvscur(0, A3.a3_cur.p_y);
		v_edraw();
	}
	if ((A3.a3_minc = tsp->t_font.f_minc) < ' ') {
		A3.a3_minc = ' ';
	}
	A3.a3_maxc = tsp->t_font.f_maxc;
	A3.a3_stat = 0;

	return;
}	/* end of admitrm() */

#undef A3



/*
 * This function is called when there has been something entered from the
 * keyboard.
 */

#define		A3	tsp->t_t.t_a3		/* ADM-3A terminal status structure */

admkbrd(tsp, cp, len, kflg)
Register struct	wtermin	*tsp;	/* pointer to terminal window status */
unsigned	char	*cp;	/* pointer to characters */
int			len;	/* length of string */
int			kflg;	/* keyboard type flag (NO = DIAB keyboard, YES = other) */
{
	Register		 int	len2;		/* string length */
	Register	unsigned char	*cp1;		/* pointer to received string */
	Register	unsigned char	*cp2;		/* pointer to modified string */
	unsigned		 char	*fkp;		/* pointer to programmed function key string */
	int				flen;		/* length of above */
	static	 const	 unsigned char	keypad[] = {	/* keypad codes */
		'0', '1', '2', '3', '4', '5', '6', '7',
		'8', '9', '.', ',', '-', AC_CR
	};
	unsigned		char	*ts_fnkey();

	if (A3.a3_stat & AS_KYLOCK) {
		return;		/* keyboard locked */
	}

	/*
	 * Ignore all codes which are not 7 bit ASCII. The keypad is accepted.
	 */
	cp1 = cp2 = cp;
	len2 = len;
	while (--len2 >= 0) {
		if (kflg != NO || *cp1 <= KB_MAXSTD) {
			if ((tsp->t_kbcmd & KC_CAPLK) && *cp1 >= G_kbd.kt_minlk && *cp1 <= G_kbd.kt_maxlk) {
				*cp1 += 'A' - 'a';
			}
			*cp2++ = *cp1;
		}
		else if (*cp1 < KB_MINPF) {
			*cp2++ = keypad[*cp1-KB_MINPAD];
		}
		else if (*cp1 == KB_CAPLK) {
			kb_tcap(tsp);
		}
		else if (*cp1 >= KB_MINFN && *cp1 <= KB_MAXFN && (fkp = ts_fnkey(tsp, *cp1, &flen)) != NULL) {
			if ((len2 = cp2 - cp) > 0) {
				cp2 = cp;
				putkeys(tsp, cp2, len2);
			}
			putkeys(tsp, fkp, flen);
		}
		else {
			switch (*cp1 & ~(KB_FSHFT | KB_FCTRL)) {
			case KB_F1:		/* Hold Screen key */
				kb_thscr(tsp);
				if (tsp->t_kbcmd & KC_HOLD) {
					*cp2 = AC_DC3;		/* XOFF */
				}
				else {
					*cp2 = AC_DC1;		/* XON */
				}
				cp2++;
				break;
			case KB_F11:
				*cp2++ = AC_ESC;
				break;
			case KB_F12:
				*cp2++ = AC_BS;
				break;
			case KB_F13:
				*cp2++ = AC_LF;
				break;
			}
		}
		cp1++;
	}
	if ((len2 = cp2 - cp) > 0) {
		putkeys(tsp, cp, len2);
	}

	return;
}	/* end of admkbrd() */

#undef A3



/*
 * This function is used by admkbrd() to tell the TTY device driver emulator
 * that characters has been received from the keyboard. It also handles local
 * echo.
 */

#define		A3	tsp->t_t.t_a3		/* ADM-3A terminal status structure */

static
putkeys(tsp, cp, len)
Register struct	wtermin	*tsp;	/* pointer to terminal window status */
unsigned	char	*cp;	/* pointer to characters */
int			len;	/* length of above */
{
	if ((A3.a3_tsw & A3_FDX) == 0) {

		/*
		 * Half duplex.
		 */
		A3.a3_stat |= AS_KYBRD;
		v_pdraw(tsp->t_wn);
		adm_out(tsp, cp, len);
		v_edraw();
		A3.a3_stat &= ~AS_KYBRD;
	}
	ts_putchrs(tsp, cp, len);

	return;
}	/* end of putkeys() */

#undef A3
