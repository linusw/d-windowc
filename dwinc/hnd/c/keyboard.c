/* keyboard.c */

/*
 * This file contains functions to handle the Nokia VT-220 compatible
 * keyboard.
 */

/* 1986-12-12, Peter Andersson, Dataindustrier DIAB AB */

/*
 * Functions in this file:
 *	kb_kmap()
 *	kb_init()
 *	kb_bell()
 *	kb_lock()
 *	kb_ulock()
 *	kb_onaut()
 *	kb_ofaut()
 *	kb_thscr()
 *	kb_tcap()
 *	kb_quit()
 *	kb_cmd()
 */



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
#include	"../h/terminal.h"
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
 * This function converts the input from the keyboard to ASCII characters.
 * The number of ASCII characters are returned.
 */

#define		K_CTRL		BITPOS(0)	/* CTRL key is pressed */
#define		K_SHIFT		BITPOS(1)	/* SHIFT key is pressed */
#define		MAXKCODE	111		/* max keyboard code we can handle */
#define		IGNORKEY	0xff		/* ignore key code */

int
kb_kmap(cp, cnt)
char		*cp;	/* pointer to keyboard input to convert */
Register int	cnt;	/* length of keyboard input */
{
	Register const	unsigned char	*tp;		/* pointer to conversion table */
	Register		 char	*cp1;		/* pointer to input to convert */
	Register		 char	*cp2;		/* pointer to converted character */
	static			 int	flags = 0;	/* CTRL / SHIFT flags */

	/*
	 * Conversion table used when CTRL or SHIFT are not pressed.
	 */
	static	const	unsigned char	normal[][MAXKCODE+1] = {

		/*
		 * US keyboard.
		 */
		{
			'a', 'b', 'c', 'd',
			'e', 'f', 'g', 'h',
			'i', 'j', 'k', 'l',
			'm', 'n', 'o', 'p',
			'q', 'r', 's', 't',
			'u', 'v', 'w', 'x',
			'y', 'z', ';', '\'',
			'[', ']', '=', '\\',
			'0', '1', '2', '3',
			'4', '5', '6', '7',
			'8', '9', '`', '-',
			'<', ',', '.', '/',
			' ', 127, 9, 13,
			IGNORKEY, IGNORKEY, IGNORKEY, IGNORKEY,
			IGNORKEY, IGNORKEY, 27, KB_CAPLK,
			KB_PF1, KB_PF2, KB_PF3, KB_PF4,
			KB_PAD0, KB_PAD1, KB_PAD2, KB_PAD3,
			KB_PAD4, KB_PAD5, KB_PAD6, KB_PAD7,
			KB_PAD8, KB_PAD9, KB_PADMNS, KB_PADCMA,
			KB_PADDOT, KB_PADENT, IGNORKEY, IGNORKEY,
			KB_F1, KB_F2, KB_F3, KB_F4,
			KB_F5, KB_F6, KB_F7, KB_F8,
			KB_F9, KB_F10, KB_F11, KB_F12,
			KB_F13, KB_F14, KB_F15, KB_F16,
			KB_F17, KB_F18, KB_F19, KB_F20,
			KB_CURU, KB_CURD, KB_CURL, KB_CURR,
			IGNORKEY, KB_EDFND, KB_EDINS, KB_EDRM,
			KB_EDSEL, KB_EDPRV, KB_EDNXT, IGNORKEY
		},

		/*
		 * Swedish keyboard.
		 */
		{
			'a', 'b', 'c', 'd',
			'e', 'f', 'g', 'h',
			'i', 'j', 'k', 'l',
			'm', 'n', 'o', 'p',
			'q', 'r', 's', 't',
			'u', 'v', 'w', 'x',
			'y', 'z', '|', '{',
			'}', '~', '`', '\'',
			'0', '1', '2', '3',
			'4', '5', '6', '7',
			'8', '9', IGNORKEY, '+',
			'<', ',', '.', '-',
			' ', 127, 9, 13,
			IGNORKEY, IGNORKEY, IGNORKEY, IGNORKEY,
			IGNORKEY, IGNORKEY, 27, KB_CAPLK,
			KB_PF1, KB_PF2, KB_PF3, KB_PF4,
			KB_PAD0, KB_PAD1, KB_PAD2, KB_PAD3,
			KB_PAD4, KB_PAD5, KB_PAD6, KB_PAD7,
			KB_PAD8, KB_PAD9, KB_PADMNS, KB_PADCMA,
			KB_PADDOT, KB_PADENT, IGNORKEY, IGNORKEY,
			KB_F1, KB_F2, KB_F3, KB_F4,
			KB_F5, KB_F6, KB_F7, KB_F8,
			KB_F9, KB_F10, KB_F11, KB_F12,
			KB_F13, KB_F14, KB_F15, KB_F16,
			KB_F17, KB_F18, KB_F19, KB_F20,
			KB_CURU, KB_CURD, KB_CURL, KB_CURR,
			IGNORKEY, KB_EDFND, KB_EDINS, KB_EDRM,
			KB_EDSEL, KB_EDPRV, KB_EDNXT, IGNORKEY
		}
	};

	/*
	 * Conversion table used when CTRL is pressed.
	 */
	static	const	unsigned char	ctrl[][MAXKCODE+1] = {

		/*
		 * US keyboard.
		 */
		{
			1, 2, 3, 4,
			5, 6, 7, 8,
			9, 10, 11, 12,
			13, 14, 15, 16,
			17, 18, 19, 20,
			21, 22, 23, 24,
			25, 26, IGNORKEY, IGNORKEY,
			27, 29, IGNORKEY, 28,
			IGNORKEY, IGNORKEY, IGNORKEY, IGNORKEY,
			IGNORKEY, IGNORKEY, IGNORKEY, IGNORKEY,
			IGNORKEY, IGNORKEY, IGNORKEY, IGNORKEY,
			IGNORKEY, IGNORKEY, IGNORKEY, IGNORKEY,
			IGNORKEY, 24, 9, 13,
			IGNORKEY, IGNORKEY, IGNORKEY, IGNORKEY,
			IGNORKEY, IGNORKEY, 27, KB_CAPLK,
			KB_PF1, KB_PF2, KB_PF3, KB_PF4,
			KB_PAD0, KB_PAD1, KB_PAD2, KB_PAD3,
			KB_PAD4, KB_PAD5, KB_PAD6, KB_PAD7,
			KB_PAD8, KB_PAD9, KB_PADMNS, KB_PADCMA,
			KB_PADDOT, KB_PADENT, IGNORKEY, IGNORKEY,
			KB_F1 | KB_FCTRL, KB_F2 | KB_FCTRL, KB_F3 | KB_FCTRL, KB_F4 | KB_FCTRL,
			KB_F5 | KB_FCTRL, KB_F6 | KB_FCTRL, KB_F7 | KB_FCTRL, KB_F8 | KB_FCTRL,
			KB_F9 | KB_FCTRL, KB_F10 | KB_FCTRL, KB_F11 | KB_FCTRL, KB_F12 | KB_FCTRL,
			KB_F13 | KB_FCTRL, KB_F14 | KB_FCTRL, KB_F15 | KB_FCTRL, KB_F16 | KB_FCTRL,
			KB_F17 | KB_FCTRL, KB_F18 | KB_FCTRL, KB_F19 | KB_FCTRL, KB_F20 | KB_FCTRL,
			KB_CURU, KB_CURD, KB_CURL, KB_CURR,
			IGNORKEY, KB_EDFND, KB_EDINS, KB_EDRM,
			KB_EDSEL, KB_EDPRV, KB_EDNXT, IGNORKEY
		},

		/*
		 * Swedish keyboard.
		 */
		{
			1, 2, 3, 4,
			5, 6, 7, 8,
			9, 10, 11, 12,
			13, 14, 15, 16,
			17, 18, 19, 20,
			21, 22, 23, 24,
			25, 26, 28, 27,
			29, 30, 0, IGNORKEY,
			IGNORKEY, IGNORKEY, IGNORKEY, IGNORKEY,
			IGNORKEY, IGNORKEY, IGNORKEY, IGNORKEY,
			IGNORKEY, IGNORKEY, IGNORKEY, IGNORKEY,
			IGNORKEY, IGNORKEY, IGNORKEY, IGNORKEY,
			IGNORKEY, 24, 9, 13,
			IGNORKEY, IGNORKEY, IGNORKEY, IGNORKEY,
			IGNORKEY, IGNORKEY, 27, KB_CAPLK,
			KB_PF1, KB_PF2, KB_PF3, KB_PF4,
			KB_PAD0, KB_PAD1, KB_PAD2, KB_PAD3,
			KB_PAD4, KB_PAD5, KB_PAD6, KB_PAD7,
			KB_PAD8, KB_PAD9, KB_PADMNS, KB_PADCMA,
			KB_PADDOT, KB_PADENT, IGNORKEY, IGNORKEY,
			KB_F1 | KB_FCTRL, KB_F2 | KB_FCTRL, KB_F3 | KB_FCTRL, KB_F4 | KB_FCTRL,
			KB_F5 | KB_FCTRL, KB_F6 | KB_FCTRL, KB_F7 | KB_FCTRL, KB_F8 | KB_FCTRL,
			KB_F9 | KB_FCTRL, KB_F10 | KB_FCTRL, KB_F11 | KB_FCTRL, KB_F12 | KB_FCTRL,
			KB_F13 | KB_FCTRL, KB_F14 | KB_FCTRL, KB_F15 | KB_FCTRL, KB_F16 | KB_FCTRL,
			KB_F17 | KB_FCTRL, KB_F18 | KB_FCTRL, KB_F19 | KB_FCTRL, KB_F20 | KB_FCTRL,
			KB_CURU, KB_CURD, KB_CURL, KB_CURR,
			IGNORKEY, KB_EDFND, KB_EDINS, KB_EDRM,
			KB_EDSEL, KB_EDPRV, KB_EDNXT, IGNORKEY
		}
	};

	/*
	 * Conversion table used when SHIFT is pressed.
	 */
	static	const	unsigned char	shift[][MAXKCODE+1] = {

		/*
		 * US keyboard.
		 */
		{
			'A', 'B', 'C', 'D',
			'E', 'F', 'G', 'H',
			'I', 'J', 'K', 'L',
			'M', 'N', 'O', 'P',
			'Q', 'R', 'S', 'T',
			'U', 'V', 'W', 'X',
			'Y', 'Z', ':', '"',
			'{', '}', '+', '|',
			')', '!', '@', '#',
			'$', '%', '^', '&',
			'*', '(', '~', '_',
			'>', ',', '.', '?',
			' ', 127, 9, 13,
			IGNORKEY, IGNORKEY, IGNORKEY, IGNORKEY,
			IGNORKEY, IGNORKEY, 27, KB_CAPLK,
			KB_PF1, KB_PF2, KB_PF3, KB_PF4,
			KB_PAD0, KB_PAD1, KB_PAD2, KB_PAD3,
			KB_PAD4, KB_PAD5, KB_PAD6, KB_PAD7,
			KB_PAD8, KB_PAD9, KB_PADMNS, KB_PADCMA,
			KB_PADDOT, KB_PADENT, IGNORKEY, IGNORKEY,
			KB_F1 | KB_FSHFT, KB_F2 | KB_FSHFT, KB_F3 | KB_FSHFT, KB_F4 | KB_FSHFT,
			KB_F5 | KB_FSHFT, KB_F6 | KB_FSHFT, KB_F7 | KB_FSHFT, KB_F8 | KB_FSHFT,
			KB_F9 | KB_FSHFT, KB_F10 | KB_FSHFT, KB_F11 | KB_FSHFT, KB_F12 | KB_FSHFT,
			KB_F13 | KB_FSHFT, KB_F14 | KB_FSHFT, KB_F15 | KB_FSHFT, KB_F16 | KB_FSHFT,
			KB_F17 | KB_FSHFT, KB_F18 | KB_FSHFT, KB_F19 | KB_FSHFT, KB_F20 | KB_FSHFT,
			KB_CURU, KB_CURD, KB_CURL, KB_CURR,
			IGNORKEY, KB_EDFND, KB_EDINS, KB_EDRM,
			KB_EDSEL, KB_EDPRV, KB_EDNXT, IGNORKEY
		},

		/*
		 * Swedish keyboard.
		 */
		{
			'A', 'B', 'C', 'D',
			'E', 'F', 'G', 'H',
			'I', 'J', 'K', 'L',
			'M', 'N', 'O', 'P',
			'Q', 'R', 'S', 'T',
			'U', 'V', 'W', 'X',
			'Y', 'Z', '\\', '[',
			']', '^', '@', '*',
			'=', '!', '"', '#',
			'$', '%', '&', '/',
			'(', ')', IGNORKEY, '?',
			'>', ';', ':', '_',
			' ', 127, 9, 13,
			IGNORKEY, IGNORKEY, IGNORKEY, IGNORKEY,
			IGNORKEY, IGNORKEY, 27, KB_CAPLK,
			KB_PF1, KB_PF2, KB_PF3, KB_PF4,
			KB_PAD0, KB_PAD1, KB_PAD2, KB_PAD3,
			KB_PAD4, KB_PAD5, KB_PAD6, KB_PAD7,
			KB_PAD8, KB_PAD9, KB_PADMNS, KB_PADCMA,
			KB_PADDOT, KB_PADENT, IGNORKEY, IGNORKEY,
			KB_F1 | KB_FSHFT, KB_F2 | KB_FSHFT, KB_F3 | KB_FSHFT, KB_F4 | KB_FSHFT,
			KB_F5 | KB_FSHFT, KB_F6 | KB_FSHFT, KB_F7 | KB_FSHFT, KB_F8 | KB_FSHFT,
			KB_F9 | KB_FSHFT, KB_F10 | KB_FSHFT, KB_F11 | KB_FSHFT, KB_F12 | KB_FSHFT,
			KB_F13 | KB_FSHFT, KB_F14 | KB_FSHFT, KB_F15 | KB_FSHFT, KB_F16 | KB_FSHFT,
			KB_F17 | KB_FSHFT, KB_F18 | KB_FSHFT, KB_F19 | KB_FSHFT, KB_F20 | KB_FSHFT,
			KB_CURU, KB_CURD, KB_CURL, KB_CURR,
			IGNORKEY, KB_EDFND, KB_EDINS, KB_EDRM,
			KB_EDSEL, KB_EDPRV, KB_EDNXT, IGNORKEY
		}
	};

	/*
	 * Conversion table used when both CTRL and SHIFT are pressed.
	 */
	static	const	unsigned char	ctlshft[][MAXKCODE+1] = {

		/*
		 * US keyboard.
		 */
		{
			1, 2, 3, 4,
			5, 6, 7, 8,
			9, 10, 11, 12,
			13, 14, 15, 16,
			17, 18, 19, 20,
			21, 22, 23, 24,
			25, 26, IGNORKEY, IGNORKEY,
			IGNORKEY, IGNORKEY, IGNORKEY, IGNORKEY,
			IGNORKEY, IGNORKEY, 0, IGNORKEY,
			IGNORKEY, IGNORKEY, 30, IGNORKEY,
			IGNORKEY, IGNORKEY, IGNORKEY, 31,
			IGNORKEY, IGNORKEY, IGNORKEY, IGNORKEY,
			IGNORKEY, 127, 9, 13,
			IGNORKEY, IGNORKEY, IGNORKEY, IGNORKEY,
			IGNORKEY, IGNORKEY, 27, KB_CAPLK,
			KB_PF1, KB_PF2, KB_PF3, KB_PF4,
			KB_PAD0, KB_PAD1, KB_PAD2, KB_PAD3,
			KB_PAD4, KB_PAD5, KB_PAD6, KB_PAD7,
			KB_PAD8, KB_PAD9, KB_PADMNS, KB_PADCMA,
			KB_PADDOT, KB_PADENT, IGNORKEY, IGNORKEY,
			KB_F1 | KB_FSHFT | KB_FCTRL, KB_F2 | KB_FSHFT | KB_FCTRL,
			KB_F3 | KB_FSHFT | KB_FCTRL, KB_F4 | KB_FSHFT | KB_FCTRL,
			KB_F5 | KB_FSHFT | KB_FCTRL, KB_F6 | KB_FSHFT | KB_FCTRL,
			KB_F7 | KB_FSHFT | KB_FCTRL, KB_F8 | KB_FSHFT | KB_FCTRL,
			KB_F9 | KB_FSHFT | KB_FCTRL, KB_F10 | KB_FSHFT | KB_FCTRL,
			KB_F11 | KB_FSHFT | KB_FCTRL, KB_F12 | KB_FSHFT | KB_FCTRL,
			KB_F13 | KB_FSHFT | KB_FCTRL, KB_F14 | KB_FSHFT | KB_FCTRL,
			KB_F15 | KB_FSHFT | KB_FCTRL, KB_F16 | KB_FSHFT | KB_FCTRL,
			KB_F17 | KB_FSHFT | KB_FCTRL, KB_F18 | KB_FSHFT | KB_FCTRL,
			KB_F19 | KB_FSHFT | KB_FCTRL, KB_F20 | KB_FSHFT | KB_FCTRL,
			KB_CURU, KB_CURD, KB_CURL, KB_CURR,
			IGNORKEY, KB_EDFND, KB_EDINS, KB_EDRM,
			KB_EDSEL, KB_EDPRV, KB_EDNXT, IGNORKEY
		},

		/*
		 * Swedish keyboard.
		 */
		{
			1, 2, 3, 4,
			5, 6, 7, 8,
			9, 10, 11, 12,
			13, 14, 15, 16,
			17, 18, 19, 20,
			21, 22, 23, 24,
			25, 26, 28, 27,
			29, 30, 0, IGNORKEY,
			IGNORKEY, IGNORKEY, IGNORKEY, IGNORKEY,
			IGNORKEY, IGNORKEY, IGNORKEY, IGNORKEY,
			IGNORKEY, IGNORKEY, IGNORKEY, IGNORKEY,
			IGNORKEY, IGNORKEY, IGNORKEY, 31,
			IGNORKEY, 127, 9, 13,
			IGNORKEY, IGNORKEY, IGNORKEY, IGNORKEY,
			IGNORKEY, IGNORKEY, 27, KB_CAPLK,
			KB_PF1, KB_PF2, KB_PF3, KB_PF4,
			KB_PAD0, KB_PAD1, KB_PAD2, KB_PAD3,
			KB_PAD4, KB_PAD5, KB_PAD6, KB_PAD7,
			KB_PAD8, KB_PAD9, KB_PADMNS, KB_PADCMA,
			KB_PADDOT, KB_PADENT, IGNORKEY, IGNORKEY,
			KB_F1 | KB_FSHFT | KB_FCTRL, KB_F2 | KB_FSHFT | KB_FCTRL,
			KB_F3 | KB_FSHFT | KB_FCTRL, KB_F4 | KB_FSHFT | KB_FCTRL,
			KB_F5 | KB_FSHFT | KB_FCTRL, KB_F6 | KB_FSHFT | KB_FCTRL,
			KB_F7 | KB_FSHFT | KB_FCTRL, KB_F8 | KB_FSHFT | KB_FCTRL,
			KB_F9 | KB_FSHFT | KB_FCTRL, KB_F10 | KB_FSHFT | KB_FCTRL,
			KB_F11 | KB_FSHFT | KB_FCTRL, KB_F12 | KB_FSHFT | KB_FCTRL,
			KB_F13 | KB_FSHFT | KB_FCTRL, KB_F14 | KB_FSHFT | KB_FCTRL,
			KB_F15 | KB_FSHFT | KB_FCTRL, KB_F16 | KB_FSHFT | KB_FCTRL,
			KB_F17 | KB_FSHFT | KB_FCTRL, KB_F18 | KB_FSHFT | KB_FCTRL,
			KB_F19 | KB_FSHFT | KB_FCTRL, KB_F20 | KB_FSHFT | KB_FCTRL,
			KB_CURU, KB_CURD, KB_CURL, KB_CURR,
			IGNORKEY, KB_EDFND, KB_EDINS, KB_EDRM,
			KB_EDSEL, KB_EDPRV, KB_EDNXT, IGNORKEY
		}
	};

	static	const	unsigned char	*normalp[] = {
		&normal[0][0],
		&normal[1][0]
	};
	static	const	unsigned char	*ctrlp[] = {
		&ctrl[0][0],
		&ctrl[1][0]
	};
	static	const	unsigned char	*shiftp[] = {
		&shift[0][0],
		&shift[1][0]
	};
	static	const	unsigned char	*ctlshtp[] = {
		&ctlshft[0][0],
		&ctlshft[1][0]
	};

	cp1 = cp2 = cp;

	while (--cnt >= 0) {

		switch (*cp1) {

		case KB_CTLP:		/* CTRL pressed */
			flags |= K_CTRL;
			break;

		case KB_CTLR:		/* CTRL released */
			flags &= ~K_CTRL;
			break;

		case KB_SHFTP:		/* SHIFT pressed */
			flags |= K_SHIFT;
			break;

		case KB_SHFTR:		/* SHIFT released */
			flags &= ~K_SHIFT;
			break;

		default:
			if (*cp1 >= 0 && *cp1 <= MAXKCODE) {

				switch (flags & (K_CTRL | K_SHIFT)) {

				case 0:
					tp = normalp[G_kbd.kt_nat];
					break;

				case K_CTRL:
					tp = ctrlp[G_kbd.kt_nat];
					break;

				case K_SHIFT:
					tp = shiftp[G_kbd.kt_nat];
					break;

				case K_SHIFT | K_CTRL:
					tp = ctlshtp[G_kbd.kt_nat];
					break;
				}

				tp += *cp1;
				if (*tp != IGNORKEY) {
					*cp2++ = *tp;
				}
			}
			break;
		}
		cp1++;
	}

	return(cp2 - cp);
}	/* end of kb_kmap() */



/*
 * Set the keyboard to the initial state.
 */

kb_init(tsp)
Register struct	wtermin	*tsp;	/* pointer to window terminal status */
{
	tsp->t_kbcmd = KC_AUTO | KC_CLICK;
	if (v_wtol(tsp->t_wn) == 0) {
		kb_cmd(&tsp->t_kbcmd);
	}

	return;
}	/* end of kb_init() */



/*
 * Bell.
 */

kb_bell(tsp)
struct	wtermin	*tsp;	/* pointer to window terminal status */
{
	char	cmd;	/* command to send to keyboard */

	if (v_wtol(tsp->t_wn) == 0) {
		cmd = tsp->t_kbcmd | KC_BELL;
		kb_cmd(&cmd);
	}

	return;
}	/* end of kb_bell() */



/*
 * Lock the keyboard, i.e. turn on the Wait LED and disable keyclick.
 */

kb_lock(tsp)
Register struct	wtermin	*tsp;	/* pointer to window terminal status */
{
	tsp->t_kbcmd |= KC_WAIT;
	tsp->t_kbcmd &= ~KC_CLICK;
	if (v_wtol(tsp->t_wn) == 0) {
		kb_cmd(&tsp->t_kbcmd);
	}

	return;
}	/* end of kb_lock() */



/*
 * Unlock the keyboard, i.e. turn of the Wait LED and enable keyclick.
 */

kb_ulock(tsp)
Register struct	wtermin	*tsp;	/* pointer to window terminal status */
{
	tsp->t_kbcmd &= ~KC_WAIT;
	tsp->t_kbcmd |= KC_CLICK;
	if (v_wtol(tsp->t_wn) == 0) {
		kb_cmd(&tsp->t_kbcmd);
	}

	return;
}	/* end of kb_ulock() */



/*
 * Enable auto repeat.
 */

kb_onaut(tsp)
Register struct	wtermin	*tsp;	/* pointer to window terminal status */
{
	tsp->t_kbcmd |= KC_AUTO;
	if (v_wtol(tsp->t_wn) == 0) {
		kb_cmd(&tsp->t_kbcmd);
	}

	return;
}	/* end of kb_onaut() */



/*
 * Disable auto repeat.
 */

kb_ofaut(tsp)
Register struct	wtermin	*tsp;	/* pointer to window terminal status */
{
	tsp->t_kbcmd &= ~KC_AUTO;
	if (v_wtol(tsp->t_wn) == 0) {
		kb_cmd(&tsp->t_kbcmd);
	}

	return;
}	/* end of kb_ofaut() */



/*
 * Toggle the Hold Screen LED.
 */

kb_thscr(tsp)
Register struct	wtermin	*tsp;	/* pointer to window terminal status */
{
	tsp->t_kbcmd ^= KC_HOLD;
	if (v_wtol(tsp->t_wn) == 0) {
		kb_cmd(&tsp->t_kbcmd);
	}

	return;
}	/* end of kb_thscr() */



/*
 * Toggle the Lock LED.
 */

kb_tcap(tsp)
Register struct	wtermin	*tsp;	/* pointer to window terminal status */
{
	tsp->t_kbcmd ^= KC_CAPLK;
	if (v_wtol(tsp->t_wn) == 0) {
		kb_cmd(&tsp->t_kbcmd);
	}

	return;
}	/* end of kb_tcap() */



/*
 * This function is called when no windows are present on the screen.
 * It makes the keyboard look dead.
 */

kb_quit()
{
	static	char	cmd = 0;

	kb_cmd(&cmd);

	return;
}	/* end of kb_quit() */



/*
 * Send a command to the keyboard.
 */

kb_cmd(cmdp)
char	*cmdp;		/* command(s) to send to the keyboard */
{
	if (G_kbdascii == NO) {
		write(TTY_LU, cmdp, 1);
	}

	return;
}	/* end of kb_cmd() */
