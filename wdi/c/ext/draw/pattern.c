/* pattern.c */

/* 1985-09-16, Peter Andersson, Dataindustrier DIAB AB */

/*
 * Set up the pattern for the window currently drawn into.
 */

#include	<wdi.h>
#include	<wdidraw.h>
#include	<h/acrtc.h>
#include	<h/defs.h>
#include	<h/types.h>
#include	<h/globals.h>

#ifdef NOREGS
#define Register /* */
#else
#define Register register
#endif NOREGS

int
v_pattern(start, n, bp)
Register int	start;	/* first pattern word to modify */
Register int	n;	/* number of pattern words to modify */
Register word	*bp;	/* pointer to new pattern */
{
	Register word	 *ptnp;	/* pointer to destination for pattern */

	/*
	 * Check that the given parameters are legal.
	 */
	if (start < 0 || n < 0 || start + n > WD_YPSIZ) {
		return(DRW_ERR);	/* illegal parameter(s) */
	}

	/*
	 * The parameters are legal.
	 */
	ptnp = &Gv_draw.ds_wsp->iw_pattrn[start];
	while (--n >= 0) {
		*ptnp++ = *bp++;
	}
	v_ckptn(Gv_draw.ds_wsp);
	if (Gv_draw.ds_flags & DS_CPTN) {
		v_wptnram(0, PRAMHEIGHT, &Gv_draw.ds_wsp->iw_pattrn[0]);
	}

	return(DRW_OK);
}	/* end of v_pattern() */
