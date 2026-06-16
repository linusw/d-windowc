/* tek4105ansi.c */

/*
 * This file contains routines to handle the output of characters and take
 * care of control characters and escape sequences when the Tektronix 4105
 * emulator is in ANSI or EDIT mode.
 */

/* 1986-12-09, Peter Andersson, Dataindustrier DIAB AB */

/*
 * Functions in this file:
 *	tekansi()
 *	tekescansi()
 */

#include	"../h/terminal.h"
#include	<wdi.h>
#include	<wdidraw.h>
#include	<grphcard.h>
#include	<sys/types.h>
#ifdef PICTINT
#include	<sys/dir.h>
#endif PICTINT
#include	<sys/termio.h>
#include	"../h/tektronix.h"
#include	"../h/defs.h"
#include	"../h/termtypes.h"
#include	"../h/structs.h"

#ifdef NOREGS
#define	Register /* */
#else
#define	Register register
#endif NOREGS



/*
 * Output printable characters, control characters, and escape sequences to a
 * window.
 * This is a combination of a Tektronix 4105 in ANSI mode and the UNIX TTY
 * device driver.
 */

#define		TK	tsp->t_t.t_tk		/* Tektronix 4105 terminal status structure */

unsigned char *
tekansi(tsp, cp, len)
Register struct	  wtermin *tsp;		/* pointer to window terminal status */
Register unsigned char	  *cp;		/* string to output */
Register	  int	  len;		/* # of chars in cp */
{
	Register unsigned char	*cp2;	/* cp save */
	Register	  byte	*tabp;	/* to find next tab stop */
	Register unsigned char	c;	/* character code */
	Register	  int	tmp;	/* temporary */
	Register	  byte	tmask;	/* to mask out tab stop marks */
	Register	  int	sflg;	/* scroll before output chars flag */
	unsigned	  char	*tekescansi();

	/*
	 * If an escape sequence is pending, complete it.
	 */
	if (TK.tk_a.tk_aesc != TKE_NO) {
		len -= (cp2 = tekescansi(tsp, cp, len)) - cp;
		if (TK.tk_tmod == TKM_TEK) {
			return(cp2);
		}
		cp = cp2;
	}

	/*
	 * Now process the rest of the characters.
	 */
	while (len > 0) {
		tmp = TK.tk_dacols - TK.tk_dcur.p_x;
		sflg = NO;
		if (tmp == 1 && (TK.tk_stat & TS_ELIN)) {

			/*
			 * We must scroll before output next character.
			 */
			tmp = TK.tk_dacols;
			sflg = YES;
		}
		cp2 = cp;		/* save start of string */

		/*
		 * Determine how many characters we shall output in one run.
		 */
		while (len > 0 && tmp > 0 && (*cp &= CMASK) >= TK.tk_minc && c <= TK.tk_maxc) {
			cp++;
			len--;
			tmp--;
		}
		if ((tmp = cp - cp2) > 0) {
			if (sflg != NO) {

				/*
				 * We must move to the next row.
				 */
				TK.tk_dcur.p_x = 0;
				TK.tk_dcur.p_y++;
				tekckscroll(tsp);
			}

			/*
			 * Write the text in the window and update the alpha
			 * cursor position.
			 */
			tekdatxt(tsp, cp2, tmp);
			TK.tk_dcur.p_x += tmp;
			if (TK.tk_dcur.p_x >= TK.tk_dacols) {
				TK.tk_dcur.p_x = TK.tk_dacols - 1;
				TK.tk_stat |= TS_ELIN;
			}
			else {
				TK.tk_stat &= ~TS_ELIN;
			}
		}

		/*
		 * If characters left and the next character is a control
		 * character, process it.
		 */
		if (len > 0 && ((c = *cp & CMASK) < TK.tk_minc || c > TK.tk_maxc)) {
			cp++;
			len--;

			/*
			 * Process the control character.
			 */
			if (TK.tk_stat & TS_LOCAL) {
				sflg = 0;
			}
			else {
				sflg = tsp->t_ttyd.t_oflag;
				if ((sflg & OPOST) == 0) {
					sflg = 0;
				}
				else if (c == '\r' && (sflg & OCRNL)) {
					c = '\n';
					sflg = 0;
				}
			}

			switch (c) {

			case CC_FF:		/* form feed */

				break;

			case CC_LF:		/* newline */
			case CC_VT:		/* vertical tab */

				TK.tk_dcur.p_y++;
				if (c == CC_LF && (sflg & ONLCR)) {
					TK.tk_dcur.p_x = 0;
				}
				tekckscroll(tsp);
				break;

			case CC_CR:		/* carriage return */

				TK.tk_dcur.p_x = 0;
				break;

			case CC_BS:		/* backspace */

				if (TK.tk_dcur.p_x > 0) {
					TK.tk_dcur.p_x--;	/* back cursor */
				}
				break;

			case CC_HT:		/* tab */

				if ((sflg & TABDLY) == TAB3) {

					/*
					 * Write spaces so the cursor moves to
					 * the next position which is a
					 * multiple of 8.
					 */
					tmp = TK.tk_dcur.p_x / 8 + 1;

					/*
					 * The string contains 8 spaces!
					 */
					tekansi(tsp, (unsigned char *)"        ", 8 * tmp - TK.tk_dcur.p_x);
				}
				else {
					tmp = TK.tk_dcur.p_x;
					tabp = &TK.tk_tstop[(unsigned int)tmp/TP_PER_EL];
					tmask = 1 << ((unsigned int)tmp % TP_PER_EL);
					while (++tmp < TK.tk_dacols) {
						if ((tmask <<= 1) == 0) {
							tmask = 1;
							tabp++;
						}
						if (*tabp & tmask) {
							tmp++;
							break;	/* found tab stop */
						}
					}
					TK.tk_dcur.p_x = tmp - 1;
				}
				break;

			case CC_BEL:		/* bell */

				kb_bell(tsp);
				break;

			case CC_ESC:		/* escape sequence */

				len -= (cp2 = tekescansi(tsp, cp, len)) - cp;
				if (TK.tk_tmod == TKM_TEK) {
					return(cp2);
				}
				cp = cp2;
				break;

			case CC_SI:		/* shift in */

				break;

			case CC_SO:		/* shift out */

				break;
			}
		}

	}

	return(cp);
}	/* end of tekansi() */

#undef TK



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

#define		TK	tsp->t_t.t_tk		/* Tektronix 4105 terminal status structure */

static unsigned char *
tekescansi(tsp, cp, len)
Register struct	  wtermin *tsp;	/* pointer to window terminal status */
Register unsigned char	  *cp;	/* string containing the sequence or a part of it */
int			  len;	/* length of cp */
{
	Register	  pix_d	*para;		/* pointer to escape parameters */
	Register	  int	npara;		/* # of escape parameters */
	Register	  int	tmp;		/* temporary */
	Register unsigned char	c;		/* a character in cp */

	/*
	 * Scan the string, while extracting possible parameters, to check for
	 * a closed escape sequence within the given length. If not a closed
	 * sequence, the escape sequence will be taken care of later.
	 * Control characters embedded in the sequence are taken care of
	 * immediately.
	 */
restart:		/* jump back here if an escape is encountered */
	if (TK.tk_a.tk_aesc == TKE_NO) {	/* if start new sequence */
		TK.tk_a.tk_aesc = TKE_ESC;
		TK.tk_a.tk_npar = 0;
		TK.tk_p.tk_par[0] = 0;
	}
	if (len <= 0) {
		return(cp);	/* complete later */
	}

	/*
	 * If the type of escape sequence is not determined yet, do that.
	 */
	if (TK.tk_a.tk_aesc == TKE_ESC) {
		c = *cp++ & CMASK;
		len--;

		switch (c) {

		case '[':		/* control escape sequence */
			TK.tk_a.tk_aesc = TKE_CSI;
			break;

		case '(':		/* select character set (G0) */
			TK.tk_a.tk_aesc = TKE_0SCS;
			break;

		case ')':		/* select character set (G1) */
			TK.tk_a.tk_aesc = TKE_1SCS;
			break;

		case '#':
			TK.tk_a.tk_aesc = TKE_NUM;
			break;

		case '%':
			TK.tk_a.tk_aesc = TKE_PROC;
			break;

		case CC_ESC:		/* start a new escape sequence */
			goto restart;

		case CC_CAN:
		case CC_SUB:		/* abort the escape sequence */
			TK.tk_a.tk_aesc = TKE_NO;
			return(cp);

		default:
			if (c < ' ') {	/* control character, execute immediately */
				TK.tk_a.tk_aesc = TKE_NO;	/* not escape mode */
				tekansi(tsp, cp - 1, 1);
				goto restart;			/* start over */
			}
			else {		/* it is an esacpe sequence without parameters */
				TK.tk_a.tk_aesc = TKE_SESC;
				cp--;		/* compensate */
				len++;
			}

			break;

		}
	}
	for ( ; ; ) {
		if (len <= 0) {
			return(cp);
		}
		c = *cp & CMASK;
		if (c == CC_ESC) {
			cp++;
			len--;
			TK.tk_a.tk_aesc = TKE_NO;
			goto restart;
		}
		else if (c == CC_CAN || c == CC_SUB) {
			TK.tk_a.tk_aesc = TKE_NO;
			return(cp + 1);
		}
		else if (c < ' ') {
			tmp = TK.tk_a.tk_aesc;
			TK.tk_a.tk_aesc = TKE_NO;
			tekansi(tsp, cp, 1);
			TK.tk_a.tk_aesc = tmp;
		}
		else {
			break;
		}
		cp++;
		len--;
	}
	if (TK.tk_a.tk_aesc == TKE_CSI) {

		/*
		 * Control sequence.
		 */
		if (c == '?') {
			TK.tk_a.tk_aesc = TKE_QCTL;
			cp++;
			len--;
		}
		else if (c == '<') {
			TK.tk_a.tk_aesc = TKE_LCTL;
			cp++;
			len--;
		}
		else if (c == '=') {
			TK.tk_a.tk_aesc = TKE_ECTL;
			cp++;
			len--;
		}
		else if (c == '>') {
			TK.tk_a.tk_aesc = TKE_GCTL;
			cp++;
			len--;
		}
		else {
			TK.tk_a.tk_aesc = TKE_CTL;
		}
	}

	/*
	 * The type of the escape sequence is determined, perform the rest.
	 */
	switch (TK.tk_a.tk_aesc) {

	case TKE_CTL:		/* control sequence */
	case TKE_QCTL:		/* control sequence with '?' parameter modifier */
	case TKE_LCTL:		/* control sequence with '<' parameter modifier */
	case TKE_ECTL:		/* control sequence with '=' parameter modifier */
	case TKE_GCTL:		/* control sequence with '>' parameter modifier */

		npara = TK.tk_a.tk_npar;
		para = &TK.tk_p.tk_par[npara];

		/*
		 * Extract the parameters.
		 */
		while (--len >= 0) {
			c = *cp & CMASK;
			if (c == ';') {		/* new parameter */
				if (++npara >= MAXAPLEN) {

					/*
					 * Too many parameters in escape
					 * sequence, abort.
					 */
					TK.tk_a.tk_aesc = TKE_NO;
					return(cp);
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
				if (TK.tk_a.tk_aesc == TKE_CTL) {
					TK.tk_a.tk_imed = c;
				}
				else {
					TK.tk_a.tk_imed = 0;	/* make illegal */
				}
				TK.tk_a.tk_aesc = TKE_ICTL;
				break;
			}
			else if (c == CC_ESC) {		/* start a new sequence */
				cp++;
				TK.tk_a.tk_aesc = TKE_NO;
				goto restart;
			}
			else if (c == CC_CAN || c == CC_SUB) {

				/*
				 * Abort the escape sequence.
				 */
				TK.tk_a.tk_aesc = TKE_NO;
				return(cp + 1);
			}
			else if (c < ' ') {

				/*
				 * Control characters executes immediately.
				 */
				tmp = TK.tk_a.tk_aesc;
				TK.tk_a.tk_aesc = TKE_NO;
				tekansi(tsp, cp, 1);
				TK.tk_a.tk_aesc = tmp;
			}
			else {

				/*
				 * Illegal character in escape sequence.
				 */
				TK.tk_a.tk_aesc = TKE_NO;
				return(cp);
			}
			cp++;		/* next character */
		}

		TK.tk_a.tk_npar = npara;	/* save no. of parameters */
		if (len < 0) {
			return(cp);		/* escape sequence not complete */
		}
		cp++;			/* point beyond processed characters */

	case TKE_ICTL:		/* control sequence with intermediate character */

		if (TK.tk_a.tk_aesc == TKE_ICTL) {
			while (len > 0) {
				c = *cp & CMASK;
				if (c == CC_ESC) {
					cp++;
					len--;
					TK.tk_a.tk_aesc = TKE_NO;
					goto restart;
				}
				else if (c == CC_CAN || c == CC_SUB) {
					TK.tk_a.tk_aesc = TKE_NO;
					return(cp + 1);
				}
				else if (c < ' ') {
					tmp = TK.tk_a.tk_aesc;
					TK.tk_a.tk_aesc = TKE_NO;
					tekansi(tsp, cp, 1);
					TK.tk_a.tk_aesc = tmp;
					cp++;
					len--;
				}
				else {
					break;
				}
			}
			if (len <= 0) {
				return(cp);
			}
			cp++;
			len--;
		}

		npara = TK.tk_a.tk_npar + 1;
		para = &TK.tk_p.tk_par[0];

		switch (TK.tk_a.tk_aesc) {

		case TKE_CTL:		/* control sequence */

			switch (c) {

			case CUU:	/* cursor up */

				/* ESC [ <Pn> A */

				break;

			case CUD:	/* cursor down */

				/* ESC [ <Pn> B */

				break;

			case CUF:	/* cursor forward */

				/* ESC [ <Pn> C */

				break;

			case CUB:	/* cursor backward */

				/* ESC [ <Pn> D */

				break;

			case CUP:	/* cursor position */

				/* ESC [ <row> ; <col> H */

			case HVP:	/* horizontal and vertical position */

				/* ESC [ <row> ; <col> f */

				break;

			case EL:	/* erase in line */

				/* ESC [ <Ps> ; <Ps> ; .... ; <Ps> K */

				break;

			case ED:	/* erase in display */

				/* ESC [ <Ps> ; <Ps> ; .... ; <Ps> J */

				break;

			case TBC:	/* tabulation clear */

				/* ESC [ <Ps> ; <Ps> ; .... ; <Ps> g */

				break;

			case TEKSTBM:	/* set top and bottom margin (region) */

				/* ESC [ <top> ; <bottom> r */

				break;

			case SGR:	/* select graphic rendition */

				/* ESC [ <Ps> ; <Ps> ; .... ; <Ps> m */

				break;

			case SM:		/* set mode */

				/* ESC [ <Ps> ; <Ps> ; .... ; <Ps> h */

				break;

			case RM:		/* reset mode */

				/* ESC [ <Ps> ; <Ps> ; .... ; <Ps> l */

				break;

			case DSR:		/* device status report */

				/* ESC [ <Ps> ; <Ps> ; .... ; <Ps> n */

				break;

			case CHT:		/* cursor horizontal tabulation */

				/* ESC [ <Pn> I */

				break;

			case CBT:		/* cursor backward tabulation */

				/* ESC [ <Pn> Z */

				break;

			case IL:		/* insert line */

				/* ESC [ <Pn> L */

				break;

			case DL:		/* delete line */

				/* ESC [ <Pn> M */

				break;

			case ECH:		/* erase character */

				/* ESC [ <Pn> X */

				break;

			case DA:		/* device attributes */

				/* ESC [ 0 c */

				break;

			case DCH:		/* delete character */

				/* ESC [ <Pn> P */

				break;

			case ICH:		/* insert character */

				/* ESC [ <Pn> @ */

				break;

			case SD:		/* scroll down */

				/* ESC [ <Pn> T */

				break;

			case SU:		/* scroll up */

				/* ESC [ <Pn> S */

				break;
			}
			break;

		case TKE_ICTL:		/* control sequence with intermediate character */

			switch (TK.tk_a.tk_imed) {

			case ' ':

				switch (c) {

				case SL:	/* scroll left */

					/* ESC [ <Pn> Sp @ */

					break;

				case SR:	/* scroll right */

					/* ESC [ <Pn> Sp A */

					break;
				}
				break;
			}
			break;

		case TKE_QCTL:		/* control sequence with '?' modifier */

			switch (c) {

			case SM:		/* set mode */

				/* ESC [ ? <Ps> ; <Ps> ; .... ; <Ps> h */

				break;

			case RM:		/* reset mode */

				/* ESC [ ? <Ps> ; <Ps> ; .... ; <Ps> l */

				break;
			}
			break;

		case TKE_LCTL:		/* control sequence with '<' modifier */

			switch (c) {

			case SGR:		/* select graphic rendition */

				/* ESC [ < <Ps> ; <Ps> ; ... ; <Ps> m */

				break;
			}
			break;

		case TKE_ECTL:		/* control sequence with '=' modifier */

			switch (c) {

			case SGR:		/* select graphic rendition */

				/* ESC [ = <Ps> ; <Ps> ; ... ; <Ps> m */

				break;
			}
			break;

		case TKE_GCTL:		/* control sequence with '>' modifier */

			switch (c) {

			case SGR:		/* select graphic rendition */

				/* ESC [ > <Ps> ; <Ps> ; ... ; <Ps> m */

				break;
			}
			break;
		}
		break;

	case TKE_SCOD:		/* select code escape sequence */
	case TKE_REP:		/* report syntax escape sequence */

tekspec:
		for ( ; ; ) {
			if (len <= 0) {
				return(cp);
			}
			c = *cp++ & CMASK;
			len--;
			if (c == CC_ESC) {
				TK.tk_a.tk_aesc = TKE_NO;
				goto restart;	/* start a new sequence */
			}
			else if (c == CC_CAN || c == CC_SUB) {

				/*
				 * Abort the escape sequence.
				 */
				TK.tk_a.tk_aesc = TKE_NO;
				return(cp);
			}
			else if (c < ' ') {	/* execute control character */
				tmp = TK.tk_a.tk_aesc;
				TK.tk_a.tk_aesc = TKE_NO;
				tekansi(tsp, cp - 1, 1);
				TK.tk_a.tk_aesc = tmp;
			}
			else {
				break;
			}
		}

		switch (TK.tk_a.tk_aesc) {

		case TKE_SCOD:		/* select code */

			/* ESC % ! syntax */

			switch (c) {

			case '0':	/* TEK mode */
				TK.tk_tmod = TKM_TEK;
				return(cp);

			case '1':	/* ANSI mode */
				TK.tk_tmod = TKM_ANSI;
				break;

			case '2':	/* EDIT mode */
				TK.tk_tmod = TKM_EDIT;
				break;

			case '3':	/* VT52 mode */
				TK.tk_tmod = TKM_VT52;
				break;
			}
			break;

		case TKE_REP:		/* report syntax mode */

			/* ESC # ! 0 */

			if (c == '0') {
			}
			break;
		}
		break;

	case TKE_SESC:		/* escape sequence */
	case TKE_0SCS:		/* select character set (G0) */
	case TKE_1SCS:		/* select character set (G1) */
	case TKE_NUM:		/* ESC and '#' received */
	case TKE_PROC:		/* ESC and '%' received */

		for ( ; ; ) {
			if (len <= 0) {
				return(cp);
			}
			c = *cp++ & CMASK;
			len--;

			if (ENDESCSEQ(c)) {
				break;
			}
			else if (c == CC_ESC) {
				TK.tk_a.tk_aesc = TKE_NO;
				goto restart;	/* start a new sequence */
			}
			else if (c == CC_CAN || c == CC_SUB) {

				/*
				 * Abort the escape sequence.
				 */
				TK.tk_a.tk_aesc = TKE_NO;
				return(cp);
			}
			else if (c < ' ') {	/* execute control character */
				tmp = TK.tk_a.tk_aesc;
				TK.tk_a.tk_aesc = TKE_NO;
				tekansi(tsp, cp - 1, 1);
				TK.tk_a.tk_aesc = tmp;
			}
			else if (TK.tk_a.tk_aesc == TKE_NUM ||
				 TK.tk_a.tk_aesc == TKE_PROC) {
				break;
			}
		}

		switch (TK.tk_a.tk_aesc) {

		case TKE_0SCS:		/* select character set (G0) */
		case TKE_1SCS:		/* select character set (G1) */

			break;

		case TKE_NUM:		/* ESC and '#' received */

			if (c != '!') {

				switch (c) {

				case '3':	/* double height line (top half) */

					/* ESC # 3 */

					break;

				case '4':	/* double height line (bottom half */

					/* ESC # 4 */

					break;

				case '5':	/* single width line */

					/* ESC # 5 */

					break;

				case '6':	/* double width line */

					/* ESC # 6 */

					break;
				}
				break;
			}

		case TKE_PROC:		/* ESC and '%' received */

			if (c == '!') {
				if (TK.tk_a.tk_aesc == TKE_NUM) {
					TK.tk_a.tk_aesc = TKE_REP;
				}
				else {
					TK.tk_a.tk_aesc = TKE_SCOD;
				}
				goto tekspec;
			}
			break;

		case TKE_SESC:		/* escape sequence */

			switch (c) {

			case NEL:	/* next line */

				/* ESC E */

				break;

			case IND:	/* index */

				/* ESC D */

				break;

			case RI:	/* reverse index */

				/* ESC M */

				break;

			case HTS:	/* horizontal tab set */

				/* ESC H */

				break;

			case TEKID:	/* identify terminal */

				/* ESC Z */

				break;

			case TEKKPAM:	/* set keypad application mode */

				/* ESC = */

				TK.tk_flgs |= TK_KAPPL;
				break;

			case TEKKPNM:	/* set keypad numeric mode */

				/* ESC > */

				TK.tk_flgs &= ~TK_KAPPL;
				break;

			case TEKSC:	/* save cursor */

				/* ESC 7 */

				break;

			case TEKRC:	/* restore cursor */

				/* ESC 8 */

				break;

			case DMI:	/* disable manual input */

				/* ESC ` */

				TK.tk_flgs |= TK_KYLOCK;
				break;

			case EMI:	/* enable manual input */

				/* ESC b */

				TK.tk_flgs &= ~TK_KYLOCK;
				break;

			case RIS:	/* reset to initial state */

				/* ESC c */

				break;
			}
			break;
		}
		break;
	}

	TK.tk_a.tk_aesc = TKE_NO;		/* clear escape flag */

	return(cp);
}	/* end of tekescansi() */

#undef TK

#undef INTERMED()
#undef ENDESCSEQ()
#undef ENDCTLSEQ()
