/* mpnt.c */

/* 1986-10-07, Peter Andersson, Dataindustrier DIAB AB */

/*
 * Function to change the layout of the mouse pointer.
 */

#include	<tvdi.h>
#include	<h/acrtc.h>
#include	<h/config.h>
#include	<h/defs.h>
#include	<h/types.h>
#include	<h/globals.h>

#ifdef NOREGS
#define Register /* */
#else
#define Register register
#endif NOREGS

int
v_mpnt(mpp)
Register mouse	*mpp;	/* layout of new mouse pointer */
{
	Register imouse	*mpdp;	/* pointer to area to store new mouse pointer */
	Register word	*dpfg;	/* pointer to destination foreground bitmap */
	Register word	*dpbg;	/* pointer to destination background bitmap */
	dword		*spfg;	/* pointer to source foreground bitmap */
	dword		*spbg;	/* pointer to source background bitmap */
	Register int	i;	/* counter */
	Register word	mask;	/* mask */

	/*
	 * Check if the values are legal.
	 */
	if (mpp->m_size.s_x <= 0 || mpp->m_size.s_x > 32 ||
	    mpp->m_size.s_y <= 0 || mpp->m_size.s_y > 32 ||
	    mpp->m_point.p_x < 0 || mpp->m_point.p_x >= mpp->m_size.s_x ||
	    mpp->m_point.p_y < 0 || mpp->m_point.p_y >= mpp->m_size.s_y) {
		return(V_ILPARA);	/* illegal parameters */
	}

	/*
	 * Copy the mouse pointer layout data.
	 */
	mpdp = &gt_mpd;
	mpdp->im_size.s_x = mpp->m_size.s_x;
	mpdp->im_size.s_y = mpp->m_size.s_y;
	mpdp->im_point.p_x = mpp->m_point.p_x;
	mpdp->im_point.p_y = mpp->m_point.p_y;
	mpdp->im_bcol = (*gt_trcol)(mpp->m_bcolr);
	mpdp->im_fcol = (*gt_trcol)(mpp->m_fcolr);

	/*
	 * Copy the foreground and background bitmaps, but first clear the
	 * destination bitmaps.
	 */
	dpfg = &mpdp->im_fg[0];
	dpbg = &mpdp->im_bg[0];
	i = 4 * PRAMHEIGHT;
	do {
		*dpfg++ = 0;
		*dpbg++ = 0;
	} while (--i > 0);

	/*
	 * Set bits outside the area occupied by the mouse pointer must be
	 * cleared.
	 */
	mask = ~0;
	if (mpdp->im_size.s_x < PRAMWIDTH) {
		mask >>= PRAMWIDTH - mpdp->im_size.s_x;
	}
	spfg = &mpp->m_fg[0];
	spbg = &mpp->m_bg[0];
	dpfg = &mpdp->im_fg[0];
	dpbg = &mpdp->im_bg[0];
	i = mpdp->im_size.s_y;
	do {
		*dpfg++ = (word)(*spfg++) & mask;
		*dpbg++ = (word)(*spbg++) & mask;
	} while (--i > 0);

	/*
	 * If necessary copy the most significant bits of the bitmap.
	 */
	if (mpdp->im_size.s_x > PRAMWIDTH) {
		if (mpdp->im_size.s_x < 2 * PRAMWIDTH) {
			mask >>= 2 * PRAMWIDTH - mpdp->im_size.s_x;
		}
		spfg = &mpp->m_fg[0];
		spbg = &mpp->m_bg[0];
		dpfg = &mpdp->im_fg[2*PRAMHEIGHT];
		dpbg = &mpdp->im_bg[2*PRAMHEIGHT];
		i = mpdp->im_size.s_y;
		do {
			*dpfg++ = Hiword(*spfg++) & mask;
			*dpbg++ = Hiword(*spbg++) & mask;
		} while (--i > 0);
	}

	/*
	 * Show the new mouse pointer.
	 */
#ifdef BLINK
	v_offblnk();
#endif BLINK
	v_mpoff();
	v_mpon();
#ifdef BLINK
	v_onblnk();
#endif BLINK

	return(0);
}	/* end of v_mpnt() */
