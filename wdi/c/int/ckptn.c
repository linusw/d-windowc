/* ckptn.c */

/* 1986-10-13, Peter Andersson, Dataindustrier DIAB AB */

/*
 * This function checks if all bits in the pattern RAM for a window is cleared
 * or set and if so set flags to indicate this.
 */

#include	<wdi.h>
#include	<h/defs.h>
#include	<h/types.h>

#ifdef NOREGS
#define Register /* */
#else
#define Register register
#endif NOREGS

void
v_ckptn(wsp)
Register iwindow *wsp;	/* pointer to internal window status */
{
	Register	word	clrmask;	/* used to check if all bits cleared */
	Register	word	setmask;	/* used to check if all bits set */
	Register	int	n;		/* counter */
	Register	word	mask;		/* used to extract the interesting bits */
	Register	word	*ptnp;		/* pointer into pattern RAM */
	static	 const	word	leftmask[16] = {
		0xffff, 0xfffe, 0xfffc, 0xfff8,
		0xfff0, 0xffe0, 0xffc0, 0xff80,
		0xff00, 0xfe00, 0xfc00, 0xf800,
		0xf000, 0xe000, 0xc000, 0x8000
	};
	static	 const	word	rightmask[16] = {
		0x0001, 0x0003, 0x0007, 0x000f,
		0x001f, 0x003f, 0x007f, 0x00ff,
		0x01ff, 0x03ff, 0x07ff, 0x0fff,
		0x1fff, 0x3fff, 0x7fff, 0xffff
	};

	n = wsp->iw_pep.p_y - wsp->iw_psp.p_y;
	ptnp = &wsp->iw_pattrn[wsp->iw_psp.p_y];
	clrmask = 0;
	setmask = ~0;
	do {
		clrmask |= *ptnp;
		setmask &= *ptnp++;
	} while (--n >= 0);
	wsp->iw_stat &= ~(PTNCLR | PTNSET);
	mask = leftmask[wsp->iw_psp.p_x] & rightmask[wsp->iw_pep.p_x];
	if ((mask & clrmask) == 0) {
		wsp->iw_stat |= PTNCLR;		/* all bits cleared */
	}
	else if ((mask & setmask) == mask) {
		wsp->iw_stat |= PTNSET;		/* all bits set */
	}

	return;
}	/* end of v_ckptn() */
