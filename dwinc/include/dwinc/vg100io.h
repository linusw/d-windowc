/* vg100io.h */

/*
 * This file contains defines, macros, and declarations for the window
 * stream I/O routines.
 */

/* 1986-09-20, Diab Data AB */


/*
 * This structures hold the status for each window stream.
 */
struct	_wiobuf {
	char	*_wbcur;	/* current position in output buffer */
	char	*_wbbeg;	/* start of output buffer */
	char	*_wbend;	/* end of output buffer */
	int	_wfd;		/* file descriptor for window */
	int	_wpno;		/* current pattern number for graphic operations */
	int	_wcol;		/* current colour number for graphic operations */
	int	_werr;		/* error flag */
	char	*_winbp;	/* pointer to next character in read buffer */
	int	_wincnt;	/* no. of characters left in read buffer */
	char	_winbuf[4+16];	/* read buffer */
};

#ifndef WINDOW
#define		WINDOW		struct _wiobuf
extern	WINDOW	_wiob[];
#endif  WINDOW

/*
 * Window stream end of file.
 */
#define		WEOF		(-1)

/*
 * Null pointer.
 */
#ifndef NULL
#define		NULL		0
#endif  NULL

/*
 * Define names for standard input, output, and error output.
 */
#define		wstdin		(&_wiob[0])
#define		wstdout		(&_wiob[1])
#define		wstderr		(&_wiob[2])

/*
 * Put one character on a window output stream.
 */
#define	wputc(p,c)	{ *((p)->_wbcur)++ = (c); if ((p)->_wbcur >= (p)->_wbend) wflush(p); }

/*
 * Put one character on the standard output window stream.
 */
#define	wputchr(c)	wputc(wstdout, c)

/*
 * Check if an error has occured on a window stream.
 */
#define	werror(p)	((p)->_werr)

/*
 * Return the file descriptor corresponding to a window stream.
 */
#define	wfileno(p)	((p)->_wfd)

/*
 * Change the pattern number for a window stream.
 */
#define	wpattern(p, pno)	((p)->_wpno = (pno))

/*
 * Change the colour number for a window stream.
 */
#define	wcolor(p,col)		((p)->_wcol = (col))
