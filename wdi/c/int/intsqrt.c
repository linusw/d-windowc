/* intsqrt.c */

/* 1986-03-06, Peter Andersson, Dataindustrier DIAB AB */

/*
 * This function computes the approximate value of the square root for an
 * integer value. The approximation is always greater than or equal to the
 * true value.
 */

#include	<wdi.h>
#include	<h/defs.h>
#include	<h/types.h>

#ifdef NOREGS
#define Register /* */
#else
#define Register register
#endif NOREGS

int
v_isqrt(val)
int	val;	/* value to compute the square root for */
{
	Register unsigned int	x;	/* work variable */
	Register	  int	cnt;	/* counter */

	x = val;
	if (x > 0) {
		x += x - 1;
	}
	cnt = 0;
	do {
		cnt++;
	} while ((x >>= 1) > 0);
	cnt = (unsigned)cnt / 2;
	x = 1;
	while (--cnt >= 0) {
		x += x;
	}

	return((int)x);
}	/* end of v_isqrt() */
