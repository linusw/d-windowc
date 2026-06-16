/* fwinrm1ic.c */

/*
 * Function used to remove one icon from a window through a file stream.
 */

/* 1986-09-20, Peter Andersson, Dataindustrier DIAB AB */

#include	<stdio.h>

#ifdef NOREGS
#define Register /* */
#else
#define Register register
#endif NOREGS


int
fwinrm1ic(fp, id)
FILE	*fp;		/* file pointer */
int	id;		/* id. of icon to remove */
{
	if (winrm1ic(fileno(fp), id) < 0) {
		return(EOF);
	}
	return(0);
}	/* end of fwinrm1ic() */
