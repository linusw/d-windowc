/* tek4105p.c */

/*
 * This file contains routines to decode the Escape sequence arguments for the
 * Tektronix 4105 terminal emulator.
 * All these functions returns YES if the decoding of the arguments is
 * finished, otherwise NO.
 */

/* 1986-06-05, Peter Andersson, Dataindustrier DIAB AB */

/*
 * Functions in this file:
 *	tp_xi()
 *	tp_iii()
 *	tp_ccc()
 *	tp_i()
 *	tp_ia()
 *	tp_x()
 *	tp_c()
 *	tp_ixxx()
 *	tp_ic()
 *	tp_xxi()
 *	tp_chch()
 *	tp_a()
 *	tp_ii()
 *	tp_xx()
 *	tp_ix()
 *	tp_iixx()
 *	tp_cc()
 *	tp_cii()
 *	tp_ca()
 *	tp_ciii()
 *	tp_ci()
 *	tp_iaa()
 *	tp_irrrx()
 *	tp_aa()
 *	cadecod()
 *	iadecod()
 *	intdecod()
 *	xydecod()
 */

#include	"../h/terminal.h"
#include	<mmr.h>
#include	<wdi.h>
#include	<wdidraw.h>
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
#define Register /* */
#else
#define Register register
#endif NOREGS



/*
 * X-Y-coordinate + Integer.
 */

#define		TK	tsp->t_t.t_tk		/* Tektronix 4105 terminal status structure */

int
tp_xi(tsp, c)
Register struct	wtermin	*tsp;	/* pointer to window terminal status */
int			c;	/* received character */
{
	if (TK.tk_pno == 0) {
		TK.tk_pno = 1;
	}

	switch (TK.tk_pno) {

	case 1:
		if (xydecod(tsp, &TK.tk_xyc[0], c) != NO) {
			TK.tk_pno = 2;
			TK.tk_val[0] = 0;
		}
		break;

	case 2:
		if (intdecod(&TK.tk_val[0], c) != NO) {
			return(YES);
		}
		break;
	}

	return(NO);
}	/* end of tp_xi() */

#undef TK



/*
 * Integer + Integer + Integer.
 */

#define		TK	tsp->t_t.t_tk		/* Tektronix 4105 terminal status structure */

int
tp_iii(tsp, c)
Register struct	wtermin	*tsp;	/* pointer to window terminal status */
int			c;	/* received character */
{
	if (TK.tk_pno == 0) {
		TK.tk_pno = 1;
		TK.tk_val[0] = 0;
	}
	if (intdecod(&TK.tk_val[TK.tk_pno-1], c) != NO) {
		if (TK.tk_pno == 3) {
			return(YES);
		}
		TK.tk_val[TK.tk_pno] = 0;
		TK.tk_pno++;
	}

	return(NO);
}	/* end of tp_iii() */

#undef TK



/*
 * Character array + Character array + Character array.
 */

#define		TK	tsp->t_t.t_tk		/* Tektronix 4105 terminal status structure */

int
tp_ccc(tsp, c)
struct	wtermin	*tsp;	/* pointer to window terminal status */
int		c;	/* received character */
{
	if (TK.tk_pno == 0) {
		TK.tk_pno = 1;
		TK.tk_lcnt = -1;
		TK.tk_alen[0] = 0;
	}
	if (cadecod(tsp, TK.tk_pno - 1, c) != NO) {
		if (TK.tk_pno == 3) {
			return(YES);
		}
		TK.tk_lcnt = -1;
		TK.tk_alen[TK.tk_pno] = 0;
		TK.tk_pno++;
	}

	return(NO);
}	/* end of tp_ccc() */

#undef TK



/*
 * Integer.
 */

#define		TK	tsp->t_t.t_tk		/* Tektronix 4105 terminal status structure */

int
tp_i(tsp, c)
Register struct	wtermin	*tsp;	/* pointer to window terminal status */
int			c;	/* received character */
{
	if (TK.tk_pno == 0) {
		TK.tk_val[0] = 0;
		TK.tk_pno = 1;
	}

	return(intdecod(&TK.tk_val[0], c));
}	/* end of tp_i() */

#undef TK



/*
 * Integer + Integer array.
 */

#define		TK	tsp->t_t.t_tk		/* Tektronix 4105 terminal status structure */

int
tp_ia(tsp, c)
struct	wtermin	*tsp;	/* pointer to window terminal status */
int		c;	/* received character */
{
	if (TK.tk_pno == 0) {
		TK.tk_val[0] = 0;
		TK.tk_pno = 1;
	}
	if (TK.tk_pno == 1) {
		if (intdecod(&TK.tk_val[0], c) != NO) {
			TK.tk_lcnt = -1;
			TK.tk_alen[0] = 0;
			TK.tk_pno = 2;
		}
		return(NO);
	}

	return(iadecod(tsp, 0, c));
}	/* end of tp_ia() */

#undef TK



/*
 * X-Y-coordinate.
 */

#define		TK	tsp->t_t.t_tk		/* Tektronix 4105 terminal status structure */

int
tp_x(tsp, c)
Register struct	wtermin	*tsp;	/* pointer to window terminal status */
int			c;	/* received character */
{
	if (TK.tk_pno == 0) {
		TK.tk_pno = 1;
	}

	return(xydecod(tsp, &TK.tk_xyc[0], c));
}	/* end of tp_x() */

#undef TK



/*
 * Character array.
 */

#define		TK	tsp->t_t.t_tk		/* Tektronix 4105 terminal status structure */

int
tp_c(tsp, c)
struct	wtermin	*tsp;	/* pointer to window terminal status */
int		c;	/* received character */
{
	if (TK.tk_pno == 0) {
		TK.tk_pno = 1;
		TK.tk_lcnt = -1;
		TK.tk_alen[0] = 0;
	}

	return(cadecod(tsp, 0, c));
}	/* end of tp_c() */

#undef TK



/*
 * Integer + X-Y-coordinate + X-Y-coordinate + X-Y-coordinate.
 */

#define		TK	tsp->t_t.t_tk		/* Tektronix 4105 terminal status structure */

int
tp_ixxx(tsp, c)
Register struct	wtermin	*tsp;	/* pointer to window terminal status */
int			c;	/* received character */
{
	if (TK.tk_pno == 0) {
		TK.tk_val[0] = 0;
		TK.tk_pno = 1;
	}
	if (TK.tk_pno == 1) {
		if (intdecod(&TK.tk_val[0], c) != NO) {
			TK.tk_pno = 2;
		}
	}
	else {
		if (xydecod(tsp, &TK.tk_xyc[TK.tk_pno-2], c) != NO) {
			if (TK.tk_pno == 4) {
				return(YES);
			}
			TK.tk_pno++;
		}
	}

	return(NO);
}	/* end of tp_ixxx() */

#undef TK



/*
 * Integer + Character array.
 */

#define		TK	tsp->t_t.t_tk		/* Tektronix 4105 terminal status structure */

int
tp_ic(tsp, c)
struct	wtermin	*tsp;	/* pointer to window terminal status */
int		c;	/* received character */
{
	if (TK.tk_pno == 0) {
		TK.tk_val[0] = 0;
		TK.tk_pno = 1;
	}
	if (TK.tk_pno == 1) {
		if (intdecod(&TK.tk_val[0], c) != NO) {
			TK.tk_lcnt = -1;
			TK.tk_alen[0] = 0;
			TK.tk_pno = 2;
		}
		return(NO);
	}

	return(cadecod(tsp, 0, c));
}	/* end of tp_ic() */

#undef TK



/*
 * X-Y-coordinate + X-Y-coordinate + Integer.
 */

#define		TK	tsp->t_t.t_tk		/* Tektronix 4105 terminal status structure */

int
tp_xxi(tsp, c)
Register struct	wtermin	*tsp;	/* pointer to window terminal status */
int			c;	/* received character */
{
	if (TK.tk_pno == 0) {
		TK.tk_pno = 1;
	}
	if (TK.tk_pno <= 2) {
		if (xydecod(tsp, &TK.tk_xyc[TK.tk_pno-1], c) != NO) {
			if (TK.tk_pno == 1) {
				TK.tk_pno++;
			}
			else {
				TK.tk_val[0] = 0;
				TK.tk_pno = 3;
			}
		}
	}
	else if (intdecod(&TK.tk_val[0], c) != NO) {
		return(YES);
	}

	return(NO);
}	/* end of tp_xxi() */

#undef TK



/*
 * Two characters.
 */

#define		TK	tsp->t_t.t_tk		/* Tektronix 4105 terminal status structure */

int
tp_chch(tsp, c)
struct	wtermin	*tsp;	/* pointer to window terminal status */
int		c;	/* received character */
{
	TK.tk_val[TK.tk_pno] = c;
	if (TK.tk_pno == 1) {
		return(YES);
	}
	TK.tk_pno = 1;

	return(NO);
}	/* end of tp_chch() */

#undef TK



/*
 * Integer array.
 */

#define		TK	tsp->t_t.t_tk		/* Tektronix 4105 terminal status structure */

int
tp_a(tsp, c)
struct	wtermin	*tsp;	/* pointer to window terminal status */
int		c;	/* received character */
{
	if (TK.tk_pno == 0) {
		TK.tk_pno = 1;
		TK.tk_lcnt = -1;
		TK.tk_alen[0] = 0;
	}

	return(iadecod(tsp, 0, c));
}	/* end of tp_a() */

#undef TK



/*
 * Integer + Integer.
 */

#define		TK	tsp->t_t.t_tk		/* Tektronix 4105 terminal status structure */

int
tp_ii(tsp, c)
Register struct	wtermin	*tsp;	/* pointer to window terminal status */
int			c;	/* received character */
{
	if (TK.tk_pno == 0) {
		TK.tk_pno = 1;
		TK.tk_val[0] = 0;
	}
	if (intdecod(&TK.tk_val[TK.tk_pno-1], c) != NO) {
		if (TK.tk_pno == 2) {
			return(YES);
		}
		TK.tk_pno = 2;
		TK.tk_val[1] = 0;
	}

	return(NO);
}	/* end of tp_ii() */

#undef TK



/*
 * X-Y-coordinate + X-Y-coordinate.
 */

#define		TK	tsp->t_t.t_tk		/* Tektronix 4105 terminal status structure */

int
tp_xx(tsp, c)
Register struct	wtermin	*tsp;	/* pointer to window terminal status */
int			c;	/* received character */
{
	if (TK.tk_pno == 0) {
		TK.tk_pno = 1;
	}
	if (xydecod(tsp, &TK.tk_xyc[TK.tk_pno-1], c) != NO) {
		if (TK.tk_pno == 2) {
			return(YES);
		}
		TK.tk_pno++;
	}

	return(NO);
}	/* end of tp_xx() */

#undef TK



/*
 * Integer + X-Y-coordinate.
 */

#define		TK	tsp->t_t.t_tk		/* Tektronix 4105 terminal status structure */

int
tp_ix(tsp, c)
Register struct	wtermin	*tsp;	/* pointer to window terminal status */
int			c;	/* received character */
{
	if (TK.tk_pno == 0) {
		TK.tk_val[0] = 0;
		TK.tk_pno = 1;
	}
	if (TK.tk_pno == 1) {
		if (intdecod(&TK.tk_val[0], c) != NO) {
			TK.tk_pno = 2;
		}
	}
	else if (xydecod(tsp, &TK.tk_xyc[0], c) != NO) {
		return(YES);
	}

	return(NO);
}	/* end of tp_ix() */

#undef TK



/*
 * Integer + Integer + X-Y coordinate + X-Y coordinate.
 */

#define		TK	tsp->t_t.t_tk		/* Tektronix 4105 terminal status structure */

int
tp_iixx(tsp, c)
Register struct	wtermin	*tsp;	/* pointer to terminal window status */
Register	int	c;	/* received character */
{
	switch (TK.tk_pno) {

	case 0:
		TK.tk_pno = 1;
		TK.tk_val[0] = 0;

	case 1:
		if (intdecod(&TK.tk_val[0], c) != NO) {
			TK.tk_pno = 2;
			TK.tk_val[1] = 0;
		}
		break;

	case 2:
		if (intdecod(&TK.tk_val[1], c) != NO) {
			TK.tk_pno = 3;
		}
		break;

	case 3:
		if (xydecod(&TK.tk_xyc[0], c) != NO) {
			TK.tk_pno = 4;
		}
		break;

	case 4:
		return(xydecod(&TK.tk_xyc[1], c));
	}

	return(NO);
}	/* end of tp_iixx() */

#undef TK



/*
 * Character array + Character array.
 */

#define		TK	tsp->t_t.t_tk		/* Tektronix 4105 terminal status structure */

int
tp_cc(tsp, c)
Register struct	wtermin	*tsp;	/* pointer to window terminal status */
int			c;	/* received character */
{
	switch (TK.tk_pno) {

	case 0:
		TK.tk_lcnt = -1;
		TK.tk_alen[0] = 0;
		TK.tk_pno = 1;

	case 1:
	case 2:
		if (cadecod(tsp, TK.tk_pno - 1, c) != NO) {
			if (TK.tk_pno == 2) {
				return(YES);
			}
			TK.tk_lcnt = -1;
			TK.tk_alen[1] = 0;
			TK.tk_pno = 2;
		}
		break;
	}

	return(NO);
}	/* end of tp_cc() */

#undef TK



/*
 * Character array + Integer + Integer.
 */

#define		TK	tsp->t_t.t_tk		/* Tektronix 4105 terminal status structure */

int
tp_cii(tsp, c)
Register struct	wtermin	*tsp;	/* pointer to window terminal status */
Register	int	c;	/* received character */
{
	switch (TK.tk_pno) {

	case 0:
		TK.tk_lcnt = -1;
		TK.tk_alen[0] = 0;
		TK.tk_pno = 1;

	case 1:
		if (cadecod(tsp, 0, c) != NO) {
			TK.tk_pno = 2;
			TK.tk_val[0] = 0;
		}
		break;

	case 2:
		if (intdecod(&TK.tk_val[0], c) != NO) {
			TK.tk_pno = 3;
			TK.tk_val[1] = 0;
		}
		break;

	case 3:
		return(intdecod(&TK.tk_val[1], c));
	}

	return(NO);
}	/* end of tp_cii() */

#undef TK



/*
 * Character array + Integer array.
 */

#define		TK	tsp->t_t.t_tk		/* Tektronix 4105 terminal status structure */

int
tp_ca(tsp, c)
Register struct	wtermin	*tsp;	/* pointer to window terminal status */
int			c;	/* received character */
{
	switch (TK.tk_pno) {

	case 0:
		TK.tk_pno = 1;
		TK.tk_lcnt = -1;
		TK.tk_alen[0] = 0;

	case 1:
		if (cadecod(tsp, 0, c) != NO) {
			TK.tk_lcnt = -1;
			TK.tk_alen[1] = 0;
			TK.tk_pno = 2;
		}
		break;

	case 2:
		return(iadecod(tsp, 1, c));
	}

	return(NO);
}	/* end of tp_ca() */

#undef TK



/*
 * Character array + Integer + Integer + Integer.
 */

#define		TK	tsp->t_t.t_tk		/* Tektronix 4105 terminal status structure */

int
tp_ciii(tsp, c)
Register struct	wtermin	*tsp;	/* pointer to window terminal status */
int			c;	/* received character */
{
	switch (TK.tk_pno) {

	case 0:
		TK.tk_lcnt = -1;
		TK.tk_alen[0] = 0;
		TK.tk_pno = 1;

	case 1:
		if (cadecod(tsp, 0, c) != NO) {
			TK.tk_pno = 2;
			TK.tk_val[0] = 0;
		}
		break;

	case 2:
		if (intdecod(&TK.tk_val[0], c) != NO) {
			TK.tk_pno = 3;
			TK.tk_val[1] = 0;
		}
		break;

	case 3:
		if (intdecod(&TK.tk_val[1], c) != NO) {
			TK.tk_pno = 4;
			TK.tk_val[2] = 0;
		}
		break;

	case 4:
		return(intdecod(&TK.tk_val[2], c));
	}

	return(NO);
}	/* end of tp_ciii() */

#undef TK



/*
 * Character array + Integer.
 */

#define		TK	tsp->t_t.t_tk		/* Tektronix 4105 terminal status structure */

int
tp_ci(tsp, c)
Register struct	wtermin	*tsp;	/* pointer to window terminal status */
int			c;	/* received character */
{
	switch (TK.tk_pno) {

	case 0:
		TK.tk_lcnt = -1;
		TK.tk_alen[0] = 0;
		TK.tk_pno = 1;

	case 1:
		if (cadecod(tsp, 0, c) != NO) {
			TK.tk_pno = 2;
			TK.tk_val[0] = 0;
		}
		break;

	case 2:
		return(intdecod(&TK.tk_val[0], c));
	}

	return(NO);
}	/* end of tp_ci() */

#undef TK



/*
 * Integer + Integer array + Integer array.
 */

#define		TK	tsp->t_t.t_tk		/* Tektronix 4105 terminal status structure */

int
tp_iaa(tsp, c)
Register struct	wtermin	*tsp;	/* pointer to window terminal status */
Register	int	c;	/* received character */
{
	switch (TK.tk_pno) {

	case 0:
		TK.tk_val[0] = 0;
		TK.tk_pno = 1;

	case 1:
		if (intdecod(&TK.tk_val[0], c) != NO) {
			TK.tk_lcnt = -1;
			TK.tk_alen[0] = 0;
			TK.tk_pno = 2;
		}
		break;

	case 2:
		if (iadecod(tsp, 0, c) != NO) {
			TK.tk_lcnt = -1;
			TK.tk_alen[1] = 0;
			TK.tk_pno = 3;
		}
		break;

	case 3:
		return(iadecod(tsp, 1, c));
	}

	return(NO);
}	/* end of tp_iaa() */

#undef TK



/*
 * Integer + Real + Real + Real + X-Y coordinate.
 * Note that a real consists of two integers.
 */

#define		TK	tsp->t_t.t_tk		/* Tektronix 4105 terminal status structure */

int
tp_irrrx(tsp, c)
Register struct	wtermin	*tsp;	/* pointer to window terminal status */
int			c;	/* received character */
{
	if (TK.tk_pno == 0) {
		TK.tk_pno = 1;
		TK.tk_val[0] = 0;
	}
	if (TK.tk_pno == 8) {
		return(xydecod(tsp, &TK.tk_xyc[0], c));
	}
	if (intdecod(&TK.tk_val[TK.tk_pno-1], c) != NO) {
		if (TK.tk_pno < 7) {
			TK.tk_val[TK.tk_pno] = 0;
		}
		TK.tk_pno++;
	}

	return(NO);
}	/* end of tp_irrrx() */

#undef TK



/*
 * Integer array + Integer array.
 */

#define		TK	tsp->t_t.t_tk		/* Tektronix 4105 terminal status structure */

int
tp_aa(tsp, c)
Register struct	wtermin	*tsp;	/* pointer to window terminal status */
int			c;	/* received character */
{
	switch (TK.tk_pno) {

	case 0:
		TK.tk_lcnt = -1;
		TK.tk_alen[0] = 0;
		TK.tk_pno = 1;

	case 1:
		if (iadecod(tsp, 0, c) != NO) {
			TK.tk_lcnt = -1;
			TK.tk_alen[1] = 0;
			TK.tk_pno = 2;
		}
		break;

	case 2:
		return(iadecod(tsp, 1, c));
	}

	return(NO);
}	/* end of tp_aa() */

#undef TK



/*
 * Function used when decoding a character array.
 * This function returns YES when the whole array has been collected, otherwise
 * NO.
 */

#define		TK	tsp->t_t.t_tk		/* Tektronix 4105 terminal status structure */

static int
cadecod(tsp, ano, c)
Register struct	wtermin	*tsp;	/* pointer to window terminal status */
Register	int	ano;	/* array number */
Register	int	c;	/* received character */
{
	Register char	*p;	/* pointer to start of array */
	Register int	*alenp;	/* pointer to length of array */

	alenp = &TK.tk_alen[ano];
	if (TK.tk_lcnt < 0) {

		/*
		 * We are decoding the array length.
		 */
		if (intdecod(alenp, c) != NO) {
			if (*alenp <= 0) {
				return(YES);
			}
			if (*alenp > MAXCALEN) {
				if ((p = m_alloc((long)(*alenp + sizeof(int)),
				     MR_ARRAY, tsp->t_wn)) != NULL) {
					*((int *)p) = ano;
				}
			}
			TK.tk_lcnt = 0;
		}
	}
	else {
		if (*alenp <= MAXCALEN) {
			TK.tk_p.tk_arr[ano].tk_chr[TK.tk_lcnt] = c;
		}
		else {
			p = m_find(MR_ARRAY, tsp->t_wn);
			while (p != NULL) {
				if (*((int *)p) == ano) {
					break;
				}
				p = m_fnext(p);
			}
			if (p != NULL) {
				*(p + sizeof(int) + TK.tk_lcnt) = c;
			}
		}
		if (++(TK.tk_lcnt) >= *alenp) {
			return(YES);
		}
	}

	return(NO);
}	/* end of cadecod() */

#undef TK



/*
 * Function used when decoding an integer array.
 * This function returns YES when the whole array has been collected, otherwise
 * NO.
 */

#define		TK	tsp->t_t.t_tk		/* Tektronix 4105 terminal status structure */

static int
iadecod(tsp, ano, c)
Register struct	wtermin	*tsp;	/* pointer to window terminal status */
Register	int	ano;	/* array number */
Register	int	c;	/* received character */
{
	Register int	*p;	/* pointer into array */
	Register int	*alenp;	/* pointer to length of array */
	Register int	inc;	/* increment */

	alenp = &TK.tk_alen[ano];
	if (TK.tk_lcnt < 0) {

		/*
		 * We are decoding the array length.
		 */
		if (intdecod(alenp, c) != NO) {
			if (*alenp <= 0) {
				return(YES);
			}
			TK.tk_p.tk_arr[ano].tk_int[0] = 0;
			if (*alenp > MAXIALEN) {
				if ((p = (int *)m_alloc((long)(sizeof(int) * (*alenp + 1)),
				     MR_ARRAY, tsp->t_wn)) != NULL) {
					*p = ano;
					*(p + 1) = 0;
				}
			}
			TK.tk_lcnt = 0;
		}
	}
	else {
		inc = 1;
		if (*alenp <= MAXIALEN) {

			/*
			 * Small array, use the space in the terminal window
			 * status structure.
			 */
			p = &TK.tk_p.tk_arr[ano].tk_int[TK.tk_lcnt];
		}
		else {
			p = (int *)m_find(MR_ARRAY, tsp->t_wn);
			while (p != NULL) {
				if (*p == ano) {
					p += TK.tk_lcnt + 1;
					break;
				}
				p = (int *)m_fnext((char *)p);
			}
			if (p == NULL) {
				p = &TK.tk_p.tk_arr[ano].tk_int[0];
				inc = 0;
			}
		}
		if (intdecod(p, c) != NO) {
			if (++(TK.tk_lcnt) >= *alenp) {
				return(YES);
			}
			*(p + inc) = 0;
		}
	}

	return(NO);
}	/* end of iadecod() */

#undef TK



/*
 * Function used when decoding an Integer argument.
 */

static int
intdecod(valp, c)
Register int	*valp;	/* pointer to destination */
Register int	c;	/* received character */
{
	if (c >= '@') {

		/*
		 * It is a high byte.
		 */
		*valp <<= 6;
		*valp &= SIXBITS << 10;
		*valp |= (c & SIXBITS) << 4;

		return(NO);
	}
	else if (c >= ' ') {

		/*
		 * It is the low byte.
		 */
		*valp |= c & FOURBITS;
		if ((c & (1 << 4)) == 0) {
			*valp = -*valp;
		}

		return(YES);
	}
}	/* end of intdecod() */



/*
 * Function used when decoding an X-Y-coordinate parameter.
 */

#define		TK	tsp->t_t.t_tk		/* Tektronix 4105 terminal status structure */

static int
xydecod(tsp, pntp, c)
Register struct	wtermin	*tsp;	/* pointer to window terminal status */
point			*pntp;	/* pointer to destination */
Register	int	c;	/* received character */
{
	if (c >= LOWYLIM) {

		/*
		 * Low y or Extra byte.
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
		TK.tk_stat &= ~(TS_LOYR | TS_HIXR);

		/*
		 * This was the last byte in the X-Y-coordinate.
		 */
		pntp->p_x = TEKXCRD(TK.tk_wcur.tk_hix, (char)c, TK.tk_wcur.tk_xtra);
		pntp->p_y = TEKYCRD(TK.tk_wcur.tk_hiy, TK.tk_wcur.tk_loy, TK.tk_wcur.tk_xtra);

		return(YES);
	}
	else if (c >= GSLIM) {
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

	return(NO);
}	/* end of xydecod() */

#undef TK
