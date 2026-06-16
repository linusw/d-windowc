/* wstat_.c */

/*
 * F77 function used to get the status of a window.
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
wstat_(fd, wdt, eno)
int		*fd;		/* file descriptor */
Register int	*wdt;		/* pointer to window data array */
int		*eno;		/* error number */
{
	int		rstat;		/* return status */
	struct	windat	wd;		/* structure used to obtain window data */
	extern	int	errno;

	if ((rstat = WINSTAT(*fd, &wd)) != 0) {
		*eno = errno = -rstat;
		return(-1);
	}
	*(wdt + 0) = wd.wd_vxorg;
	*(wdt + 1) = wd.wd_vyorg;
	*(wdt + 2) = wd.wd_vxsz;
	*(wdt + 3) = wd.wd_vysz;
	*(wdt + 4) = wd.wd_wxorg;
	*(wdt + 5) = wd.wd_wyorg;
	*(wdt + 6) = wd.wd_wxsz;
	*(wdt + 7) = wd.wd_wysz;
	*(wdt + 8) = wd.wd_bbcol;
	*(wdt + 9) = wd.wd_bfcol;
	*(wdt + 10) = wd.wd_wbcol;
	*(wdt + 11) = wd.wd_wfcol;
	*(wdt + 12) = wd.wd_imsk;
	*(wdt + 13) = wd.wd_bord;
	*(wdt + 14) = wd.wd_symb;
	*(wdt + 15) = wd.wd_box;
	*(wdt + 16) = wd.wd_flags;
	*(wdt + 17) = wd.wd_ttyp;
	*(wdt + 18) = wd.wd_tflgs;
	*(wdt + 19) = wd.wd_clsig;
	*(wdt + 20) = wd.wd_chsig;
	*(wdt + 21) = wd.wd_tsig;
	*(wdt + 22) = wd.wd_ntsig;

	return(0);
}	/* end of wstat_() */
