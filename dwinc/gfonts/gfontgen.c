/* gfontgen.c */

/*
 * This program is used to create graphic font files to be used by the
 * D-WindowC window handler.
 */

/* 1986-05-16, Peter Andersson, Dataindustrier DIAB AB */

#include	<dwinc.h>
#include	FONTDEF		/* file containing font definition */

#define		NULL		0	/* null pointer */
#define		PROTMODE	0644	/* protection mode */
#define		STDERR		2	/* standard error output */

#ifdef NOREGS
#define Register /* */
#else
#define Register register
#endif NOREGS



main(argc, argv)
int	argc;
char	**argv;
{
	Register int	size;	/* size of coordinate array */
	Register int	fd;	/* file descriptor */
	Register int	i;	/* loop index */
	Register int	cnt;	/* counter */
	Register int	isize;	/* size of index array */
	int		*ip;	/* pointer to index array */
	Register int	*ip1;	/* pointer into index array */
	Register pix_d	*cpp;	/* pointer to coordinate array */
	Register pix_d	*cpp1;	/* pointer into coordinate array */
	Register pix_d	*cpp2;	/* pointer into coordinate array */
	char		*malloc();

	if (argc != 2) {
		error("usage: gfontgen outfile\n");
	}

	/*
	 * Check that the data in the font header is OK.
	 */
	if (head.gs_min < 0 || head.gs_max > 255 || head.gs_min > head.gs_max) {
		error("gfontgen: illegal character code range\n");
	}

	/*
	 * Compute the size of the coordinate array.
	 */
	size = 0;
	for (i = head.gs_min ; i <= head.gs_max ; i++) {
		cpp1 = &cp[i][0];
		while (*cpp1 > 0) {
			size += 2 * *cpp1 + 1;
			cpp1 += 2 * *cpp1 + 1;
		}
		size++;
	}

	/*
	 * Allocate space for the index array and the coordinate pairs array.
	 */
	isize = (head.gs_max - head.gs_min + 1) * sizeof(int);
	if ((ip = (int *)malloc(isize)) == NULL || (cpp = (pix_d *)malloc(size * sizeof(pix_d))) == NULL) {
		error("gfontgen: failed to allocate memory\n");
	}

	/*
	 * Create the index array and the coordinate pairs array.
	 */
	ip1 = ip;
	cpp1 = cpp;
	for (i = head.gs_min ; i <= head.gs_max ; i++) {
		*ip1++ = cpp1 - cpp;
		cpp2 = &cp[i][0];
		while (*cpp2 > 0) {
			cnt = *cpp1++ = *cpp2++;
			do {
				*cpp1++ = *cpp2++;
				*cpp1++ = *cpp2++;
			} while (--cnt > 0);
		}
		*cpp1++ = 0;
	}

	/*
	 * Now write the data to the desired file.
	 */
	if ((fd = creat(*(argv + 1), PROTMODE)) < 0) {
		error("gfontgen: failed to create the output file\n");
	}
	head.gs_csz = size;
	if (write(fd, (char *)&head, sizeof(struct gsymgen)) != sizeof(struct gsymgen) ||
	    write(fd, (char *)ip, isize) != isize ||
	    write(fd, (char *)cpp, size * sizeof(pix_d)) != size * sizeof(pix_d)) {
		error("gfontgen: failed to write the output file\n");
	}
	close(fd);

	/*
	 * Ready.
	 */
	_exit(0);
}	/* end of main() */



/*
 * Display an error message and then exit.
 */

error(s)
char	*s;	/* error message */
{
	write(STDERR, s, strlen(s));

	_exit(1);
}	/* end of error */
