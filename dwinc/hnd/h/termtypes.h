/* termtypes.h */

/*
 * This file contains information about which routines that shall be called
 * when writing to a window that emulates a certain terminal.
 */

/* 1986-08-06, Peter Andersson, Dataindustrier DIAB AB */



/*
 * Structure containing pointer to functions to be called in when it depends
 * on the terminal emulated.
 */
struct	temuf {

	/*
	 * The function to be called before the window is created. I.e. before
	 * the WDI function v_wopen() is called. The function must return
	 * zero if everything is OK or, if failure, an appropriate error code
	 * to be used to terminate the window create request.
	 * The function is called with the following arguments:
	 * The first argument is the logical unit number for the window, the
	 * second a pointer to the terminal window status structure, and the
	 * third a pointer to the 'windat' structure obtained from the window
	 * create request.
	 * If this entry is a null pointer, the corresponding terminal is
	 * not supported.
	 */
	int	(*ef_creat)();

	/*
	 * The function to be called if the WDI function v_wopen() returns
	 * an error code. This entry may be set to NULL if this is not
	 * necessary. The function is called with the logical unit number
	 * as argument.
	 */
	int	(*ef_crfail)();

	/*
	 * This function is called to initialize the terminal emulator after
	 * the window has successfully been created. The function is called
	 * with the following arguments:
	 * The first argument is a pointer to the terminal window status
	 * structure, the second a pointer to the (possible modified) 'windat'
	 * structure obtained from the window create request, and the third
	 * is the font number of the initial font for the window.
	 */
	int	(*ef_init)();

	/*
	 * This funtion is called when something has been received from the
	 * keyboard. The function is called with the following arguments:
	 * The first argument is a pointer to the terminal window status
	 * structure, the second a pointer to the characters received from
	 * the keyboard, and the third is the number of characters received.
	 */
	int	(*ef_kybrd)();

	/*
	 * This function is called when we want to prepare for writing in a
	 * window. It is called with a pointer to the terminal window status
	 * structure as argument.
	 */
	int	(*ef_pdraw)();

	/*
	 * This function is called when we want to end writing in a window.
	 * It is called with a pointer to the terminal window status
	 * structure as argument.
	 */
	int	(*ef_edraw)();

	/*
	 * This funtion is called when something shall be written to the
	 * window. The function is called with the following arguments:
	 * The first argument is a pointer to the terminal window status
	 * structure, the second a pointer to the character string to write,
	 * and the third is the number of characters in the string.
	 */
	int	(*ef_out)();

	/*
	 * This funtion is called when there is a mouse change to report.
	 * This member may be set to NULL to avoid this function to be called.
	 * The function is called with the following arguments:
	 * The first argument is a pointer to the terminal window status
	 * structure, the second is the x coordinate of the mouse pointer, the
	 * third is the y coordinate of the mouse pointer, and the fourth is
	 * the type of mouse change.
	 */
	int	(*ef_mrep)();

	/*
	 * This function is called when a window are being closed. It is used
	 * to free memory areas allocated by the emulator, etc.
	 * This member may be set to NULL to avoid this function to be called.
	 * The function is called with a pointer to the terminal window status
	 * structure as argument.
	 */
	int	(*ef_close)();
};

/*
 * This array contains pointers to functions to support the different terminal
 * emulators.
 */
#ifdef MAIN
extern	int	ts_creat();
extern		ts_pdraw();
extern		ts_edraw();

extern		vtitrm();
extern		vtkbrd();
extern		vtpdraw();
extern		vtedraw();
extern		vt100_out();
extern		vtmrep();
extern		vtclose();

extern	int	tekcreat();
extern		tekcrfail();
extern		tekitrm();
extern		tekkbrd();
extern		tek_out();
extern		tekmrep();
extern		tekclose();

extern		admitrm();
extern		admkbrd();
extern		adm_out();

#ifdef DATACOLOR
extern	int	dc2creat();
extern		dc2crfail();
extern		dc2itrm();
extern		dc2kybrd();
extern		dc2_out();
extern		dc2close();
#endif DATACOLOR

struct	temuf	G_emuf[T_MAXTRM+1] = {
	{						/* T_VG100 */
		ts_creat,	/* ef_creat */
		NULL,		/* ef_crfail */
		vtitrm,		/* ef_init */
		vtkbrd,		/* ef_kybrd */
		vtpdraw,	/* ef_pdraw */
		vtedraw,	/* ef_edraw */
		vt100_out,	/* ef_out */
		vtmrep,		/* ef_mrep */
		vtclose		/* ef_close */
	},
	{						/* T_VG200 */
		ts_creat,	/* ef_creat */
		NULL,		/* ef_crfail */
		vtitrm,		/* ef_init */
		vtkbrd,		/* ef_kybrd */
		vtpdraw,	/* ef_pdraw */
		vtedraw,	/* ef_edraw */
		vt100_out,	/* ef_out */
		vtmrep,		/* ef_mrep */
		vtclose		/* ef_close */
	},
	{						/* T_T4105 */
		tekcreat,	/* ef_creat */
		tekcrfail,	/* ef_crfail */
		tekitrm,	/* ef_init */
		tekkbrd,	/* ef_kybrd */
		ts_pdraw,	/* ef_pdraw */
		ts_edraw,	/* ef_edraw */
		tek_out,	/* ef_out */
		tekmrep,	/* ef_mrep */
		tekclose	/* ef_close */
	},
	{						/* T_T4010 */
		tekcreat,	/* ef_creat */
		tekcrfail,	/* ef_crfail */
		tekitrm,	/* ef_init */
		tekkbrd,	/* ef_kybrd */
		ts_pdraw,	/* ef_pdraw */
		ts_edraw,	/* ef_edraw */
		tek_out,	/* ef_out */
		tekmrep,	/* ef_mrep */
		tekclose	/* ef_close */
	},
	{						/* T_ADM3A */
		ts_creat,	/* ef_creat */
		NULL,		/* ef_crfail */
		admitrm,	/* ef_init */
		admkbrd,	/* ef_kybrd */
		ts_pdraw,	/* ef_pdraw */
		ts_edraw,	/* ef_edraw */
		adm_out,	/* ef_out */
		NULL,		/* ef_mrep */
		NULL		/* ef_close */
	},
#ifdef DATACOLOR
	{						/* T_DC2 */
		dc2creat,	/* ef_creat */
		dc2crfail,	/* ef_crfail */
		dc2itrm,	/* ef_init */
		dc2kybrd,	/* ef_kybrd */
		ts_pdraw,	/* ef_pdraw */
		ts_edraw,	/* ef_edraw */
		dc2_out,	/* ef_out */
		NULL,		/* ef_mrep */
		dc2close	/* ef_close */
	}
#else  NOT DATACOLOR
	{						/* T_DC2 */
		NULL,		/* ef_creat */
		NULL,		/* ef_crfail */
		NULL,		/* ef_init */
		NULL,		/* ef_kybrd */
		NULL,		/* ef_pdraw */
		NULL,		/* ef_edraw */
		NULL,		/* ef_out */
		NULL,		/* ef_mrep */
		NULL		/* ef_close */
	}
#endif DATACOLOR
};
#else  NOT MAIN
extern	struct	temuf	G_emuf[];
#endif MAIN
