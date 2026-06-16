/* dwincmac.h */

/*
 * This file contains macros to access the D-WindowC window handler.
 */

/* 1986-02-17, Peter Andersson, Dataindustrier DIAB AB */



#define		WIOC		('w' << 8)

/*
 * I/O-control read.
 */
#define	IOCR(fd,bp,bc,code)	dnix(F_IOCR,fd,bp,bc,code,0,0,0)

/*
 * Enable window mode.
 */
#define		WIOON		(WIOC | 96)
#define		WINON(fd)	IOCR(fd,(char *)0,0,WIOON)

/*
 * Disable window mode.
 */
#define		WIOOFF		(WIOC | 97)
#define		WINOFF(fd)	IOCR(fd,(char *)0,0,WIOOFF)

/*
 * Create a window.
 */
#define		WIOCREAT	(WIOC | 98)
#define		WINCREAT(fd,bp)	IOCR(fd,bp,sizeof(struct windat),WIOCREAT)

#ifdef PICTINT

/*
 * Create a "Picture Window".
 */
#define		WIOPCREAT	 (WIOC | 99)
#define		WINPCREAT(fd,bp) IOCR(fd,bp,sizeof(struct pwindat),WIOPCREAT)

#endif PICTINT

/*
 * Alter a window.
 */
#define		WIOALTER	(WIOC | 100)
#define		WINALTER(fd,bp)	IOCR(fd,bp,sizeof(struct waltdat),WIOALTER)

/*
 * Move window to top level.
 */
#define		WIOLEVEL	(WIOC | 101)
#define		WINLEVEL(fd)	IOCR(fd,(char *)0,0,WIOLEVEL)

/*
 * Get window status.
 */
#define		WIOSTAT		(WIOC | 102)
#define		WINSTAT(fd,bp)	IOCR(fd,bp,sizeof(struct windat),WIOSTAT)

/*
 * Insert a window header.
 */
#define		WIOHEAD		(WIOC | 103)
#define		WINHEAD(fd,bp)	IOCR(fd,bp,sizeof(struct headata),WIOHEAD)

/*
 * Define an icon.
 */
#define		WIOICON		(WIOC | 104)
#define		WINICON(fd,bp)	IOCR(fd,bp,sizeof(struct icondat),WIOICON)

/*
 * Remove all icons.
 */
#define		WIORMIC		(WIOC | 105)
#define		WINRMIC(fd)	IOCR(fd,(char *)0,0,WIORMIC)

/*
 * Remove one icon.
 */
#define		WIORM1IC	(WIOC | 106)
#define		WINRM1IC(fd,bp)	IOCR(fd,bp,sizeof(int),WIORM1IC)

/*
 * Change window flags.
 */
#define		WIOFLGS		(WIOC | 107)
#define		WINFLGS(fd,bp)	IOCR(fd,bp,sizeof(struct flgdata),WIOFLGS)

/*
 * Define a new mouse pointer layout.
 */
#define		WIOMPNT		(WIOC | 108)
#define		WINMPNT(fd,bp)	IOCR(fd,bp,sizeof(struct mousdat),WIOMPNT)

/*
 * Test if window mode enabled.
 */
#define		WIOTEST		(WIOC | 109)
#define		WINTEST(fd)	IOCR(fd,(char *)0,0,WIOTEST)

/*
 * Get number of open and created windows.
 */
#define		WIOCNT		(WIOC | 110)
#define		WINCNT(fd,bp)	IOCR(fd,bp,sizeof(struct opnstat),WIOCNT)

/*
 * Change the background pattern.
 */
#define		WIOCHBG		(WIOC | 111)
#define		WINCHBG(fd,bp)	IOCR(fd,bp,sizeof(struct bgdata),WIOCHBG)

/*
 * Change colour map table.
 */
#define		WIOCMAP		(WIOC | 112)
#define		WINCCMT(fd,bp)	IOCR(fd,bp,sizeof(struct colmap),WIOCMAP)

/*
 * Change font map table.
 */
#define		WIOFMAP		(WIOC | 113)
#define		WINCFMT(fd,bp)	IOCR(fd,bp,sizeof(struct fontmap),WIOFMAP)

/*
 * Restore screen.
 */
#define		WIORSTOR	(WIOC | 114)
#define		WINRSTOR(fd)	IOCR(fd,(char *)0,0,WIORSTOR)

/*
 * Write palette table.
 */
#define		WIOWPAL		(WIOC | 115)
#define		WINWPAL(fd,bp)	IOCR(fd,bp,3*256*sizeof(unsigned char),WIOWPAL)

/*
 * Read palette table.
 */
#define		WIORPAL		(WIOC | 116)
#define		WINRPAL(fd,bp)	IOCR(fd,bp,3*256*sizeof(unsigned char),WIORPAL)

/*
 * Set up keyboard signal.
 */
#define		WIOKSIG		(WIOC | 117)
#define		WINKSIG(fd,bp)	IOCR(fd,bp,sizeof(int),WIOKSIG)

/*
 * Test if it is a window handler.
 */
#define		WIOHTST		(WIOC | 118)
#define		WINHTST(fd)	IOCR(fd,(char *)0,0,WIOHTST)

/*
 * Enable window as log window.
 */
#define		WIOELOG		(WIOC | 119)
#define		WINELOG(fd)	IOCR(fd,(char *)0,0,WIOELOG)

/*
 * Disable window as log window.
 */
#define		WIODLOG		(WIOC | 120)
#define		WINDLOG(fd)	IOCR(fd,(char *)0,0,WIODLOG)

/*
 * Set window "size hint".
 */
#define		WIOSZREL	(WIOC | 121)
#define		WINSZREL(fd,bp)	IOCR(fd,bp,sizeof(struct wszrel),WIOSZREL)

/*
 * Top row function key programming.
 */
#define		WIOFNKEY		(WIOC | 122)
#define		WINFNKEY(fd,bp,sz)	IOCR(fd,bp,sz,WIOFNKEY)
