/* globals.h */

/*
 * This file contains global declarations for the D-WindowC window handler.
 */

/* 1986-02-18, Peter Andersson, Dataindustrier DIAB AB */


#ifdef MAIN
#define		COMMON	/* */
#else  NOT MAIN
#define		COMMON	extern
#endif MAIN


/*
 * The status for the file or directory which the handler is mounted on
 * (the mode bits are modified so that it will look like a character
 * special file).
 */
COMMON	struct	stat	G_mntstat;

/*
 * Structure used to save the status of the console.
 */
COMMON	struct	termio	G_ttysave;
COMMON	short		G_ttyflg;	/* status saved flag */

/*
 * Flag indicating if we are using a standard ASCII keyboard or not.
 */
COMMON	short	G_kbdascii;

/*
 * The time (in seconds) to wait before exiting when we are going to terminate
 * because some sort of error has occured. This facility is useful when the
 * window handler is started from the /etc/inittab file using respawn.
 * The time can be set using the '-w' command option.
 * A negative value means that we shall not wait and a value of zero that we
 * shall wait until a terminate signal is received.
 */
#ifdef MAIN
int	G_waitexit = -1;
#else  NOT MAIN
extern	int	G_waitexit;
#endif MAIN

/*
 * The current state of the handler (sleep mode, terminal mode,
 * or window mode).
 */
COMMON	int	G_state;

/*
 * Flag saying if the terminate signal has been received.
 */
COMMON	volatile short	G_sigterm;

/*
 * Flag indicating that there are something to read from the console.
 */
COMMON	volatile short	G_keyin;

/*
 * Flag indicating if the mouse has changed.
 */
COMMON	volatile short	G_mousin;

/*
 * Semaphore used by mousinput() to tell the mouse signal routine - moussig()
 * - that the mouse offset is being read.
 */
#ifdef MAIN
volatile short	G_mousem = NO;
#else
extern	volatile short	G_mousem;
#endif MAIN

/*
 * Structure used to hold the amount the mouse has moved.
 */
#ifdef MAIN
struct	mouspnt G_msmv = {
	0,		/* mp_x */
	0		/* mp_y */
};
#else  NOT MAIN
extern	struct	mouspnt G_msmv;
#endif MAIN

/*
 * Structure used to hold the absolute position of the mouse.
 */
#ifdef MAIN
struct	mouspnt	G_mspos = {
	IMPOSX,			/* mp_x */
	IMPOSY			/* mp_y */
};
#else  NOT MAIN
extern	struct	mouspnt	G_mspos;
#endif MAIN

/*
 * The mouse status (what the WDI says).
 */
COMMON	struct	moustat	G_mstat;

/*
 * The logical unit number for the window set up as log window. If no such
 * window is set up, the value is -1.
 */
#ifdef MAIN
int	G_loglu = -1;
#else  NOT MAIN
extern	int	G_loglu;
#endif MAIN

/*
 * Structure used to read requests.
 */
COMMON	struct	ireq	G_rqst;

/*
 * Counter used to keep track of the number of opens received when in terminal
 * mode. When the count reaches zero it is time to go back to sleep state.
 */
COMMON	int	G_opncnt;

/*
 * This array contains own id's for all channels opened from other processes.
 * A value of zero indicates that the entry is free.
 * This array is used to map own id's obtained from the request to an internal
 * logical unit number. This number is the entry in the array where the own
 * id was found.
 * The first MAXWINS elements are used for open windows, the next element for
 * the "super" channel, and the last MAXLOC elements are used for locate opens.
 */
#ifdef MAIN
int	G_oid[MAXWINS+1+MAXLOC];
#else  NOT MAIN
extern	int	G_oid[];
#endif MAIN

/*
 * This table maps a window number to the corresponding window terminal number.
 * I.e. with the window number as index, the window terminal number is
 * obtained.
 */
#ifdef MAIN
int	G_wtowt[MAXWINS];
#else  NOT MAIN
extern	int	G_wtowt[];
#endif MAIN

#ifdef PICTINT

/*
 * This array contains flags indicating if a window is a "Terminal Window" or
 * a "Picture Window".
 */
#ifdef MAIN
char	G_wtype[MAXWINS];
#else  NOT MAIN
extern	char	G_wtype[];
#endif MAIN

/*
 * Array to hold data about the running Picture Data Programs.
 */
#ifdef MAIN
struct	pdpstat	G_pwstat[MAXWINS];
#else  NOT MAIN
extern	struct	pdpstat	G_pwstat[];
#endif MAIN

/*
 * Number of dead processes which have not been taken care of.
 */
#ifdef MAIN
volatile int	G_cld = 0;
#else  NOT MAIN
extern	volatile int	G_cld;
#endif MAIN

/*
 * Flag saying if there is any new Picture Data.
 */
#ifdef MAIN
volatile short	G_pictdata = NO;
#else  NOT MAIN
extern	volatile short	G_pictdata;
#endif MAIN

#endif PICTINT

/*
 * Buffer used to read the console.
 */
#ifdef MAIN
char	G_inbuf[INBUFSZ];
#else  NOT MAIN
extern	char	G_inbuf[];
#endif MAIN

/*
 * Structure used to open the terminal window (terminal state).
 */
#ifdef MAIN
struct	windat	G_termwin = {
	0,			/* wd_vxorg */
	0,			/* wd_vyorg */
	SCXSIZE,		/* wd_vxsz */
	SCYSIZE,		/* wd_vysz */
	0,			/* wd_wxorg */
	0,			/* wd_wyorg */
	SCXSIZE,		/* wd_wxsz */
	SCYSIZE,		/* wd_wysz */
	C_BLACK,		/* wd_bbcol */
	C_WHITE,		/* wd_bfcol */
	C_BLACK,		/* wd_wbcol */
	C_WHITE,		/* wd_wfcol */
	0,			/* wd_imsk */
	NOBORDER,		/* wd_bord */
	0,			/* wd_symb */
	0,			/* wd_box */
	W_LOCK | W_NOVER | W_NOMOVE | W_ALLSCR | W_CURON | W_IEXBF,
				/* wd_flags */
	T_VG100,		/* wd_ttyp */
	0,			/* wd_tflgs */
	0,			/* wd_clsig */
	0,			/* wd_chsig */
	0,			/* wd_tsig */
	0			/* wd_ntsig */
};
#else  NOT MAIN
extern	struct	windat	G_termwin;
#endif MAIN

/*
 * Data for the global mouse pointer.
 */
#ifdef MAIN
#ifdef SCA
mouse	G_mglbl = {
	{					/* m_size */
		9,
		7
	},
	{					/* m_point */
		4,
		3
	},
	{					/* m_bg[] */
		0x00000000, 0x00000000, 0x00000000, 0x00000010,
		0x00000000, 0x00000000, 0x00000000, 0x00000000,
		0x00000000, 0x00000000, 0x00000000, 0x00000000,
		0x00000000, 0x00000000, 0x00000000, 0x00000000,
		0x00000000, 0x00000000, 0x00000000, 0x00000000,
		0x00000000, 0x00000000, 0x00000000, 0x00000000,
		0x00000000, 0x00000000, 0x00000000, 0x00000000,
		0x00000000, 0x00000000, 0x00000000, 0x00000000
	},
	{					/* m_fg[] */
		0x00000010, 0x00000010, 0x00000010, 0x000001ef,
		0x00000010, 0x00000010, 0x00000010, 0x00000000,
		0x00000000, 0x00000000, 0x00000000, 0x00000000,
		0x00000000, 0x00000000, 0x00000000, 0x00000000,
		0x00000000, 0x00000000, 0x00000000, 0x00000000,
		0x00000000, 0x00000000, 0x00000000, 0x00000000,
		0x00000000, 0x00000000, 0x00000000, 0x00000000,
		0x00000000, 0x00000000, 0x00000000, 0x00000000
	},
	C_BLACK,				/* m_bcolr */
	7					/* m_fcolr */
};
#else
mouse	G_mglbl = {
	{					/* m_size */
		13,
		19
	},
	{					/* m_point */
		6,
		17
	},
	{					/* m_bg[] */
		0x00000000, 0x000000e0, 0x000000e0, 0x000000e0,
		0x000000e0, 0x000000e0, 0x00000ce6, 0x00000ffe,
		0x000007fc, 0x000007fc, 0x000003f8, 0x000003f8,
		0x000001f0, 0x000001f0, 0x000000e0, 0x000000e0,
		0x00000040, 0x00000040, 0x00000000, 0x00000000,
		0x00000000, 0x00000000, 0x00000000, 0x00000000,
		0x00000000, 0x00000000, 0x00000000, 0x00000000,
		0x00000000, 0x00000000, 0x00000000, 0x00000000
	},
	{					/* m_fg[] */
		0x000001f0, 0x00000110, 0x00000110, 0x00000110,
		0x00000110, 0x00001f1f, 0x00001319, 0x00001001,
		0x00001803, 0x00000802, 0x00000c06, 0x00000404,
		0x0000060c, 0x00000208, 0x00000318, 0x00000110,
		0x000001b0, 0x000000a0, 0x000000e0, 0x00000000,
		0x00000000, 0x00000000, 0x00000000, 0x00000000,
		0x00000000, 0x00000000, 0x00000000, 0x00000000,
		0x00000000, 0x00000000, 0x00000000, 0x00000000
	},
	C_BLACK,				/* m_bcolr */
	C_WHITE					/* m_fcolr */
};
#endif
#else  NOT MAIN
extern	mouse	G_mglbl;
#endif MAIN

/*
 * The global colour map table.
 */
COMMON	struct	colmap	G_cmt;

/*
 * Pointer to the colour map table for the window currently drawn in.
 */
COMMON	struct	colmap	*G_ccmtp;

/*
 * The global font map table.
 */
COMMON	short		G_fmtflg;	/* flag saying if other than standard table */

COMMON	struct	fontmap	G_fmt;

/*
 * Structure used to initialize the WDI.
 */
#ifdef MAIN
config	G_cf = {
	{				/* cf_scsz */
		SCXSIZE,
		SCYSIZE
	},
	ROW_ORG,			/* cf_rorg */
	COL_ORG,			/* cf_corg */
	MEM_WIDTH,			/* cf_mwidth */
	BITPPIX,			/* cf_bppix */
	NOTDEF,				/* cf_colrs */
	{				/* cf_msav */
		MOUSXCOORD,
		MOUSYCOORD
	},
	{				/* cf_wrk */
		{
			WRKXCOORD,
			WRKYCOORD
		},
		{
			WRKXSIZE,
			WRKYSIZE
		}
	},
	DLWIDTH,			/* cf_brdw */
	SBOXSIZE,			/* cf_sbsz */
	LBOXSIZE,			/* cf_lbsz */
	{				/* cf_mpos */
		IMPOSX,
		IMPOSY
	},
	{			/* pointers to border box bitmaps */
		&bx_bclos[0],		/* cf_clos */
		&bx_bmove[0],		/* cf_move */
		&bx_bsize[0],		/* cf_size */
		&bx_buscr[0],		/* cf_uscr */
		&bx_bdscr[0],		/* cf_dscr */
		&bx_blscr[0],		/* cf_lscr */
		&bx_brscr[0]		/* cf_rscr */
	},
	{			/* hardware addresses */
		NULL,			/* cf_areg */
		NULL,			/* cf_sreg */
		NULL,			/* cf_creg */
		NULL,			/* cf_drd */
		NULL			/* cf_dstat */
	}
};
#else  NOT MAIN
extern	config	G_cf;
#endif MAIN

/*
 * Structure containing parameters read from an external file.
 */
COMMON	struct	extdata	G_param;

/*
 * The defrault palette data.
 * Each row below contains the intensity of red, green, and blue, respectively
 * for each palette address.
 */
#ifdef MAIN
unsigned char	G_paldata[3*256] = {
#ifdef SCA	
	0, 0, 0,		/* colour index 0 */
	255, 0, 0,		/* colour index 1 */
	0, 255, 0,		/* colour index 2 */
	255, 255, 0,		/* colour index 3 */
	0, 0, 255,		/* colour index 4 */
	255, 0, 255,		/* colour index 5 */
	0, 255, 255,		/* colour index 6 */
	255, 255, 255,		/* colour index 7 */
	255, 219, 36,		/* colour index 8 */
	219, 146, 36,		/* colour index 9 */
	255, 146, 36,		/* colour index 10 */
	36, 146, 0,		/* colour index 11 */
	146, 219, 109,		/* colour index 12 */
	109, 146, 219,		/* colour index 13 */
	94, 94, 94,		/* colour index 14 */
	174, 174, 174,		/* colour index 15 */
	0, 0, 0,		/* colour index 16 */
	0, 0, 0,		/* colour index 17 */
	0, 0, 0,		/* colour index 18 */
	0, 0, 0,		/* colour index 19 */
	0, 0, 0,		/* colour index 20 */
	0, 0, 0,		/* colour index 21 */
	0, 0, 0,		/* colour index 22 */
	0, 0, 0,		/* colour index 23 */
	0, 0, 0,		/* colour index 24 */
	0, 0, 0,		/* colour index 25 */
	0, 0, 0,		/* colour index 26 */
	0, 0, 0,		/* colour index 27 */
	0, 0, 0,		/* colour index 28 */
	0, 0, 0,		/* colour index 29 */
	0, 0, 0,		/* colour index 30 */
	0, 0, 0,		/* colour index 31 */
#else
	0, 0, 0,		/* colour index 0 */
	255, 255, 255,		/* colour index 1 */
	255, 0, 0,		/* colour index 2 */
	0, 255, 0,		/* colour index 3 */
	0, 0, 255,		/* colour index 4 */
	0, 255, 255,		/* colour index 5 */
	255, 0, 255,		/* colour index 6 */
	255, 255, 0,		/* colour index 7 */
	255, 135, 15,		/* colour index 8 */
	135, 255, 15,		/* colour index 9 */
	15, 255, 135,		/* colour index 10 */
	15, 135, 255,		/* colour index 11 */
	135, 15, 255,		/* colour index 12 */
	255, 15, 135,		/* colour index 13 */
	255, 109, 182,		/* colour index 14 */
	182, 182, 182,		/* colour index 15 */
	31, 31, 31,		/* colour index 16 */
	255, 255, 255,		/* colour index 17 */
	255, 31, 31,		/* colour index 18 */
	31, 255, 31,		/* colour index 19 */
	31, 31, 255,		/* colour index 20 */
	31, 255, 255,		/* colour index 21 */
	255, 31, 255,		/* colour index 22 */
	255, 255, 31,		/* colour index 23 */
	255, 151, 47,		/* colour index 24 */
	151, 255, 47,		/* colour index 25 */
	47, 255, 151,		/* colour index 26 */
	47, 151, 255,		/* colour index 27 */
	151, 47, 255,		/* colour index 28 */
	255, 47, 151,		/* colour index 29 */
	116, 116, 116,		/* colour index 30 */
	185, 185, 185,		/* colour index 31 */
#endif
	63, 63, 63,		/* colour index 32 */
	255, 255, 255,		/* colour index 33 */
	255, 63, 63,		/* colour index 34 */
	63, 255, 63,		/* colour index 35 */
	63, 63, 255,		/* colour index 36 */
	63, 255, 255,		/* colour index 37 */
	255, 63, 255,		/* colour index 38 */
	255, 255, 63,		/* colour index 39 */
	255, 167, 79,		/* colour index 40 */
	167, 255, 79,		/* colour index 41 */
	79, 255, 167,		/* colour index 42 */
	79, 167, 255,		/* colour index 43 */
	167, 79, 255,		/* colour index 44 */
	255, 79, 167,		/* colour index 45 */
	137, 137, 137,		/* colour index 46 */
	195, 195, 195,		/* colour index 47 */
	95, 95, 95,		/* colour index 48 */
	255, 255, 255,		/* colour index 49 */
	255, 95, 95,		/* colour index 50 */
	95, 255, 95,		/* colour index 51 */
	95, 95, 255,		/* colour index 52 */
	95, 255, 255,		/* colour index 53 */
	255, 95, 255,		/* colour index 54 */
	255, 255, 95,		/* colour index 55 */
	255, 183, 111,		/* colour index 56 */
	183, 255, 111,		/* colour index 57 */
	111, 255, 183,		/* colour index 58 */
	111, 183, 255,		/* colour index 59 */
	183, 111, 255,		/* colour index 60 */
	255, 111, 183,		/* colour index 61 */
	158, 158, 158,		/* colour index 62 */
	206, 206, 206,		/* colour index 63 */
	127, 127, 127,		/* colour index 64 */
	255, 255, 255,		/* colour index 65 */
	255, 127, 127,		/* colour index 66 */
	127, 255, 127,		/* colour index 67 */
	127, 127, 255,		/* colour index 68 */
	127, 255, 255,		/* colour index 69 */
	255, 127, 255,		/* colour index 70 */
	255, 255, 127,		/* colour index 71 */
	255, 199, 143,		/* colour index 72 */
	199, 255, 143,		/* colour index 73 */
	143, 255, 199,		/* colour index 74 */
	143, 199, 255,		/* colour index 75 */
	199, 143, 255,		/* colour index 76 */
	255, 143, 199,		/* colour index 77 */
	180, 180, 180,		/* colour index 78 */
	217, 217, 217,		/* colour index 79 */
	159, 159, 159,		/* colour index 80 */
	255, 255, 255,		/* colour index 81 */
	255, 159, 159,		/* colour index 82 */
	159, 255, 159,		/* colour index 83 */
	159, 159, 255,		/* colour index 84 */
	159, 255, 255,		/* colour index 85 */
	255, 159, 255,		/* colour index 86 */
	255, 255, 159,		/* colour index 87 */
	255, 215, 175,		/* colour index 88 */
	215, 255, 175,		/* colour index 89 */
	175, 255, 215,		/* colour index 90 */
	175, 215, 255,		/* colour index 91 */
	215, 175, 255,		/* colour index 92 */
	255, 175, 215,		/* colour index 93 */
	201, 201, 201,		/* colour index 94 */
	228, 228, 228,		/* colour index 95 */
	191, 191, 191,		/* colour index 96 */
	255, 255, 255,		/* colour index 97 */
	255, 191, 191,		/* colour index 98 */
	191, 255, 191,		/* colour index 99 */
	191, 191, 255,		/* colour index 100 */
	191, 255, 255,		/* colour index 101 */
	255, 191, 255,		/* colour index 102 */
	255, 255, 191,		/* colour index 103 */
	255, 231, 207,		/* colour index 104 */
	231, 255, 207,		/* colour index 105 */
	207, 255, 231,		/* colour index 106 */
	207, 231, 255,		/* colour index 107 */
	231, 207, 255,		/* colour index 108 */
	255, 207, 231,		/* colour index 109 */
	222, 222, 222,		/* colour index 110 */
	238, 238, 238,		/* colour index 111 */
	223, 223, 223,		/* colour index 112 */
	255, 255, 255,		/* colour index 113 */
	255, 223, 223,		/* colour index 114 */
	223, 255, 223,		/* colour index 115 */
	223, 223, 255,		/* colour index 116 */
	223, 255, 255,		/* colour index 117 */
	255, 223, 255,		/* colour index 118 */
	255, 255, 223,		/* colour index 119 */
	255, 247, 239,		/* colour index 120 */
	247, 255, 239,		/* colour index 121 */
	239, 255, 247,		/* colour index 122 */
	239, 247, 255,		/* colour index 123 */
	247, 239, 255,		/* colour index 124 */
	255, 239, 247,		/* colour index 125 */
	244, 244, 244,		/* colour index 126 */
	249, 249, 249,		/* colour index 127 */
	0, 0, 0,		/* colour index 128 */
	255, 255, 255,		/* colour index 129 */
	255, 0, 0,		/* colour index 130 */
	0, 255, 0,		/* colour index 131 */
	0, 0, 255,		/* colour index 132 */
	0, 255, 255,		/* colour index 133 */
	255, 0, 255,		/* colour index 134 */
	255, 255, 0,		/* colour index 135 */
	240, 120, 0,		/* colour index 136 */
	120, 240, 0,		/* colour index 137 */
	0, 240, 120,		/* colour index 138 */
	0, 120, 240,		/* colour index 139 */
	120, 0, 240,		/* colour index 140 */
	240, 0, 120,		/* colour index 141 */
	79, 79, 79,		/* colour index 142 */
	159, 159, 159,		/* colour index 143 */
	0, 0, 0,		/* colour index 144 */
	224, 224, 224,		/* colour index 145 */
	224, 0, 0,		/* colour index 146 */
	0, 224, 0,		/* colour index 147 */
	0, 0, 224,		/* colour index 148 */
	0, 224, 224,		/* colour index 149 */
	224, 0, 224,		/* colour index 150 */
	224, 224, 0,		/* colour index 151 */
	208, 104, 0,		/* colour index 152 */
	104, 208, 0,		/* colour index 153 */
	0, 208, 104,		/* colour index 154 */
	0, 104, 208,		/* colour index 155 */
	104, 0, 208,		/* colour index 156 */
	208, 0, 104,		/* colour index 157 */
	69, 69, 69,		/* colour index 158 */
	138, 138, 138,		/* colour index 159 */
	0, 0, 0,		/* colour index 160 */
	192, 192, 192,		/* colour index 161 */
	192, 0, 0,		/* colour index 162 */
	0, 192, 0,		/* colour index 163 */
	0, 0, 192,		/* colour index 164 */
	0, 192, 192,		/* colour index 165 */
	192, 0, 192,		/* colour index 166 */
	192, 192, 0,		/* colour index 167 */
	176, 88, 0,		/* colour index 168 */
	88, 176, 0,		/* colour index 169 */
	0, 176, 88,		/* colour index 170 */
	0, 88, 176,		/* colour index 171 */
	88, 0, 176,		/* colour index 172 */
	176, 0, 88,		/* colour index 173 */
	58, 58, 58,		/* colour index 174 */
	117, 117, 117,		/* colour index 175 */
	0, 0, 0,		/* colour index 176 */
	160, 160, 160,		/* colour index 177 */
	160, 0, 0,		/* colour index 178 */
	0, 160, 0,		/* colour index 179 */
	0, 0, 160,		/* colour index 180 */
	0, 160, 160,		/* colour index 181 */
	160, 0, 160,		/* colour index 182 */
	160, 160, 0,		/* colour index 183 */
	144, 72, 0,		/* colour index 184 */
	72, 144, 0,		/* colour index 185 */
	0, 144, 72,		/* colour index 186 */
	0, 72, 144,		/* colour index 187 */
	72, 0, 144,		/* colour index 188 */
	144, 0, 72,		/* colour index 189 */
	48, 48, 48,		/* colour index 190 */
	96, 96, 96,		/* colour index 191 */
	0, 0, 0,		/* colour index 192 */
	128, 128, 128,		/* colour index 193 */
	128, 0, 0,		/* colour index 194 */
	0, 128, 0,		/* colour index 195 */
	0, 0, 128,		/* colour index 196 */
	0, 128, 128,		/* colour index 197 */
	128, 0, 128,		/* colour index 198 */
	128, 128, 0,		/* colour index 199 */
	112, 56, 0,		/* colour index 200 */
	56, 112, 0,		/* colour index 201 */
	0, 112, 56,		/* colour index 202 */
	0, 56, 112,		/* colour index 203 */
	56, 0, 112,		/* colour index 204 */
	112, 0, 56,		/* colour index 205 */
	37, 37, 37,		/* colour index 206 */
	74, 74, 74,		/* colour index 207 */
	0, 0, 0,		/* colour index 208 */
	96, 96, 96,		/* colour index 209 */
	96, 0, 0,		/* colour index 210 */
	0, 96, 0,		/* colour index 211 */
	0, 0, 96,		/* colour index 212 */
	0, 96, 96,		/* colour index 213 */
	96, 0, 96,		/* colour index 214 */
	96, 96, 0,		/* colour index 215 */
	80, 40, 0,		/* colour index 216 */
	40, 80, 0,		/* colour index 217 */
	0, 80, 40,		/* colour index 218 */
	0, 40, 80,		/* colour index 219 */
	40, 0, 80,		/* colour index 220 */
	80, 0, 40,		/* colour index 221 */
	27, 27, 27,		/* colour index 222 */
	53, 53, 53,		/* colour index 223 */
	0, 0, 0,		/* colour index 224 */
	64, 64, 64,		/* colour index 225 */
	64, 0, 0,		/* colour index 226 */
	0, 64, 0,		/* colour index 227 */
	0, 0, 64,		/* colour index 228 */
	0, 64, 64,		/* colour index 229 */
	64, 0, 64,		/* colour index 230 */
	64, 64, 0,		/* colour index 231 */
	48, 24, 0,		/* colour index 232 */
	24, 48, 0,		/* colour index 233 */
	0, 48, 24,		/* colour index 234 */
	0, 24, 48,		/* colour index 235 */
	24, 0, 48,		/* colour index 236 */
	48, 0, 24,		/* colour index 237 */
	16, 16, 16,		/* colour index 238 */
	32, 32, 32,		/* colour index 239 */
	0, 0, 0,		/* colour index 240 */
	32, 32, 32,		/* colour index 241 */
	32, 0, 0,		/* colour index 242 */
	0, 32, 0,		/* colour index 243 */
	0, 0, 32,		/* colour index 244 */
	0, 32, 32,		/* colour index 245 */
	32, 0, 32,		/* colour index 246 */
	32, 32, 0,		/* colour index 247 */
	16, 8, 0,		/* colour index 248 */
	8, 16, 0,		/* colour index 249 */
	0, 16, 8,		/* colour index 250 */
	0, 8, 16,		/* colour index 251 */
	8, 0, 16,		/* colour index 252 */
	16, 0, 8,		/* colour index 253 */
	6, 6, 6,		/* colour index 254 */
	11, 11, 11		/* colour index 255 */
};
#else  NOT MAIN
extern	unsigned char	G_paldata[];
#endif MAIN

/*
 * Structure containing keyboard data describing the nationality of the
 * keyboard.
 * The default is a US ASCII keyboard.
 */
#ifdef MAIN
struct	kbdata	G_kbd = {
	KT_US,		/* kt_nat */
	'a',		/* kt_minlk */
	'z'		/* kt_maxlk */
};
#else  NOT MAIN
extern	struct	kbdata	G_kbd;
#endif MAIN

/*
 * Data for the screen dim feature.
 */
#ifdef MAIN
struct	dimscr G_dim = {
	0,		/* dcs_time */
	0,		/* dcs_cnt */
	NO,		/* dcs_dim */
	MAXWINS,	/* dcs_wn */
	0		/* dcs_shft */
};
#else  NOT MAIN
extern	struct	dimscr	G_dim;
#endif MAIN

/*
 * Work area used for different purposes.
 */
COMMON	union	wrkarea	G_work;



















