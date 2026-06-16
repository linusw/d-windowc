/* com_mem.h */

/*
 * This file describes the shared memory shared between the window handler
 * with a picture interpreter built in and a Picture Data Program.
 */

/* 1986-03-26, Peter Andersson, Dataindustrier DIAB AB */


/*
 * Header structure at the beginning of the memory segment. Following the
 * header is space to hold all data to update a picture (doubles).
 */
struct	com_mem {
	short	cm_flag;	/* communication flag */
	short	cm_args;	/* number of data wanted */
};

/*
 * Flags in the 'cm_flag' flag.
 */
#define		D_HNDRDY	0	/* handler is ready */
#define		D_PDPRDY	1	/* Picture Data Program is ready */

/*
 * Signals used for communication.
 */
#define		SIGDATA		SIGINT	/* sent by Picture Data Program when new data present */
#define		SIGSTOP		SIGHUP	/* sent by handler when P.D.P. must terminate */
