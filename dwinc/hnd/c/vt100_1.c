/* vt100_1.c */

/*
 * This file contains routines to handle the output of characters and take
 * care of control characters and escape sequences when emulating a VT100.
 */

/* 1986-02-17, Peter Andersson, Dataindustrier DIAB AB */

/*
 * Functions in this file:
 *	vt100_out()
 *	eschand()
 *	ctlseq()
 *	repmous()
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
#include	"../h/config.h"
#include	"../h/vg100defs.h"
#include	"../h/defs.h"
#include	"../h/termtypes.h"
#include	"../h/structs.h"
#include	"../h/globals.h"

#ifdef NOREGS
#define	Register /* */
#else
#define	Register register
#endif NOREGS



/*
 * Output printable characters, control characters, and escape sequences to a
 * window.
 * This is a combination of a VT-100 and the UNIX tty device driver.
 */

#define		VG	tsp->t_t.t_vt		/* VG100 status structure */

vt100_out(tsp, str, len)
Register struct	  wtermin *tsp;		/* pointer to window terminal status */
Register unsigned char	  *str;		/* string to output */
Register	  int	  len;		/* # of chars in str */
{
	Register unsigned char	*str2;	/* str save */
	Register	  byte	*tabp;	/* to find next tab stop */
	Register unsigned char	c;	/* character code */
	Register unsigned char	cmask;	/* character mask */
	Register	  int	tmp;	/* temporary */
	Register	  int	chrem;	/* remaining character pos. on current line */
	Register	  int	cnt;	/* counter */
	byte			tmask;	/* to mask out tab stop marks */
	int			sflg;	/* scroll before output chars flag */
	unsigned	  char	*eschand();
	unsigned	  char	*vtpxwrt();
	unsigned	  char	*vtudk();
	unsigned	  char	*vtcmod();

	/*
	 * If an escape sequence is pending, complete it.
	 */
	if (VG.vt_esc != VTE_NO) {
		len -= (str2 = eschand(tsp, str, len)) - str;
		str = str2;
	}
	cmask = VT100MASK;
	if (VG.vt_tfl2 & TD2_VT200) {
		cmask = VT200MASK;
	}

	/*
	 * Now process the rest of the characters.
	 */
	while (len > 0) {
		if (VG.vt_dcs != DCS_NO) {

			switch (VG.vt_dcs) {

			case DCS_UDK:		/* user defined keys */
				len -= (str2 = vtudk(tsp, str, len)) - str;
				str = str2;
				break;

			case DCS_WPXD:		/* write pixel data */
				len -= (str2 = vtpxwrt(tsp, str, len)) - str;
				str = str2;
				break;

			case DCS_CMOD:		/* coordinate mode */
				len -= (str2 = vtcmod(tsp, str, len)) - str;
				str = str2;
				break;
			}

			/*
			 * The following check must be done, otherwise
			 * we may come into an infinite loop.
			 */
			if (len > 0 && (((c = *str & cmask) >= VG.vt_glmin && c <= VG.vt_glmax) ||
			    (c >= VG.vt_grmin && c <= VG.vt_grmax))) {
				str++;
				len--;
				continue;
			}
		}
		else {
			chrem = VG.vt_rcur - VG.vt_tcur.p_x + 1;
			sflg = NO;
			if (chrem == 1 && (VG.vt_tflgs & TD_WRAP) && (VG.vt_flags & VT_ENDLIN)) {

				/*
				 * We must scroll before output next
				 * character.
				 */
				chrem = VG.vt_rcur;
				sflg = YES;
			}
			str2 = str;		/* save start of string */

			/*
			 * Determine how many characters we shall output in
			 * one run.
			 */
			while (len > 0 && chrem > 0 &&
			       (((c = *str & cmask) >= VG.vt_glmin && c <= VG.vt_glmax)
			       || (c >= VG.vt_grmin && c <= VG.vt_grmax))) {
				*str++ = c;
				len--;
				chrem--;
			}
			if ((cnt = str - str2) > 0) {
				if (sflg != NO) {

					/*
					 * Force a CR-LF.
					 */
					VG.vt_tcur.p_x = 1;
					if (VG.vt_tcur.p_y == VG.vt_brcur) {

						/*
						 * We must scroll the window.
						 */
						vtnscrll(tsp, 1);
					}
					else if (VG.vt_tcur.p_y < VG.vt_bcur) {
						VG.vt_tcur.p_y++;
					}
				}
				vtsetcur(tsp);

				/*
				 * Set operation and colour modes.
				 */
				chrem = WD_C01;
				if (VG.vt_tflgs & TD_OSTRIK) {
					chrem = WD_C1;
				}
				v_smodes(VG.vt_chopm, chrem);
				VG.vt_opm = VG.vt_chopm;
				VG.vt_colm = chrem;

				v_swrit(str2, cnt);	/* display characters */

				/*
				 * Update the cursor position.
				 */
				VG.vt_tcur.p_x += cnt;
				if (VG.vt_tcur.p_x > VG.vt_rcur) {
					VG.vt_tcur.p_x = VG.vt_rcur;
					VG.vt_flags |= VT_ENDLIN;
				}
				else {
					VG.vt_flags &= ~VT_ENDLIN;
				}
			}
		}

		/*
		 * If characters left and the next character is a control
		 * character, process it.
		 */
		if (len > 0 && ((c = *str & cmask) < VG.vt_glmin ||
		    (c > VG.vt_glmax && c < VG.vt_grmin) || c > VG.vt_grmax)) {
			str++;
			len--;

			/*
			 * Process the control character.
			 */
			if ((VG.vt_flags & VT_KYBRD) == 0) {
				sflg = tsp->t_ttyd.t_oflag;
				if ((sflg & OPOST) == 0) {
					sflg = 0;
				}
				else if (c == C_CR && (sflg & OCRNL)) {
					c = C_LF;
					sflg = 0;
				}
			}

			switch (c) {
			case C_NUL:

				/*
				 * Nulls are used for padding, so some programs
				 * sends a lot of them.
				 */
				while (len > 0 && *str == C_NUL) {
					len--;
					str++;
				}
				break;

			case C_LF:		/* newline */
			case C_VT:		/* vertical tab */
			case C_FF:		/* form feed */

				if (VG.vt_tcur.p_y == VG.vt_brcur) {

					/*
					 * We must scroll the window.
					 */
					chrem = 1;
					if (c == C_LF) {
						while (len > 0 && *str == C_LF) {
							str++;
							len--;
							chrem++;
						}
					}
					vtnscrll(tsp, chrem);
				}
				else if (VG.vt_tcur.p_y < VG.vt_bcur) {
					VG.vt_tcur.p_y++;
				}
				if ((VG.vt_tflgs & TD_NL) == 0) {
					if ((VG.vt_flags & VT_KYBRD) || (sflg & ONLCR) == 0) {
						break;	/* don't add a carriage return */
					}
				}
				/* fall through */

			case C_CR:		/* carriage return */

				VG.vt_tcur.p_x = 1;
				break;

			case C_BS:		/* backspace */

				if (VG.vt_tcur.p_x > 1) {
					VG.vt_tcur.p_x--;	/* back cursor */
				}
				break;

			case C_HT:		/* tab */

				tmp = VG.vt_tcur.p_x - 1;
				if ((VG.vt_flags & VT_KYBRD) == 0 && (sflg & TABDLY) == TAB3) {

					/*
					 * Write spaces so the cursor moves to
					 * the next position which is a
					 * multiple of 8.
					 */
					chrem = tmp / 8 + 1;

					/*
					 * The string contains 8 spaces!
					 */
					vt100_out(tsp, (unsigned char *)"        ", 8 * chrem - tmp);
				}
				else {
					chrem = 0;
					tabp = &VG.vt_tstop[(unsigned int)tmp/TP_PER_EL];
					tmask = 1 << ((unsigned int)tmp % TP_PER_EL);
					while (++tmp < VG.vt_rcur) {
						chrem++;
						if ((tmask <<= 1) == 0) {
							tmask = 1;
							tabp++;
						}
						if (*tabp & tmask) {
							tmp++;
							break;	/* found tab stop */
						}
					}
					VG.vt_tcur.p_x = tmp;
				}
				break;

			case C_BELL:		/* bell */

				kb_bell(tsp);
				break;

			case C_DCS:		/* device control string */
			case C_CSI:		/* control sequence */

				str--;
				len++;

			case C_ESC:		/* escape sequence */

				len -= (str2 = eschand(tsp, str, len)) - str;
				str = str2;
				break;

			default:

				switch (c) {
				case C_IND:	/* index */
				case C_NEL:	/* next line */
				case C_HTS:	/* set horizontal tab stop */
				case C_RI:	/* reverse index */
				case C_ST:	/* string terminator */
					ctlseq(tsp, c);
					break;
				}
				break;		/* just skip other control chars */
			}
		}

	}

	/*
	 * Make sure the text cursor is correctly positioned.
	 */
	vtsetcur(tsp);

	return;
}	/* end of vt100_out() */

#undef VG



/*
 * Function to take care of the decoding and execution of escape sequences.
 * On entry the escape code is supposed to has been skipped (in case of a new
 * escape sequence) or a sequence under processing is going to be completed.
 * On exit a pointer to the first character after the escape sequence or beyond
 * the string is returned.
 */

#define		INTERMED(c)	((c) >= ' ' && (c) <= '/')
#define		ENDESCSEQ(c)	((c) >= '0' && (c) <= '~')
#define		ENDCTLSEQ(c)	((c) >= '@' && (c) <= '~')

#define		VG	tsp->t_t.t_vt		/* VG100 status structure */

static unsigned char *
eschand(tsp, str, len)
Register struct	  wtermin *tsp;	/* pointer to window terminal status */
Register unsigned char	  *str;	/* string containing the sequence or a part of it */
int			  len;	/* length of str */
{
	Register		 pix_d	*para;		/* pointer to escape parameters */
	Register		 int	npara;		/* # of escape parameters */
	Register	unsigned char	c;		/* a character in str */
	Register		 int	i;		/* loop index and temporary variable */
	Register		 int	j;		/* loop index and temporary variable */
	Register		 int	val;		/* temporary value */
	Register		 char	*cp;		/* various uses */
	unsigned		 char	cmask;		/* character mask */
	int				x;		/* x coordinate */
	int				y;		/* y coordinate */
	int				w;		/* width */
	int				h;		/* height */
	byte				tmask;		/* used to mask out tab stop marks */
	col_t				colval;		/* used to read pixel colour */
	static	const	unsigned char	newlin = C_LF;	/* 1 character string containg an nl */
	char				repbuf[42];	/* report sequence buffer */
	char				*itoa();	/* integer to ASCII conversion */

	/*
	 * Scan the string, while extracting possible parameters and put them
	 * in a stack, to check for a closed escape sequence within the given
	 * length. If not a closed sequence, the escape sequence will be taken
	 * care of later.
	 * Control characters embedded in the sequence are taken care of
	 * immediately.
	 */
restart:		/* jump back here if an escape is encountered */
	if (VG.vt_esc == VTE_NO) {	/* if start new sequence */
		VG.vt_esc = VTE_ESC;
		VG.vt_nepara = 0;
		VG.vt_epara[0] = 0;
	}
	if (len <= 0) {
		return(str);	/* complete later */
	}
	cmask = VT100MASK;
	if (VG.vt_tfl2 & TD2_VT200) {
		cmask = VT200MASK;
	}

	/*
	 * If the type of escape sequence is not determined yet, do that.
	 */
	if (VG.vt_esc == VTE_ESC) {
		c = *str++ & cmask;
		len--;

		switch (c) {

		case C_CSI:
		case '[':		/* control escape sequence */

			VG.vt_esc = VTE_CSI;
			break;

		case ':':		/* private escape sequence */

			VG.vt_esc = VTE_PCTL;
			break;

		case C_DCS:
		case 'P':		/* device control string sequence */
			VG.vt_esc = VTE_EP;
			break;

		case '(':
		case ')':		/* select new character set */

			VG.vt_esc = VTE_SCS;
			break;

		case C_ESC:		/* start a new escape sequence */

			goto restart;

		case C_CAN:
		case C_SUB:		/* abort the escape sequence */

			VG.vt_esc = VTE_NO;
			return(str);

		default:

			if (c < ' ') {	/* control character, execute immediately */
				VG.vt_esc = VTE_NO;	/* not escape mode */
				vt100_out(tsp, str - 1, 1);
				goto restart;			/* start over */
			}
			else {		/* it is an esacpe sequence without parameters */
				VG.vt_esc = VTE_SESC;
				str--;		/* compensate */
				len++;
			}
			break;
		}
	}
	while (len > 0) {
		c = *str & cmask;
		if (c == C_ESC) {
			str++;
			len--;
			VG.vt_esc = VTE_NO;
			goto restart;
		}
		else if (c == C_CSI || c == C_DCS) {
			VG.vt_esc = VTE_NO;
			goto restart;
		}
		else if (c == C_CAN || c == C_SUB) {
			VG.vt_esc = VTE_NO;
			return(str + 1);
		}
		else if (c < ' ') {
			val = VG.vt_esc;
			VG.vt_esc = VTE_NO;
			vt100_out(tsp, str, 1);
			VG.vt_esc = val;
		}
		else {
			break;
		}
		str++;
		len--;
	}
	if (len <= 0) {
		return(str);
	}
	if (VG.vt_esc == VTE_CSI) {

		/*
		 * Control sequence.
		 */
		if (c != '?') {
			VG.vt_esc = VTE_CTL;
		}
		else {
			VG.vt_esc = VTE_QCTL;
			str++;
			len--;
		}
	}
	else if (VG.vt_esc == VTE_EP) {

		/*
		 * Device control string.
		 */
		if (c != ':') {
			VG.vt_esc = VTE_DCS;
		}
		else {
			VG.vt_esc = VTE_PDCS;
			str++;
			len--;
		}
	}

	/*
	 * The type of the escape sequence is determined, perform the rest.
	 */
	switch (VG.vt_esc) {

	case VTE_CTL:		/* control sequence */
	case VTE_QCTL:		/* control sequence with '?' parameter modifier */
	case VTE_PCTL:		/* private control sequence */
	case VTE_DCS:		/* device control string */
	case VTE_PDCS:		/* private device control string */

		npara = VG.vt_nepara;
		para = &VG.vt_epara[npara];

		/*
		 * Extract the parameters.
		 */
		while (--len >= 0) {
			c = *str & cmask;
			if (c == ';') {		/* new parameter */
				if (++npara >= MAXEPARA) {

					/*
					 * Too many parameters in escape
					 * sequence, abort.
					 */
					VG.vt_esc = VTE_NO;
					return(str);
				}
				*++para = 0;		/* zero next parameter */
			}
			else if (c >= '0' && c <= '?') {
				*para = 10 * (*para) + c - '0';
			}
			else if (ENDCTLSEQ(c)) {	/* if terminating char */
				break;
			}
			else if (INTERMED(c)) {
				if (VG.vt_esc == VTE_CTL) {
					VG.vt_imed = c;
				}
				else {
					VG.vt_imed = 0;	/* make illegal */
				}
				VG.vt_esc = VTE_ICTL;
				break;
			}
			else if (c == C_ESC) {	/* start a new sequence */
				str++;
				VG.vt_esc = VTE_NO;
				goto restart;
			}
			else if (c == C_CSI || c == C_DCS) {
				VG.vt_esc = VTE_NO;
				len++;
				goto restart;
			}
			else if (c == C_CAN || c == C_SUB) {

				/*
				 * Abort the escape sequence.
				 */
				VG.vt_esc = VTE_NO;
				return(str + 1);
			}
			else if (c < ' ') {

				/*
				 * Control characters executes immediately.
				 */
				val = VG.vt_esc;
				VG.vt_esc = VTE_NO;
				vt100_out(tsp, str, 1);
				VG.vt_esc = val;
			}
			else {

				/*
				 * Illegal character in escape sequence.
				 */
				VG.vt_esc = VTE_NO;
				return(str);
			}
			str++;		/* next character */
		}

		VG.vt_nepara = npara;	/* save no. of parameters */
		if (len < 0) {
			return(str);		/* escape sequence not complete */
		}
		str++;			/* point beyond processed characters */

	case VTE_ICTL:		/* control sequence with intermediate character */

		if (VG.vt_esc == VTE_ICTL) {
			while (len > 0) {
				c = *str & cmask;
				if (c == C_ESC) {
					str++;
					len--;
					VG.vt_esc = VTE_NO;
					goto restart;
				}
				else if (c == C_CSI || c == C_DCS) {
					VG.vt_esc = VTE_NO;
					goto restart;
				}
				else if (c == C_CAN || c == C_SUB) {
					VG.vt_esc = VTE_NO;
					return(str + 1);
				}
				else if (c < ' ') {
					val = VG.vt_esc;
					VG.vt_esc = VTE_NO;
					vt100_out(tsp, str, 1);
					VG.vt_esc = val;
					str++;
					len--;
				}
				else {
					break;
				}
			}
			if (len <= 0) {
				return(str);
			}
			str++;
			len--;
		}

		npara = VG.vt_nepara + 1;
		para = &VG.vt_epara[0];

		switch (VG.vt_esc) {

		case VTE_DCS:		/* device control string */

			/*
			 * It may be the start of a device control string.
			 * Ignore it if we already handles a (private) device
			 * control string.
			 */
			if (VG.vt_dcs == DCS_NO) {

				switch (c) {

				case DECUDK:		/* user defined keys */

					/* WSC P <Pc> ; <Pl> | */

					if (npara < 2) {
						*(para + 1) = 0;
					}
					if ((VG.vt_flags & VT_KYLOCK) == 0 && (VG.vt_tfl2 & TD2_VT200) &&
					    (*para == 0 || *para == 1) &&
					    (*(para + 1) == 0 || *(para + 1) == 1)) {
						if (*para == 0) {

							/*
							 * Clear all keys.
							 */
							m_free(MR_UDK, tsp->t_wn);
						}
						if (*(para + 1) == 0) {

							/*
							 * Lock all keys.
							 */
							VG.vt_flags |= VT_KYLOCK;
						}
						VG.vt_udk.udk_key = 0;
						VG.vt_udk.udk_flg = UDK_KEY;
						VG.vt_dcs = DCS_UDK;
						VG.vt_esc = VTE_NO;
						return(str);
					}
					break;
				}
			}
			break;

		case VTE_PDCS:		/* private device control string */

			/*
			 * It may be the start of a private device control
			 * string. Ignore it if we already handles a (private)
			 * device control string.
			 */
			if (VG.vt_dcs == DCS_NO) {

				switch (c) {

				case WPXD:		/* write pixel data */

					/* ESC P : <x1> ; <y1> ; <x2> ; <y2> w */

					while (npara < 4) {
						*(para + npara++) = 0;
					}
					if (*para <= *(para + 2)) {
						VG.vt_pinc.s_x = 1;
					}
					else {
						VG.vt_pinc.s_x = -1;
					}
					if (*(para + 1) <= *(para + 3)) {
						VG.vt_pinc.s_y = 1;
					}
					else {
						VG.vt_pinc.s_y = -1;
					}
					VG.vt_pvp1.p_x = VG.vt_cpv.p_x = *para;
					VG.vt_pvp1.p_y = VG.vt_cpv.p_y = *(para + 1);
					VG.vt_pvp2.p_x = *(para + 2);
					VG.vt_pvp2.p_y = *(para + 3);
					VG.vt_mspx = 0;
					VG.vt_esc = VTE_NO;
					VG.vt_dcs = DCS_WPXD;
					return(str);

				case CRDMOD:		/* coordinate mode */

					/* ESC P : <type> ; <pattno> ; <colno> c */

					VG.vt_esc = VTE_NO;
					if (*para >= CM_MIN && *para <= CM_MAX) {
						i = 0;
						j = 0;
						if (npara > 1) {
							i = (unsigned int)(*(para + 1)) % MAXPATT;
							if (npara > 2) {
								j = (unsigned int)(*(para + 2)) % CMAPSZ;
							}
						}
						VG.vt_cmod.vt_type = *para;
						VG.vt_cmod.vt_ptn = i;
						VG.vt_cmod.vt_col = G_ccmtp->cm_tbl[j];
						VG.vt_cmod.vt_first.p_x = -1;
						VG.vt_cmod.vt_prev.p_x = -1;
						VG.vt_cmod.vt_hiy = '\0';
						VG.vt_cmod.vt_xtra = '\0';
						VG.vt_cmod.vt_loy = '\0';
						VG.vt_cmod.vt_hix = '\0';
						VG.vt_cmod.vt_psiz = 0;
						VG.vt_cmod.vt_pend = 0;
						VG.vt_flags &= ~(VT_LOYR | VT_HIXR);
						VG.vt_dcs = DCS_CMOD;
						return(str);
					}
					break;
				}
			}
			break;

		case VTE_CTL:		/* control sequence */

			switch (c) {

			case CUU:	/* cursor up */

				/* ESC [ <Pn> A */

				if ((val = *para) <= 0) {
					val = 1;
				}
				i = VG.vt_tcur.p_y;
				VG.vt_tcur.p_y -= val;
				if (VG.vt_tcur.p_y < VG.vt_urcur) {
					if ((pix_d)i >= VG.vt_urcur) {
						VG.vt_tcur.p_y = VG.vt_urcur;
					}
					else if (VG.vt_tcur.p_y < 1) {
						VG.vt_tcur.p_y = 1;
					}
				}
				break;

			case CUD:	/* cursor down */

				/* ESC [ <Pn> B */

			case VPR:	/* vertical position relative */

				/* ESC [ <Pn> e */

				if ((val = *para) <= 0) {
					val = 1;
				}
				i = VG.vt_tcur.p_y;
				VG.vt_tcur.p_y += val;
				if (VG.vt_tcur.p_y > VG.vt_brcur) {
					if ((pix_d)i <= VG.vt_brcur) {
						VG.vt_tcur.p_y = VG.vt_brcur;
					}
					else if (VG.vt_tcur.p_y > VG.vt_bcur) {
						VG.vt_tcur.p_y = VG.vt_bcur;
					}
				}
				break;

			case CUF:	/* cursor forward */

				/* ESC [ <Pn> C */

			case HPR:	/* horizontal position relative */

				/* ESC [ <Pn> a */

				if ((val = *para) <= 0) {
					val = 1;
				}
				VG.vt_tcur.p_x += val;
				if (VG.vt_tcur.p_x > VG.vt_rcur) {
					VG.vt_tcur.p_x = VG.vt_rcur;
				}
				break;

			case CUB:	/* cursor backward */

				/* ESC [ <Pn> D */

				if ((val = *para) <= 0) {
					val = 1;
				}
				VG.vt_tcur.p_x -= val;
				if (VG.vt_tcur.p_x < 1) {
					VG.vt_tcur.p_x = 1;
				}
				break;

			case VPA:	/* vertical position absolute */

				/* ESC [ <Pn> d */

				/*
				 * If we load the current x alpha cursor
				 * position into parameter 2, we can use
				 * the CUP code.
				 */
				*(para + 1) = VG.vt_tcur.p_x;
				npara++;

			case CUP:	/* cursor position */

				/* ESC [ <row> ; <col> H */

			case HVP:	/* horizontal and vertical position */

				/* ESC [ <row> ; <col> f */

				if (npara < 2) {
					*(para + 1) = 0;
				}
				if ((i = *(para + 1)) <= VG.vt_rcur) {
					if (i <= 0) {
						i = 1;
					}
					if ((val = *para) <= 0) {
						val = 1;
					}
					if (VG.vt_tflgs & TD_ORIGIN) {
						j = VG.vt_urcur + val - 1;
						if ((pix_d)j <= VG.vt_brcur) {
							VG.vt_tcur.p_y = j;
							VG.vt_tcur.p_x = i;
						}
					}
					else if ((pix_d)val <= VG.vt_bcur) {
						VG.vt_tcur.p_y = val;
						VG.vt_tcur.p_x = i;
					}
				}
				break;

			case EL:	/* erase in line */

				/* ESC [ <Ps> ; <Ps> ; .... ; <Ps> K */

				do {
					switch (*para++) {

					case 0:		/* erase to end of line */
						vtelin(tsp, 1);
						break;

					case 1:		/* erase from beginning of line */
						vtelin(tsp, -1);
						break;

					case 2:		/* erase the whole line */
						vtelin(tsp, 0);
						break;
					}
				} while (--npara > 0);
				break;

			case ED:	/* erase in display */

				/* ESC [ <Ps> ; <Ps> ; .... ; <Ps> J */

				do {
					switch (*para++) {

					case 0:		/* erase to end of screen */
						vtescr(tsp, 1);
						break;

					case 1:		/* erase from start of screen */
						vtescr(tsp, -1);
						break;

					case 2:		/* erase the whole screen */
						vtescr(tsp, 0);
						break;
					}
				} while (--npara > 0);
				break;

			case TBC:	/* tabulation clear */

				/* ESC [ <Ps> ; <Ps> ; .... ; <Ps> g */

				do {
					switch (*para++) {

					case 0:		/* clear tab stop at cur. pos. */

						i = VG.vt_tcur.p_x - 1;
						VG.vt_tstop[(unsigned int)i/TP_PER_EL] &=
							~(1 << ((unsigned int)i % TP_PER_EL));
						break;

					case 2:
					case 3:		/* clear all horizontal tab stops */

						cp = (char *)&VG.vt_tstop[0];
						i = TSTOPSZ;
						do {
							*((byte *)cp) = 0;
							cp += sizeof(byte);
						} while (--i != 0);
						break;
					}
				} while (--npara > 0);
				break;

			case STBM:	/* set top and bottom margin (region) */

				/* ESC [ <top> ; <bottom> r */

				if ((i = *para) <= 0) {
					i = 1;
				}
				j = *(para + 1);
				if ((pix_d)j > VG.vt_bcur) {
					j = VG.vt_bcur;		/* limit to bottom */
				}
				if (npara == 2 && i < j) {
					VG.vt_urcur = i;
					VG.vt_brcur = j;
				}
				else {

					/*
					 * Reset to default values.
					 */
					VG.vt_urcur = 1;
					VG.vt_brcur = VG.vt_bcur;
				}

				/*
				 * Put the cursor in home position.
				 */
				VG.vt_tcur.p_x = 1;
				if (VG.vt_tflgs & TD_ORIGIN) {
					VG.vt_tcur.p_y = VG.vt_urcur;
				}
				else {
					VG.vt_tcur.p_y = 1;
				}
				break;

			case SGR:	/* select graphic rendition */

				/* ESC [ <Ps> ; <Ps> ; .... ; <Ps> m */

				do {
					switch (*para++) {

					case 0:		/* all attributes off */
						VG.vt_tflgs &= ~(TD_USCORE | TD_REVERSE |
								 TD_BOLD | TD_BLINK);
						v_uloff();
						vtsymcol(tsp);
						break;

					case 1:		/* display bold */
						VG.vt_tflgs |= TD_BOLD;
						vtsymcol(tsp);
						break;

					case 4:		/* display underscore */
						VG.vt_tflgs |= TD_USCORE;
						v_ulon();
						break;

					case 5:		/* display blinking */
						VG.vt_tflgs |= TD_BLINK;
						vtsymcol(tsp);
						break;

					case 7:		/* display negative (reverse) image */
						VG.vt_tflgs |= TD_REVERSE;
						vtsymcol(tsp);
						break;

					case 22:	/* display normal intensity */
						VG.vt_tflgs &= ~TD_BOLD;
						vtsymcol(tsp);
						break;

					case 24:	/* display not underlined */
						VG.vt_tflgs &= ~TD_USCORE;
						v_uloff();
						break;

					case 25:	/* display not blinking */
						VG.vt_tflgs &= ~TD_BLINK;
						vtsymcol(tsp);
						break;

					case 27:	/* display positive image */
						VG.vt_tflgs &= ~TD_REVERSE;
						vtsymcol(tsp);
						break;
					}
				} while (--npara > 0);
				break;

			case SM:		/* set mode */

				/* ESC [ <Ps> ; <Ps> ; .... ; <Ps> h */

				do {
					switch (*para++) {

					case KAM:

						VG.vt_tfl2 |= TD2_LOCK;
						kb_lock(tsp);
						break;

					case SRM:

						VG.vt_tfl2 &= ~TD2_ECHO;
						break;

					case LNM:

						VG.vt_tflgs |= TD_NL;
						break;
					}
				} while (--npara > 0);
				break;

			case RM:		/* reset mode */

				/* ESC [ <Ps> ; <Ps> ; .... ; <Ps> l */

				do {
					switch (*para++) {

					case KAM:

						VG.vt_tfl2 &= ~TD2_LOCK;
						kb_ulock(tsp);
						break;

					case SRM:

						VG.vt_tfl2 |= TD2_ECHO;
						break;

					case LNM:

						VG.vt_tflgs &= ~TD_NL;
						break;
					}
				} while (--npara > 0);
				break;

			case DSR:		/* device status report */

				/* ESC [ <Ps> ; <Ps> ; .... ; <Ps> n */

				do {
					cp = &repbuf[0];
					if (VG.vt_tfl2 & TD2_8BIT) {
						*cp++ = C_CSI;
					}
					else {
						*cp = C_ESC;
						*(cp + 1) = '[';
						cp += 2;
					}

					switch (*para++) {

					case R_RTS:	/* report oprating status */

						*cp = '0';
						*(cp + 1) = DSR;
						cp += 2;
						break;

					case R_RCP:	/* report active (text) cursor pos. */

						i = VG.vt_tcur.p_y;
						if (VG.vt_tflgs & TD_ORIGIN) {
							i -= VG.vt_urcur - 1;
						}
						if (i <= 0) {
							i = 1;
						}
						cp = itoa(i, cp);
						*cp = ';';
						cp = itoa(VG.vt_tcur.p_x, cp + 1);
						*cp++ = CPR;
						break;
					}
					if (cp > &repbuf[2]) {
						vtsndrep(tsp, &repbuf[0], cp - &repbuf[0]);
					}
				} while (--npara > 0);
				break;

			case DA:		/* device attributes */

				/* ESC [ <Pn> c */

				do {
					switch (*para++) {
					case 0:
						strcpy(&repbuf[0], "\033[?1;0c");
						vtsndrep(tsp, &repbuf[0], 7);
						break;
					}
				} while (--npara > 0);
				break;

			case CHT:		/* cursor horizontal tabulation */

				/* ESC [ <Pn> I */

				val = VG.vt_tcur.p_x - 1;
				cp = (char *)&VG.vt_tstop[(unsigned int)val/TP_PER_EL];
				tmask = 1 << ((unsigned int)val % TP_PER_EL);
				if ((i = *para) <= 0) {
					i = 1;
				}
				val++;
				do {
					while ((pix_d)val < VG.vt_rcur) {
						val++;
						if ((tmask <<= 1) == 0) {
							tmask = 1;
							cp += sizeof(byte);
						}
						if (*((byte *)cp) & tmask) {
							break;	/* found tab stop */
						}
					}
				} while (--i > 0);
				VG.vt_tcur.p_x = val;
				break;

			case CBT:		/* cursor backward tabulation */

				/* ESC [ <Pn> Z */

				val = VG.vt_tcur.p_x - 1;
				cp = (char *)&VG.vt_tstop[(unsigned int)val/TP_PER_EL];
				tmask = 1 << ((unsigned int)val % TP_PER_EL);
				if ((i = *para) <= 0) {
					i = 1;
				}
				do {
					while (val > 0) {
						val--;
						if ((tmask >>= 1) == 0) {
							tmask = 1 << (TP_PER_EL - 1);
							cp -= sizeof(byte);
						}
						if (*((byte *)cp) & tmask) {
							break;	/* found tab stop */
						}
					}
				} while (--i > 0);
				VG.vt_tcur.p_x = val + 1;
				break;

			case CHA:		/* cursor horizontal absolute */

				/* ESC [ <Pn> G */

			case HPA:		/* horizontal position absolute */

				/* ESC [ <Pn> ` */

				if ((val = *para) <= 0) {
					val = 1;
				}
				if (val <= VG.vt_rcur) {
					VG.vt_tcur.p_x = val;
				}
				break;

			case CNL:		/* cursor next line */

				/* ESC [ <Pn> E */

				if ((val = *para) <= 0) {
					val = 1;
				}
				i = VG.vt_tcur.p_y;
				VG.vt_tcur.p_y += val;
				if (VG.vt_tcur.p_y > VG.vt_brcur) {
					if ((pix_d)i <= VG.vt_brcur) {
						vtnscrll(tsp, VG.vt_tcur.p_y - VG.vt_brcur);
						VG.vt_tcur.p_y = VG.vt_brcur;
					}
					else if (VG.vt_tcur.p_y > VG.vt_bcur) {
						VG.vt_tcur.p_y = VG.vt_bcur;
					}
				}
				VG.vt_tcur.p_x = 1;
				break;

			case CPL:		/* cursor preceding line */

				/* ESC [ <Pn> F */

				if ((val = *para) <= 0) {
					val = 1;
				}
				i = VG.vt_tcur.p_y;
				VG.vt_tcur.p_y -= val;
				if (VG.vt_tcur.p_y < VG.vt_urcur) {
					if ((pix_d)i >= VG.vt_urcur) {
						vtrscrll(tsp, VG.vt_urcur - VG.vt_tcur.p_y);
						VG.vt_tcur.p_y = VG.vt_urcur;
					}
					else if (VG.vt_tcur.p_y < 1) {
						VG.vt_tcur.p_y = 1;
					}
				}
				VG.vt_tcur.p_x = 1;
				break;

			case CTC:		/* cursor tabulation control */

				/* ESC [ <Ps> ; <Ps> ; .... ; <Ps> W */

				do {
					i = VG.vt_tcur.p_x - 1;
					val = (unsigned int)i / TP_PER_EL;
					i = 1 << ((unsigned int)i % TP_PER_EL);

					switch (*para++) {

					case 0:		/* set tab stop at cur. pos. */
						VG.vt_tstop[val] |= i;
						break;

					case 2:		/* clear tab stop at cur. pos. */
						VG.vt_tstop[val] &= ~i;
						break;

					case 4:		/* clear all tab stops */
					case 5:
						cp = (char *)&VG.vt_tstop[0];
						i = TSTOPSZ;
						do {
							*((byte *)cp) = 0;
							cp += sizeof(byte);
						} while (--i != 0);
						break;
					}
				} while (--npara > 0);
				break;

			case IL:		/* insert line */

				/* ESC [ <Pn> L */

			case DL:		/* delete line */

				/* ESC [ <Pn> M */

				if (VG.vt_tcur.p_y >= VG.vt_urcur && VG.vt_tcur.p_y <= VG.vt_brcur) {
					i = tsp->t_virt.s_y - VG.vt_yoffs;
					if ((val = *para) <= 0) {
						val = 1;
					}
					if (c == IL) {
						val = -val;
					}
					v_scroll(i - VG.vt_brcur * tsp->t_font.f_bsiz.s_y,
						 i - (VG.vt_tcur.p_y - 1) * tsp->t_font.f_bsiz.s_y - 1,
						 val * tsp->t_font.f_bsiz.s_y);
					VG.vt_tcur.p_x = 1;
				}
				break;

			case ECH:		/* erase character */

				/* ESC [ <Pn> X */

				if ((i = *para) <= 0) {
					i = 1;
				}
				val = (VG.vt_tcur.p_x - 1) * tsp->t_font.f_bsiz.s_x + VG.vt_xoffs;
				j = tsp->t_virt.s_y - VG.vt_tcur.p_y * tsp->t_font.f_bsiz.s_y - VG.vt_yoffs;
				v_clear(val, val + tsp->t_font.f_bsiz.s_x * i - 1,
					j, j + tsp->t_font.f_bsiz.s_y - 1);
				break;
			}
			break;

		case VTE_ICTL:		/* control sequence with intermediate character */

			switch (VG.vt_imed) {

			case '"':

				switch (c) {

				case DECSCL:	/* set compatibility level */

					/* ESC [ <Ps> ; <Ps> " p */

					if (*para == 61) {
						VG.vt_tfl2 &= ~(TD2_VT200 | TD2_8BIT);
					}
					else if (*para == 62) {
						if (npara < 2 || *(para + 1) == 0 || *(para + 1) == 2) {
							VG.vt_tfl2 |= TD2_VT200;
							VG.vt_tfl2 |= TD2_8BIT;
						}
						else if (*(para + 1) == 1) {
							VG.vt_tfl2 |= TD2_VT200;
							VG.vt_tfl2 &= ~TD2_8BIT;
						}
					}
					break;
				}
				break;
			}
			break;

		case VTE_QCTL:		/* control sequence with '?' modifier */

			switch (c) {

			case SM:		/* set mode */

				/* ESC [ ? <Ps> ; <Ps> ; .... ; <Ps> h */

				do {
					switch (*para++) {

					case DECCKM:

						VG.vt_tfl2 |= TD2_CAPPL;
						break;

					case DECOM:

						VG.vt_tflgs |= TD_ORIGIN;
						break;

					case DECAWM:

						VG.vt_tflgs |= TD_WRAP;
						break;

					case DECARM:	/* auto repeat on */

						kb_onaut(tsp);
						break;

					case DECTCEM:	/* cursor on (VT220) */

						v_scon();
						break;

					case TWCTYP:	/* underline cursor (Twist) */

						VG.vt_tflgs |= TD_CUNDER;
						break;

					case TWCBLNK:	/* blinking cursor (Twist) */

						v_onscbl();
						break;

					case TWCVIS:	/* cursor off (Twist) */

						v_scoff();
						break;
					}
				} while (--npara > 0);
				break;

			case RM:		/* reset mode */

				/* ESC [ ? <Ps> ; <Ps> ; .... ; <Ps> l */

				do {
					switch (*para++) {

					case DECCKM:

						VG.vt_tfl2 &= ~TD2_CAPPL;
						break;

					case DECOM:

						VG.vt_tflgs &= ~TD_ORIGIN;
						break;

					case DECAWM:

						VG.vt_tflgs &= ~TD_WRAP;
						break;

					case DECARM:	/* auto repeat off */

						kb_ofaut(tsp);
						break;

					case DECTCEM:	/* cursor off (VT220) */

						v_scoff();
						break;

					case TWCTYP:	/* reverse block cursor (Twist) */

						VG.vt_tflgs &= ~TD_CUNDER;
						break;

					case TWCBLNK:	/* non-blinking cursor (Twist) */

						v_offscbl();
						break;

					case TWCVIS:	/* cursor on (Twist) */

						v_scon();
						break;
					}
				} while (--npara > 0);
				break;

			case DSR:		/* device status report */

				/* ESC [ ? <Ps> ; <Ps> ; .... ; <Ps> n */

				do {
					cp = &repbuf[0];
					if (VG.vt_tfl2 & TD2_8BIT) {
						*cp++ = C_CSI;
					}
					else {
						*cp = C_ESC;
						*(cp + 1) = '[';
						cp += 2;
					}

					switch (*para++) {

					case R_RPS:	/* report printer status */

						*cp = '?';
						*(cp + 1) = '1';
						*(cp + 2) = '3';
						*(cp + 3) = DSR;
						cp += 4;
						break;

					case R_RUS:	/* report UDK status */

						*cp = '?';
						*(cp + 1) = '2';
						if (VG.vt_flags & VT_KYLOCK) {
							*(cp + 2) = '1';
						}
						else {
							*(cp + 2) = '0';
						}
						*(cp + 3) = DSR;
						cp += 4;
						break;
					}
					if (cp > &repbuf[2]) {
						vtsndrep(tsp, &repbuf[0], cp - &repbuf[0]);
					}
				} while (--npara > 0);
				break;
			}
			break;

		case VTE_PCTL:		/* private control sequence */

			switch (c) {

			case DRAWLINE:		/* draw line */

				/* ESC : <x> ; <y> ; <pattno> ; <colno> d */

				if (npara >= 2) {
					val = 0;
					if (npara > 2) {
						val = (unsigned int)(*(para + 2)) % MAXPATT;
					}
					i = 0;
					if (npara >= 4) {
						i = (unsigned int)(*(para + 3)) % CMAPSZ;
					}
					i = G_ccmtp->cm_tbl[i];
					vtfixmod(tsp, val, i, VG.vt_chopm, VG.vt_chcolm, PT_FIRST);
					v_line(VG.vt_gcur.p_x + VG.vt_gorig.p_x,
					       VG.vt_gcur.p_y + VG.vt_gorig.p_y,
					       *para + VG.vt_gorig.p_x,
					       *(para + 1) + VG.vt_gorig.p_y);
					VG.vt_gcur.p_x = *para;
					VG.vt_gcur.p_y = *(para + 1);
				}
				break;

			case INVLINE:		/* invert line */

				/* ESC : <x> ; <y> i */

				if (npara >= 2) {
					vtfixmod(tsp, 0, C_INV, WD_OEOR, WD_C1, PT_SET);
					v_line(VG.vt_gcur.p_x + VG.vt_gorig.p_x,
					       VG.vt_gcur.p_y + VG.vt_gorig.p_y,
					       *para + VG.vt_gorig.p_x,
					       *(para + 1) + VG.vt_gorig.p_y);
					VG.vt_gcur.p_x = *para;
					VG.vt_gcur.p_y = *(para + 1);
				}
				break;

			case MOVGRPHCUR:	/* move graphic cursor */

				/* ESC : <x> ; <y> m */

				if (npara >= 2) {
					VG.vt_gcur.p_x = *para;
					VG.vt_gcur.p_y = *(para + 1);
				}
				break;

			case FILLAREA:		/* fill area */

				/* ESC : <x> ; <y> ; <pattno> ; <colno> f */

				if (npara >= 2) {
					val = 0;
					if (npara >= 3) {
						val = (unsigned int)(*(para + 2)) % MAXPATT;
					}
					i = 0;
					if (npara >= 4) {
						i = (unsigned int)(*(para + 3)) % CMAPSZ;
					}
					i = G_ccmtp->cm_tbl[i];
					vtfixmod(tsp, val, i, VG.vt_chopm, VG.vt_chcolm, PT_WHOLE);
					val = VG.vt_gcur.p_x + VG.vt_gorig.p_x;
					i = VG.vt_gcur.p_y + VG.vt_gorig.p_y;
					if (VG.vt_tflgs & TD_PHASE) {

						/*
						 * Phased pattern mode.
						 */
						v_scpp(val % WD_XPSIZ, i % WD_YPSIZ);
					}
					v_fill(val, i, *para + VG.vt_gorig.p_x,
					       *(para + 1) + VG.vt_gorig.p_y);
					VG.vt_gcur.p_x = *para;
					VG.vt_gcur.p_y = *(para + 1);
				}
				break;

			case FILLCIRC:		/* fill circle */

				/* ESC : <xc> ; <yc> ; <rad> ; <pattno> ; <colno> c */

				if (npara >= 3) {
					val = 0;
					i = 0;
					if (npara >= 4) {
						val = (unsigned int)*(para + 3) % MAXPATT;
						if (npara >= 5) {
							i = (unsigned int)(*(para + 4)) % CMAPSZ;
						}
					}
					i = G_ccmtp->cm_tbl[i];
					vtfixmod(tsp, val, i, VG.vt_chopm, VG.vt_chcolm, PT_WHOLE);
					val = *para + VG.vt_gorig.p_x;
					i = *(para + 1) + VG.vt_gorig.p_y;
					if (VG.vt_tflgs & TD_PHASE) {

						/*
						 * Phased pattern mode.
						 */
						v_scpp(val % WD_XPSIZ, i % WD_YPSIZ);
					}
					v_fcirc(val, i, *(para + 2));
					VG.vt_gcur.p_x = *para;
					VG.vt_gcur.p_y = *(para + 1);
				}
				break;

			case PAINTAREA:		/* paint area */

				/* ESC : <x> ; <y> ; <pattno> ; <colno> ; <edge> F */

				if (npara >= 2) {
					val = 0;
					i = 0;
					if (npara >= 3) {
						val = (unsigned int)(*(para + 2)) % MAXPATT;
						if (npara >= 4) {
							i = (unsigned int)(*(para + 3)) % CMAPSZ;
						}
					}
					i = G_ccmtp->cm_tbl[i];
					vtfixmod(tsp, val, i, VG.vt_chopm, VG.vt_chcolm, PT_WHOLE);

					/*
					 * Temporary, set the background
					 * colour equal to the foreground
					 * colour (so we can paint on the
					 * background colour) if the window
					 * is not set to extended paint mode.
					 */
					if ((VG.vt_tflgs & TD_EPAINT) == 0) {
						v_sbcolr((col_t)i);
						j = 1;			/* edge colour mode */
						npara = tsp->t_bcol;	/* edge colour */
					}
					else {
						j = 0;
						if (VG.vt_tflgs & TD_EDGE) {
							j = 1;
						}
						if (npara >= 5) {
							npara = (unsigned int)(*(para + 4)) % CMAPSZ;
						}
						else {
							npara = 0;
						}
						npara = G_ccmtp->cm_tbl[npara];
					}
					val = *para + VG.vt_gorig.p_x;
					i = *(para + 1) + VG.vt_gorig.p_y;
					if (VG.vt_tflgs & TD_PHASE) {

						/*
						 * Phased pattern mode.
						 */
						v_scpp(val % WD_XPSIZ, i % WD_YPSIZ);
					}
					v_paint(val, i, npara, j);
					if ((VG.vt_tflgs & TD_EPAINT) == 0) {
						v_sbcolr(tsp->t_bcol);
					}
					VG.vt_gcur.p_x = *para;
					VG.vt_gcur.p_y = *(para + 1);
				}
				break;

			case CIRCARC:		/* draw circle or arc */

				/* ESC : <radius> ; <pattno> ; <colno> A */
				/* ESC : <xc> ; <yc> ; <xe> ; <ye> ; <pattno> ; <colno> A */

				if (npara >= 4) {
					val = 0;
					if (npara >= 5) {
						val = (unsigned int)(*(para + 4)) % MAXPATT;
					}
					i = 0;
					if (npara >= 6) {
						i = (unsigned int)(*(para + 5)) % CMAPSZ;
					}
					i = G_ccmtp->cm_tbl[i];
					vtfixmod(tsp, val, i, VG.vt_chopm, VG.vt_chcolm, PT_FIRST);
					i = 0;
					if (VG.vt_tflgs & TD_ADIR) {
						i = 1;
					}
					v_arc(*para + VG.vt_gorig.p_x,
					      *(para + 1) + VG.vt_gorig.p_y,
					      VG.vt_gcur.p_x + VG.vt_gorig.p_x,
					      VG.vt_gcur.p_y + VG.vt_gorig.p_y,
					      *(para + 2) + VG.vt_gorig.p_x,
					      *(para + 3) + VG.vt_gorig.p_y, i);
					VG.vt_gcur.p_x = *(para + 2);
					VG.vt_gcur.p_y = *(para + 3);
				}
				else if (npara >= 1) {

					/*
					 * Draw a circle instead.
					 */
					val = 0;
					if (npara >= 2) {
						val = (unsigned int)(*(para + 1)) % MAXPATT;
					}
					i = 0;
					if (npara >= 3) {
						i = (unsigned int)(*(para + 2)) % CMAPSZ;
					}
					i = G_ccmtp->cm_tbl[i];
					vtfixmod(tsp, val, i, VG.vt_chopm, VG.vt_chcolm, PT_FIRST);
					i = *para;
					if ((VG.vt_tflgs & TD_ADIR) == 0) {
						i = -i;
					}
					v_circ(VG.vt_gcur.p_x + VG.vt_gorig.p_x,
					       VG.vt_gcur.p_y + VG.vt_gorig.p_y, i);
				}
				break;

			case DRAWARC:		/* draw an arc of specified length */

				/* ESC : <xc> ; <yc> ; <len> ; <pattno> ; <colno> a */

				if (npara >= 3) {
					val = 0;
					if (npara >= 4) {
						val = (unsigned int)(*(para + 3)) % MAXPATT;
					}
					i = 0;
					if (npara >= 5) {
						i = (unsigned int)(*(para + 4)) % CMAPSZ;
					}
					i = G_ccmtp->cm_tbl[i];
					vtfixmod(tsp, val, i, VG.vt_chopm, VG.vt_chcolm, PT_FIRST);
					v_larc(*para + VG.vt_gorig.p_x,
					       *(para + 1) + VG.vt_gorig.p_y,
					       VG.vt_gcur.p_x + VG.vt_gorig.p_x,
					       VG.vt_gcur.p_y + VG.vt_gorig.p_y,
					       *(para + 2), &x, &y);
					VG.vt_gcur.p_x = x - VG.vt_gorig.p_x;
					VG.vt_gcur.p_y = y - VG.vt_gorig.p_y;
				}
				break;

			case INVARC:		/* draw inverted arc */

				/* ESC : <xc> ; <yc> ; <len> I */

				if (npara >= 3) {
					vtfixmod(tsp, 0, C_INV, WD_OEOR, WD_C1, PT_SET);
					v_larc(*para + VG.vt_gorig.p_x,
					       *(para + 1) + VG.vt_gorig.p_y,
					       VG.vt_gcur.p_x + VG.vt_gorig.p_x,
					       VG.vt_gcur.p_y + VG.vt_gorig.p_y,
					       *(para + 2), &x, &y);
					VG.vt_gcur.p_x = x - VG.vt_gorig.p_x;
					VG.vt_gcur.p_y = y - VG.vt_gorig.p_y;
				}
				break;

			case DRAWELLIP:		/* draw ellipse */

				/* ESC : <xr> ; <yr> ; <pattno> ; <colno> e */

				if (npara >= 2) {
					val = 0;
					i = 0;
					if (npara >= 3) {
						val = (unsigned int)*(para + 2) % MAXPATT;
						if (npara >= 4) {
							i = (unsigned int)(*(para + 3)) % CMAPSZ;
						}
					}
					i = G_ccmtp->cm_tbl[i];
					vtfixmod(tsp, val, i, VG.vt_chopm, VG.vt_chcolm, PT_FIRST);
					i = *para;
					if ((VG.vt_tflgs & TD_ADIR) == 0) {
						i = -i;
					}
					v_ellip(VG.vt_gorig.p_x + VG.vt_gcur.p_x,
						VG.vt_gorig.p_y + VG.vt_gcur.p_y,
						*para * *para, *(para + 1) * *(para + 1), i);
				}
				break;

			case DRAWPOINT:		/* draw point */

				/* ESC : <x> ; <y> ; <op> ; <colno> p */

				while (npara < 4) {
					*(para + npara++) = 0;
				}
				if (*(para + 2) == 0) {
					val = VG.vt_chopm;	/* operation mode */
					i = G_ccmtp->cm_tbl[(unsigned int)*(para + 3)%CMAPSZ];
				}
				else if (*(para + 2) == 1) {
					val = VG.vt_chopm;	/* operation mode */
					i = tsp->t_bcol;	/* colour */
				}
				else if (*(para + 2) == 2) {
					val = WD_OEOR;	/* operation mode */
					i = C_INV;		/* colour */
				}
				else {
					if (*(para + 2) == 10) {	/* read pixel */
						repbuf[0] = C_ESC;
						repbuf[1] = ':';
						cp = itoa(*para, &repbuf[2]);
						*cp = ';';
						cp = itoa(*(para + 1), cp + 1);
						*cp = ';';
						*(cp + 1) = '1';
						*(cp + 2) = '1';
						cp += 3;
						if (v_getdot(*para + VG.vt_gorig.p_x,
						    *(para + 1) + VG.vt_gorig.p_y, &colval) == DRW_OK) {
							*cp = ';';
							cp = itoa((int)colval, cp + 1);
						}
						*cp = DRAWPOINT;
						vtsndrep(tsp, &repbuf[0], cp - &repbuf[0] + 1);
					}
					break;
				}
				vtfixmod(tsp, 0, i, val, WD_C1, PT_SET);
				v_dot(*para + VG.vt_gorig.p_x, *(para + 1) + VG.vt_gorig.p_y);
				VG.vt_gcur.p_x = *para;
				VG.vt_gcur.p_y = *(para + 1);
				break;

			case DEFPATT:		/* define pattern */

				/* ESC : <pattno> ; <hmsk> ; <vmsk> ; <shft> ; <op> R */

				if (npara >= 5 && (val = ((unsigned int)(*para) % MAXPATT)) > 0) {
					vtmkpatt(*(para + 1), *(para + 2), *(para + 3), *(para + 4),
						 &VG.vt_patt[16*val]);
					VG.vt_curpatt = PT_NOT;
				}
				break;

			case SETCLIPP:		/* set clipping region */

				/* ESC : <x> ; <y> ; <xs> ; <ys> L */

				while (npara < 4) {
					*(para + npara++) = 0;
				}
				v_scarea(*para, *(para + 1), *(para + 2), *(para + 3));
				break;

			case HAIRCROSS:		/* enable or disable haircross */

				/* ESC : <x> ; <y> ; <xs> ; <ys> X */

				while (npara < 4) {
					*(para + npara++) = 0;
				}
				i = OFF;
				if (G_state == ST_TERM) {
					if (*(para + 2) != 0 && *(para + 3) != 0) {
						i = ON;
					}
					else {
						vtedraw(tsp);
						v_mpdisble();
						vtpdraw(tsp);
					}
				}
				v_hcross(*para, *(para + 1), *(para + 2), *(para + 3));
				if (i != OFF) {
					vtedraw(tsp);
					v_mpenble();
					vtpdraw(tsp);
				}
				break;

			case DSR_PRIV:		/* private device status report */

				/* ESC : <sel> n */

				do {
					switch (*para++) {

					case 1:		/* report graphic cursor */

						cp = &repbuf[0];
						*cp = C_ESC;
						*(cp + 1) = ':';
						cp = itoa(VG.vt_gcur.p_x, cp + 2);
						*cp = ';';
						cp = itoa(VG.vt_gcur.p_y, cp + 1);
						*cp = CPR_PRIV;
						vtsndrep(tsp, &repbuf[0], cp - &repbuf[0] + 1);
						break;

					case 2:		/* report mouse position (immediately) */

						if (v_wtol(tsp->t_wn) == 0) {
							repmous(tsp);
						}
						else {
							VG.vt_flags |= VT_MREP;
						}
						break;

					case 3:		/* report window size and current font */

						cp = &repbuf[0];
						*cp = C_ESC;
						*(cp + 1) = ':';
						cp = itoa(tsp->t_virt.s_x, cp + 2);
						*cp = ';';
						cp = itoa(tsp->t_virt.s_y, cp + 1);
						*cp = ';';
						cp = itoa(tsp->t_font.f_bsiz.s_x, cp + 1);
						*cp = ';';
						cp = itoa(tsp->t_font.f_bsiz.s_y, cp + 1);
						*cp = ';';
						cp = itoa(tsp->t_font.f_base, cp + 1);
						*cp = ';';
						cp = itoa(tsp->t_font.f_font, cp + 1);
						*cp = REPSFS;
						vtsndrep(tsp, &repbuf[0], cp - &repbuf[0] + 1);
						break;

					case 4:		/* report haircross area */

						v_ghcross(&x, &y, &w, &h);
						cp = &repbuf[0];
						*cp = C_ESC;
						*(cp + 1) = ':';
						cp = itoa(x, cp + 2);
						*cp = ';';
						cp = itoa(y, cp + 1);
						*cp = ';';
						cp = itoa(w, cp + 1);
						*cp = ';';
						cp = itoa(h, cp + 1);
						*cp = REPHCROSS;
						vtsndrep(tsp, &repbuf[0], cp - &repbuf[0] + 1);
						break;
					}
				} while (--npara > 0);
				break;

			case PTG:	/* put text cursor at graphic cursor */

				/* ESC : <sel> H */

				if (tsp->t_stat & TXTSAV) {
					break;	/* ignore if text window */
				}
				do {
					i = VG.vt_gcur.p_x + VG.vt_gorig.p_x;
					val = tsp->t_virt.s_x - tsp->t_font.f_bsiz.s_x;
					if (i > val) {
						i = val;
					}
					j = tsp->t_virt.s_y - 1 - VG.vt_gcur.p_y -
					    VG.vt_gorig.p_y;

					switch (*para++) {

					case 0:		/* upper left corner */
						break;

					case 1:		/* lower left corner */
						j -= tsp->t_font.f_bsiz.s_y - 1;
						break;

					case 2:		/* left side of base line */
						j -= tsp->t_font.f_bsiz.s_y -
						     1 - tsp->t_font.f_base;
						break;

					default:
						goto illpara;	/* illegal parameter */
					}
					if (j < 0) {
						j = 0;
					}
					val = tsp->t_virt.s_y - tsp->t_font.f_bsiz.s_y;
					if (j > val) {
						j = val;
					}
					VG.vt_xoffs = i % tsp->t_font.f_bsiz.s_x;
					VG.vt_yoffs = j % tsp->t_font.f_bsiz.s_y;
					VG.vt_tcur.p_x = (i - VG.vt_xoffs) / tsp->t_font.f_bsiz.s_x + 1;
					VG.vt_tcur.p_y = (j - VG.vt_yoffs) / tsp->t_font.f_bsiz.s_y + 1;
					if ((VG.vt_rcur = (tsp->t_virt.s_x -
					    VG.vt_xoffs) / tsp->t_font.f_bsiz.s_x) <= 0) {
						VG.vt_rcur = 1;
					}
					if ((VG.vt_bcur = (tsp->t_virt.s_y -
					    VG.vt_yoffs) / tsp->t_font.f_bsiz.s_y) < 2) {
						VG.vt_bcur = 2;
					}
					if (VG.vt_brcur > VG.vt_bcur) {
						VG.vt_brcur = VG.vt_bcur;
					}
					if (VG.vt_urcur >= VG.vt_brcur) {
						if ((VG.vt_urcur = VG.vt_brcur - 1) <= 0) {
							VG.vt_urcur = 1;
							VG.vt_brcur = 2;
						}
					}
illpara:				;
				} while (--npara > 0);
				break;

			case MCNTRL:		/* mouse control */

				/* ESC : <sel> M */

				do {
					switch (*para++) {

					case 0:		/* abort mouse report */

						VG.vt_flags &= ~(VT_MREP | VT_MBREP);
						break;

					case 7:		/* report when mouse change */
						VG.vt_flags |= VT_MREP;
						if (v_wtol(tsp->t_wn) == 0 && (VG.vt_flags & VT_MCHNG)) {
							repmous(tsp);
						}
						break;

					case 8:		/* report when button change */
						VG.vt_flags |= VT_MBREP;
						if (v_wtol(tsp->t_wn) == 0 && (VG.vt_flags & VT_MBCHNG)) {
							repmous(tsp);
						}
						break;
					}
				} while (--npara > 0);
				break;

			case GRORG:		/* set graphic origin */

				/* ESC : <x> ; <y> O */

				if (npara >= 2 && *para < tsp->t_virt.s_x && *(para + 1) < tsp->t_virt.s_y) {
					VG.vt_gorig.p_x = *para;
					VG.vt_gorig.p_y = *(para + 1);
					VG.vt_gcur.p_x = 0;
					VG.vt_gcur.p_y = 0;
				}
				break;

			case CLRALL:		/* clear all */

				/* ESC : J */

				VG.vt_tcur.p_x = VG.vt_tcur.p_y = VG.vt_urcur = 1;
				VG.vt_xoffs = 0;
				VG.vt_yoffs = 0;
				VG.vt_gcur.p_x = 0;
				VG.vt_gcur.p_y = 0;
				VG.vt_gorig.p_x = 0;
				VG.vt_gorig.p_y = 0;

				/*
				 * Recalculate the size of the virtual screen
				 * in units of font boxes.
				 */
				if ((VG.vt_rcur = tsp->t_virt.s_x / tsp->t_font.f_bsiz.s_x) <= 0) {
					VG.vt_rcur = 1;
				}
				if (VG.vt_rcur > MAXCOLS) {
					VG.vt_rcur = MAXCOLS;
				}
				if ((VG.vt_bcur = tsp->t_virt.s_y / tsp->t_font.f_bsiz.s_y) < 2) {
					VG.vt_bcur = 2;
				}
				VG.vt_brcur = VG.vt_bcur;

				/*
				 * Clear the whole virtual screen.
				 */
				v_clrall();
				break;

			case SM_PRIV:		/* private set mode */

				/* ESC : <n> h */

				do {
					switch (*para++) {
					case PHASEMOD:		/* phased pattern mode */
						VG.vt_tflgs |= TD_PHASE;
						break;

					case OSTRIKE:		/* character overstrike mode */
						VG.vt_tflgs |= TD_OSTRIK;
						break;

					case GRCOLMOD:		/* graphic overstrike mode */
						VG.vt_chcolm = WD_C1;
						break;

					case PAINTMOD:		/* extended paint mode */
						VG.vt_tflgs |= TD_EPAINT;
						break;

					case EDGEMOD:		/* all but edge colour */
						VG.vt_tflgs |= TD_EDGE;
						break;

					case ARCDIR:		/* counter-clockwise */
						VG.vt_tflgs |= TD_ADIR;
						break;

					case MPVIS:		/* make mouse pointer visible */
						v_onmp();
						break;
					}
				} while (--npara > 0);
				break;

			case RM_PRIV:		/* private reset mode */

				/* ESC : <n> l */

				do {
					switch (*para++) {
					case PHASEMOD:		/* non-phased pattern mode */
						VG.vt_tflgs &= ~TD_PHASE;
						v_scpp(0, 0);
						break;

					case OSTRIKE:		/* character replace mode */
						VG.vt_tflgs &= ~TD_OSTRIK;
						break;

					case GRCOLMOD:		/* graphic replace mode */
						VG.vt_chcolm = WD_C01;
						break;

					case PAINTMOD:		/* not extended paint mode */
						VG.vt_tflgs &= ~TD_EPAINT;
						break;

					case EDGEMOD:		/* edge colour */
						VG.vt_tflgs &= ~TD_EDGE;
						break;

					case ARCDIR:		/* clockwise */
						VG.vt_tflgs &= ~TD_ADIR;
						break;

					case MPVIS:		/* make mouse pointer invisible */
						v_offmp();
						break;
					}
				} while (--npara > 0);
				break;

			case CHRCOL:	/* set character background and foreground colours */

				/* ESC : <bcol> ; <fcol> b */

				if (npara >= 2) {
					VG.vt_cbcol = G_ccmtp->cm_tbl[(unsigned int)*para%CMAPSZ];
					VG.vt_cfcol = G_ccmtp->cm_tbl[(unsigned int)*(para+1)%CMAPSZ];
					vtsymcol(tsp);
				}
				break;

			case WINCOL:	/* set window background and foreground colour */

				/* ESC : <bcol> ; <fcol> B */

				if (npara >= 2) {
					val = G_ccmtp->cm_tbl[(unsigned int)*para%CMAPSZ];
					i = G_ccmtp->cm_tbl[(unsigned int)*(para + 1)%CMAPSZ];
					v_scolrs(val, i);
					tsp->t_bcol = val;
					tsp->t_fcol = i;
				}
				break;

			case GOPMODE:	/* set graphic operation mode */

				/* ESC : <gopm> o */

				do {
					switch (*para++) {

					case 0:		/* replace mode */
						VG.vt_chopm = WD_ORPL;
						break;

					case 1:		/* OR mode */
						VG.vt_chopm = WD_OOR;
						break;

					case 2:		/* AND mode */
						VG.vt_chopm = WD_OAND;
						break;

					case 3:		/* XOR mode */
						VG.vt_chopm = WD_OEOR;
						break;
					}
				} while (--npara > 0);
				break;

			case PALETTE:		/* modify the palette */

				/* ESC : <index> ; <red> ; <grn> ; <blu> T */

				if (npara >= 4) {
					ts_paltab(tsp, G_ccmtp->cm_tbl[(unsigned int)*para%CMAPSZ],
						  *(para + 1), *(para + 2), *(para + 3));
				}
				break;

			case SETPAR:		/* set various parameters */

				/* ESC : <sel> ; <par> ; ... Z */

				switch (*para) {

				case 0:		/* set bold graphic rendition colours */
					i = 0;
					j = 0;
					if (npara >= 2) {
						i = (unsigned int)(*(para + 1)) % CMAPSZ;
						if (npara >= 3) {
							j = (unsigned int)(*(para + 2)) % CMAPSZ;
						}
					}
					VG.vt_bbcol = G_ccmtp->cm_tbl[i];
					VG.vt_bfcol = G_ccmtp->cm_tbl[j];
					vtsymcol(tsp);
					break;

				case 1:		/* position mouse pointer */
					i = 0;
					j = 0;
					if (npara >= 2) {
						i = *(para + 1);
						if (npara >= 3) {
							j = *(para + 2);
						}
					}
					ts_mvmous(tsp, i, j);
					break;
				case 2:		/* set bitplane mask */
					i = 0;
					if (npara >= 2) {
						i = *(para + 1);
					}
					v_bplanes(i);
					break;
				}
				break;

			case CHFGEN:		/* change font generator */

				/* ESC : <fno> G */

				vtnwfont(tsp, ts_mapfont(tsp, *para));
				break;
			}
			break;
		}
		break;

	case VTE_SESC:		/* escape sequence */
	case VTE_SCS:		/* select character set */

		while (--len >= 0) {
			c = *str & cmask;

			if (ENDESCSEQ(c)) {
				break;
			}
			else if (c == C_ESC) {
				str++;
				VG.vt_esc = VTE_NO;
				goto restart;	/* start a new sequence */
			}
			else if (c == C_CSI || c == C_DCS) {
				len++;
				VG.vt_esc = VTE_NO;
				goto restart;
			}
			else if (c == C_CAN || c == C_SUB) {

				/*
				 * Abort the escape sequence.
				 */
				VG.vt_esc = VTE_NO;
				return(str + 1);
			}
			else if (c < ' ') {	/* execute control character */
				val = VG.vt_esc;
				VG.vt_esc = VTE_NO;
				vt100_out(tsp, str, 1);
				VG.vt_esc = val;
			}
			str++;		/* next character */
		}

		if (len < 0) {
			return(str);		/* escape sequence not complete */
		}
		str++;		/* point beyond last processed character */

		switch (VG.vt_esc) {

		case VTE_SCS:		/* select character set */

			break;

		case VTE_SESC:		/* escape sequence */

			ctlseq(tsp, c);
			break;
		}
		break;
	}

	VG.vt_esc = VTE_NO;		/* clear escape flag */

	/*
	 * Check if a new escape sequence is following immediately and in such
	 * case, process it immediately.
	 */
	if (len > 0) {
		if ((c = *str & cmask) == C_ESC) {
			str++;
			len--;
			goto restart;
		}
		if (c == C_CSI || c == C_DCS) {
			goto restart;
		}
	}

	return(str);
}	/* end of eschand() */

#undef VG

#undef INTERMED()
#undef ENDESCSEQ()
#undef ENDCTLSEQ()



/*
 * This function is used to perform the desired action when an escape sequence
 * or a C1 character has been encountered.
 */

#define		VG	tsp->t_t.t_vt		/* VG100 status structure */

static
ctlseq(tsp, c)
Register struct	wtermin	*tsp;	/* pointer to window terminal status */
Register	int	c;	/* code indicating the control to perform */
{
	switch (c) {

	case C_NEL:
	case NEL:	/* next line */

		/* NEL or ESC E */

	case C_IND:
	case IND:	/* index */

		/* IND or ESC D */

		if (VG.vt_tcur.p_y == VG.vt_brcur) {

			/*
			 * Scroll 1 line.
			 */
			vtnscrll(tsp, 1);
		}
		else if (VG.vt_tcur.p_y < VG.vt_bcur) {
			VG.vt_tcur.p_y++;	/* move cursor down */
		}
		if (c == NEL || c == C_NEL) {		/* if next line */
			VG.vt_tcur.p_x = 1;	/* carriage return */
		}
		break;

	case C_RI:
	case RI:	/* reverse index */

		/* RI or ESC M */

		if (VG.vt_tcur.p_y == VG.vt_urcur) {

			/*
			 * Scroll 1 line (reversed).
			 */
			vtrscrll(tsp, 1);
		}
		else if (VG.vt_tcur.p_y > 1) {
			VG.vt_tcur.p_y--;	/* move cursor up */
		}
		break;

	case C_HTS:
	case HTS:	/* horizontal tabulation set */

		/* HTS or ESC H */

		c = VG.vt_tcur.p_x - 1;
		VG.vt_tstop[(unsigned int)c/TP_PER_EL] |= 1 << ((unsigned int)c % TP_PER_EL);
		break;

	case DECKPAM:	/* set keypad application mode */

		/* ESC = */

		VG.vt_tfl2 |= TD2_KAPPL;
		break;

	case DECKPNM:	/* set keypad numeric mode */

		/* ESC > */

		VG.vt_tfl2 &= ~TD2_KAPPL;
		break;

	case SC:	/* save cursor */

		/* ESC 7 */

		VG.vt_pshc.pc_tcur.p_x = VG.vt_tcur.p_x;
		VG.vt_pshc.pc_tcur.p_y = VG.vt_tcur.p_y;
		VG.vt_pshc.pc_gcur.p_x = VG.vt_gcur.p_x;
		VG.vt_pshc.pc_gcur.p_y = VG.vt_gcur.p_y;
		VG.vt_pshc.pc_gorig.p_x = VG.vt_gorig.p_x;
		VG.vt_pshc.pc_gorig.p_y = VG.vt_gorig.p_y;
		VG.vt_pshc.pc_xoffs = VG.vt_xoffs;
		VG.vt_pshc.pc_yoffs = VG.vt_yoffs;
		VG.vt_pshc.pc_rcur = VG.vt_rcur;
		VG.vt_pshc.pc_bcur = VG.vt_bcur;
		VG.vt_pshc.pc_urcur = VG.vt_urcur;
		VG.vt_pshc.pc_brcur = VG.vt_brcur;
		VG.vt_pshc.pc_tflgs = VG.vt_tflgs;
		VG.vt_pshc.pc_font = tsp->t_font.f_font;
		VG.vt_pshc.pc_bcol = tsp->t_bcol;
		VG.vt_pshc.pc_fcol = tsp->t_fcol;
		VG.vt_pshc.pc_cbcol = VG.vt_cbcol;
		VG.vt_pshc.pc_cfcol = VG.vt_cfcol;
		VG.vt_pshc.pc_bbcol = VG.vt_bbcol;
		VG.vt_pshc.pc_bfcol = VG.vt_bfcol;
		VG.vt_pshc.pc_chopm = VG.vt_chopm;
		VG.vt_pshc.pc_chcolm = VG.vt_chcolm;
		VG.vt_flags |= VT_CURSAV;		/* set cursor saved flag */
		break;

	case RC:	/* restore cursor */

		/* ESC 8 */

		if (VG.vt_flags & VT_CURSAV) {
			if (VG.vt_pshc.pc_font != tsp->t_font.f_font) {
				if (vtsufont(tsp, VG.vt_pshc.pc_font, YES) != OK) {

					/*
					 * Cannot load font, ignore escape
					 * sequence.
					 */
					break;
				}
				v_sgchange(((struct ichrgen *)m_find(MR_FONT, VG.vt_pshc.pc_font))->ic_cgn);
			}
			tsp->t_bcol = VG.vt_pshc.pc_bcol;
			tsp->t_fcol = VG.vt_pshc.pc_fcol;
			VG.vt_cbcol = VG.vt_pshc.pc_cbcol;
			VG.vt_cfcol = VG.vt_pshc.pc_cfcol;
			VG.vt_bbcol = VG.vt_pshc.pc_bbcol;
			VG.vt_bfcol = VG.vt_pshc.pc_bfcol;
			v_scolrs(tsp->t_bcol, tsp->t_fcol);
			if (VG.vt_pshc.pc_tflgs & TD_USCORE) {
				v_ulon();
			}
			else {
				v_uloff();
			}
			VG.vt_tcur.p_x = VG.vt_pshc.pc_tcur.p_x;
			VG.vt_tcur.p_y = VG.vt_pshc.pc_tcur.p_y;
			VG.vt_gcur.p_x = VG.vt_pshc.pc_gcur.p_x;
			VG.vt_gcur.p_y = VG.vt_pshc.pc_gcur.p_y;
			VG.vt_gorig.p_x = VG.vt_pshc.pc_gorig.p_x;
			VG.vt_gorig.p_y = VG.vt_pshc.pc_gorig.p_y;
			VG.vt_xoffs = VG.vt_pshc.pc_xoffs;
			VG.vt_yoffs = VG.vt_pshc.pc_yoffs;
			VG.vt_rcur = VG.vt_pshc.pc_rcur;
			VG.vt_bcur = VG.vt_pshc.pc_bcur;
			VG.vt_urcur = VG.vt_pshc.pc_urcur;
			VG.vt_brcur = VG.vt_pshc.pc_brcur;
			VG.vt_chopm = VG.vt_pshc.pc_chopm;
			VG.vt_chcolm = VG.vt_pshc.pc_chcolm;
			VG.vt_tflgs &= ~(TD_REVERSE | TD_USCORE | TD_BLINK | TD_BOLD);
			VG.vt_tflgs |= VG.vt_pshc.pc_tflgs & (TD_REVERSE | TD_USCORE | TD_BLINK | TD_BOLD);
			vtsymcol(tsp);
		}
		else {				/* cursor home */
			VG.vt_tcur.p_x = 1;
			if (VG.vt_tflgs & TD_ORIGIN) {
				VG.vt_tcur.p_y = VG.vt_urcur;
			}
			else {
				VG.vt_tcur.p_y = 1;
			}
			VG.vt_gcur.p_x = 0;
			VG.vt_gcur.p_y = 0;
			VG.vt_gorig.p_x = 0;
			VG.vt_gorig.p_y = 0;
		}
		break;

	case RIS:	/* reset to initial state */

		/* ESC c */

		vtreset(tsp);
		break;

	case C_ST:
	case ST:	/* string terminator */

		/* ST or ESC \ */

		switch (VG.vt_dcs) {

		case DCS_UDK:	/* defining keys */
			if (VG.vt_udk.udk_flg != UDK_0HEX || vtsavudk(tsp) != OK) {
				VG.vt_flags |= VT_KYLOCK;
			}
			m_free(MR_UDKTMP, tsp->t_wn);
			break;

		case DCS_CMOD:	/* coordinate mode */
			vtcmend(tsp);
			break;
		}
		VG.vt_dcs = DCS_NO;
		break;
	}

	return;
}	/* end of ctlseq() */

#undef VG



/*
 * Report the mouse position.
 */

#define		VG	tsp->t_t.t_vt		/* VG100 status structure */

static
repmous(tsp)
Register struct	wtermin	*tsp;		/* pointer to window terminal status */
{
	Register char	*cp;
	int		x;		/* to get x mouse position */
	int		y;		/* to get y mouse position */
	char		repbuf[22];	/* report buffer */
	char		*itoa();

	/*
	 * Get the position of the mouse.
	 */
	v_gmouse(&x, &y);

	cp = &repbuf[0];
	*cp = C_ESC;
	*(cp + 1) = ':';
	cp = itoa(x, cp + 2);
	*cp = ';';
	cp = itoa(y, cp + 1);
	*cp++ = ';';

	/*
	 * The status of the left mouse button.
	 */
	*cp = '0';
	if (G_mstat.ms_but & MS_LPRESS) {
		*cp |= 1;
	}
	if (G_mstat.ms_but & MS_MPRESS) {
		*cp |= 2;
	}
	*(cp + 1) = MPR;
	vtsndrep(tsp, &repbuf[0], cp - &repbuf[0] + 2);
	VG.vt_flags &= ~(VT_MCHNG | VT_MBCHNG | VT_MREP | VT_MBREP);

	return;
}	/* end of repmous() */

#undef VG
