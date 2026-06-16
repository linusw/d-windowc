/* interface.c */

/*
 * This file contains routines to interface the DPPL compiler to different
 * environments.
 */

/* 1985-12-04, Peter Andersson, Dataindustrier DIAB AB */

/*
 * Functions in this file:
 *	allocmem()
 *	resetmem()
 *	errdisplay()
 *	terminate()
 *	openifile()
 *	closifile()
 *	readchar()
 *	backchar()
 *	openofile()
 *	closofile()
 *	outfile()
 */

#include	<picture.h>
#include	"../h/defs.h"
#include	"../h/types.h"
#include	"../h/globals.h"

#ifdef NOREGS
#define Register
#else
#define Register register
#endif NOREGS



/*
 * Memory allocation routines.
 */

static	char	*m_start = NULL;	/* start of allocated memory */
static	char	*m_pnt;			/* pointer to free memory */
static	int	m_size = 0;		/* size of free memory */

#define		ALLOCBLK	2048	/* size of memory blocks allocated from the OS */



/*
 * Allocate the specified amount of memory.
 * A pointer to the allocated memory is returned.
 */

char *
allocmem(size)
Register int	size;		/* desired amount of memory */
{
	Register int	asize;	/* size to allocate */
	Register char	*p;	/* pointer */
	char		*sbrk();

	/*
	 * Make sure the size is a multiple of the alignment constant.
	 */
	size = (size + (ALIGN - 1)) / ALIGN;
	size *= ALIGN;
	if (size > m_size) {
		asize = (size - m_size + (ALLOCBLK - 1)) / ALLOCBLK;
		asize *= ALLOCBLK;
		if ((int)(p = sbrk(asize)) < 0) {
			errout("failed to allocate memory");
		}
		if (m_start == NULL) {
			m_start = m_pnt = p;
		}
		m_size += asize;
	}
	p = m_pnt;
	m_pnt += size;
	m_size -= size;

	return(p);
}	/* end of allocmem() */



/*
 * Free all the memory allocated by allocmem().
 */

resetmem()
{
	if (m_start != NULL) {
		sbrk(-(m_pnt - m_start + m_size));
		m_start = NULL;
		m_size = 0;
	}

	return;
}	/* end of resetmem() */



/*
 * Display a string on an appropriate place for an error message.
 */

#define		STDERR		2	/* standard error output */

errdisplay(s)
char	*s;	/* string to display */
{
	write(STDERR, s, strlen(s));

	return;
}	/* end of errdisplay() */



/*
 * Terminate the program.
 */

terminate(status)
int	status;		/* terminate status */
{
	exit(status);
}	/* end of terminate() */



/*
 * Routines to handle open, close, read, and write from and to the input and
 * output files.
 */

#define		CMASK		127	/* to remove high bit */
#define		PERMISSION	0644	/* permission of output file */
#define		PUTBACK		16	/* number of characters possible to put back */
#define		IBUFSIZE	1024	/* size of file input buffer */

static	int	f_ifd;				/* file descriptor for input file */
static	int	f_ofd;				/* file descriptor for output file */
static	char	f_buf[PUTBACK+IBUFSIZE];	/* input buffer */
static	char	*f_bufp;			/* pointer into f_buf[] */
static	int	f_cnt;				/* # of chars left in input buffer */
static	int	f_eof;				/* end of file flag */



/*
 * Open the input file pointed to by the global variable Filename for
 * reading.
 */

int
openifile()
{
	if ((f_ifd = open(Filename, 0)) < 0) {
		return(ERROR);
	}
	f_cnt = 0;
	f_eof = NO;

	return(OK);
}	/* end of openifile() */



/*
 * Close the input file.
 */

closifile()
{
	close(f_ifd);

	return;
}	/* end of closifile() */



/*
 * Read the next character from the input file. Returns EOF if end of file
 * or error.
 * This function shall increment the line number when a newline is encountered.
 */

int
readchar()
{
	int	c;

	if (f_cnt <= 0) {
		if (f_eof != NO || (f_cnt = read(f_ifd, &f_buf[PUTBACK], IBUFSIZE)) <= 0) {
			f_eof = YES;
			return(EOF);
		}
		f_bufp = &f_buf[PUTBACK];
	}
	f_cnt--;
	if ((c = *f_bufp++ & CMASK) == '\n') {
		Lineno++;
	}

	return(c);
}	/* end of readchar() */



/*
 * This function puts a character back on the input buffer. Max. PUTBACK
 * characters can be put back.
 * This function shall decrement the line number when a newline is put back.
 */

backchar(c)
int	c;	/* character to put back */
{
	if (c != EOF) {
		*--f_bufp = c;
		f_cnt++;
		if (c == '\n') {
			Lineno--;
		}
	}

	return;
}	/* end of backchar() */



/*
 * Modify the filename pointed to by the global variable Filename by replacing
 * the extension '.dp' with '.do', then remove the leading part of the
 * pathname, and finally open that file for writing.
 * If the file already exists, it must first be set to zero size.
 */

int
openofile()
{
	Register char	*cp;		/* used to modify filename */

	cp = Filename;
	while (*cp != '\0') {
		if (*cp == '/') {
			Filename = cp + 1;
		}
		cp++;
	}
	*(cp - 1) = 'o';
	if ((f_ofd = creat(Filename, PERMISSION)) < 0) {
		return(ERROR);
	}

	return(OK);
}	/* end of openofile() */



/*
 * Close the output file.
 */

closofile()
{
	close(f_ofd);

	return;
}	/* end of closofile() */



/*
 * Output data to the output file.
 */

outfile(p, size)
char	*p;	/* pointer to data to output */
int	size;	/* size of the data */
{
	write(f_ofd, p, size);

	return;
}	/* end of outfile() */
