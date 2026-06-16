/* fdopen_.c */

/*
 * F77 function used to make a UNIX open. The value returned by the
 * UNIX open() request is returned.
 */

/* 1987-06-29, Peter Andersson, Diab Data AB */

#include	<errno.h>

#ifdef NOREGS
#define Register /* */
#else
#define Register register
#endif NOREGS


int
fdopen_(name, eno, len)
char	*name;		/* name of file to open */
int	*eno;		/* error number */
int	len;		/* length of 'name' (not visible in F77) */
{
	Register int	x;		/* various uses */
	Register char	*cp;		/* used to copy 'name' */
	char		buf[128];	/* name buffer */
	extern	 int	errno;

	x = len;
	if (x >= 128) {
		*eno = EINVAL;
		return(-1);
	}
	cp = &buf[0];
	while (--x >= 0) {
		*cp++ = *name++;
	}
	*cp = '\0';
	if ((x = open(&buf[0], 2)) < 0) {
		*eno = errno;
	}

	return(x);
}	/* end of fdopen_() */
