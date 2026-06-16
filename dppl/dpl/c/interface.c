/* interface.c */

/*
 * This file contains routines to interface the DPPL linker to different
 * environments.
 */

/* 1985-13-04, Peter Andersson, Dataindustrier DIAB AB */

/*
 * Functions in this file:
 *	allocmem()
 *	resetmem()
 *	errdisplay()
 *	terminate()
 *	openifile()
 *	closifile()
 *	infile()
 *	openofile()
 *	closofile()
 *	outfile()
 */

#include	<picture.h>
#include	"../h/defs.h"
#include	"../h/globals.h"

#ifdef NOREGS
#define Register /* */
#else
#define Register register
#endif NOREGS



/*
 * Memory allocation routines.
 */

static	char	*m_start = NULL;	/* start of allocated memory */
static	char	*m_pnt;			/* pointer to free memory */
static	int	m_size = 0;		/* size of free memory */

#define		ALIGN		2	/* to make sure allocated memory is aligned */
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
			perrexit("failed to allocate memory");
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

static	int	f_ifd;				/* file descriptor for input file */
static	int	f_ofd;				/* file descriptor for output file */



/*
 * Open the input file pointed to by the argument for reading.
 */

int
openifile(cp)
char	*cp;
{
	if ((f_ifd = open(cp, 0)) < 0) {
		return(ERROR);
	}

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
 * Read data from the input file. The number of bytes read is returned.
 * A negative value is returned if error.
 */

int
infile(p, size)
char	*p;	/* pointer to area to store the data */
int	size;	/* size of the data */
{
	return(read(f_ifd, p, size));
}	/* end of readchar() */



/*
 * Open the file whose name is pointed to by the global variable Outfile for
 * writing.
 * If the file already exists, it must first be set to zero size.
 */

int
openofile(fname)
char	*fname;		/* pointer to file name */
{
	if ((f_ofd = creat(fname, PERMISSION)) < 0) {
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
