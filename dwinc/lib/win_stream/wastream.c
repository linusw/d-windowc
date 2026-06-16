/* wastream.c */

/*
 * Function used to assign a window stream to a channel (specified by a file
 * descriptor).
 */

/* 1986-09-20, Peter Andersson, Dataindustrier DIAB AB */

#define	WINDOW	/* */

#include	<vg100io.h>

#define		NWINSTREAMS	20	/* max number of window streams */

#ifdef NOREGS
#define Register /* */
#else
#define Register register
#endif NOREGS


/*
 * This array contains data for each window stream. The standard input, output,
 * and error output are initialized so they can be used without assigning
 * them.
 */
struct	_wiobuf	_wiob[NWINSTREAMS] = {
	{					/* standard input */
		NULL,				/* _wbcur */
		NULL,				/* _wbbeg */
		NULL,				/* _wbend */
		0,				/* _wfd */
		0,				/* _wpno */
		0,				/* _wcol */
		0,				/* _werr */
		NULL,				/* _winbp */
		0,				/* _wincnt */
		""				/* _winbuf[] */
	},
	{					/* standard output */
		&_wiob[1]._winbuf[0],		/* _wbcur */
		&_wiob[1]._winbuf[0],		/* _wbbeg */
		&_wiob[1]._winbuf[4+16],	/* _wbend */
		1,				/* _wfd */
		0,				/* _wpno */
		0,				/* _wcol */
		0,				/* _werr */
		NULL,				/* _winbp */
		0,				/* _wincnt */
		""				/* _winbuf[] */
	},
	{					/* standard error output */
		&_wiob[2]._winbuf[0],		/* _wbcur */
		&_wiob[2]._winbuf[0],		/* _wbbeg */
		&_wiob[2]._winbuf[1],		/* _wbend */
		2,				/* _wfd */
		0,				/* _wpno */
		0,				/* _wcol */
		0,				/* _werr */
		NULL,				/* _winbp */
		0,				/* _wincnt */
		""				/* _winbuf[] */
	}
};


struct _wiobuf *
wastream(fd, bp, size)
int	fd;		/* file descriptor for channel */
char	*bp;		/* pointer to output buffer for stream */
int	size;		/* size of output buffer */
{
	Register struct	_wiobuf	*wp;	/* window stream pointer */
	Register struct	_wiobuf	*wp1;	/* temporary pointer */

	/*
	 * If it is the standard input, output, or error output streams,
	 * the file descriptor is the index into the window stream headers
	 * array. Otherwise try to find a free window stream header or one
	 * with the same file descriptor. If not found, a null pointer is
	 * returned.
	 */
	if (fd <= 2) {
		wp = &_wiob[fd];
	}
	else {
		wp = NULL;
		wp1 = &_wiob[3];
		do {
			if (wp1->_wfd == fd) {
				wp = wp1;
				break;
			}
			else if (wp1->_wfd == 0) {
				wp = wp1;
			}
			wp1++;
		} while (wp1 < &_wiob[NWINSTREAMS]);
	}
	if (wp != NULL) {
		wp->_wbcur = wp->_wbbeg = bp;
		wp->_wbend = bp + size;
		wp->_wfd = fd;
		wp->_wpno = 0;
		wp->_wcol = 0;
		wp->_werr = 0;
		wp->_wincnt = 0;
	}

	return(wp);
}	/* end of wastream() */
