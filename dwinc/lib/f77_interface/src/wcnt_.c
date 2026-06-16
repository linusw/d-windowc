/* wcnt_.c */

/*
 * F77 function used to obtain the number of open and created windows.
 */

/* 1987-06-29, Peter Andersson, Diab Data AB */

#include	<dnix/fcodes.h>
#include	<dwinc.h>
#include	<dwincmac.h>

#ifdef NOREGS
#define Register /* */
#else
#define Register register
#endif NOREGS


int
wcnt_(fd, open, creat, eno)
int	*fd;		/* file descriptor of the "super channel" */
int	*open;		/* where to put opened window count */
int	*creat;		/* where to put created window count */
int	*eno;		/* error number */
{
	int		rstat;		/* return status */
	struct	opnstat	opnd;		/* open windows data structure */
	extern	int	errno;

	if ((rstat = WINCNT(*fd, &opnd)) != 0) {
		*eno = errno = -rstat;
		return(-1);
	}
	*open = opnd.o_open;
	*creat = opnd.o_creat;

	return(0);
}	/* end of wcnt_() */
