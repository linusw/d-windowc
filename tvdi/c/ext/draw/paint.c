/* paint.c */

/* 1986-10-08, Peter Andersson, Dataindustrier DIAB AB */

/*
 * Paint starting at the specified position.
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


/*
 * Paint FIFO.
 */
#define		PAINTBSZ	256		/* size of paint FIFO buffer */
static	word	Fifo[3*PAINTBSZ];


int
v_paint(x, y, edgc, eflg)
Register int	x;	/* x coordinate of starting point */
Register int	y;	/* y coordinate of starting point */
col_t		edgc;	/* edge colour */
int		eflg;	/* edge colour flag */
{
	Register volatile word	  *cmdreg;	/* pointer to command register of ACRTC */
	Register	  trmstat *tsp;		/* pointer to internal terminal status */
	Register	  word	  stat;		/* ACRTC status flags */
	Register	  short	  fullflag;	/* paint FIFO full flag */
	Register	  word	  *pfp;		/* pointer to next paint FIFO entry */
	Register	  word	  *pflastp;	/* pointer beyond last paint data item in FIFO */
/*****************************/
	static	 volatile int	  delay;
/*****************************/

	tsp = &gt_ts;

	if (eflg == 0) {
		eflg = E_EDG;
	}
	else {
		eflg = E_NEDG;
	}

	if ((gt_draw.ds_flags & DS_DRRDY) == 0) {
		v_drwfix();
	}
	if ((gt_draw.ds_flags & DS_CPTN) == 0) {
		v_fixcp();
	}

	/*
	 * Set up the ACRTC.
	 */
	cmdreg = Gcaddr();
	Accwempty();
	Awtcmd(Wpr(RN_EDG), cmdreg);		/* edge colour */
	Awtcmd((*gt_trcol)(edgc), cmdreg);
	Accwempty();
	Accrempty(stat);		/* empty the read FIFO */

	/*
	 * Paint overrides the bitplane mask. Use the
	 * unmasked colours.
	 */
	Awtcmd(Wpr(RN_CL0), cmdreg);
	Awtcmd(tsp->t_tbcol, cmdreg);
	Awtcmd(Wpr(RN_CL1), cmdreg);
	Awtcmd(tsp->t_tfcol, cmdreg);

	/*
	 * This loop paints an area completely.
	 */
	fullflag = NO;
	pfp = &Fifo[0];
	*pfp = x;
	*(pfp + 1) = y;
	*(pfp + 2) = tsp->t_prc0;
	pflastp = pfp + 3;
	while (fullflag == NO && pfp != pflastp) {
		Accwempty();
		Awtcmd(Amove(), cmdreg);
		Awtcmd(*pfp, cmdreg);
		Awtcmd(*(pfp + 1), cmdreg);
		Awtcmd(Wpr(RN_PRC0), cmdreg);
		Awtcmd(*(pfp + 2), cmdreg);
		Awtcmd(Paint(eflg, AR_DCON), cmdreg);

		do {
/***************************************************************/
			for (delay = 0 ; delay < 20 ; delay++) ;
/***************************************************************/
			stat = Inw(Gsaddr());
			if (stat & SR_RFR) {
				if (fullflag != NO) {
					pflastp = &Fifo[0];
				}
				*pflastp = Rdfifo();
				*(pflastp + 1) = Rdfifo();
				*(pflastp + 2) = Rdfifo();
				pflastp += 3;
				if (pflastp >= &Fifo[3*PAINTBSZ]) {
					pflastp = &Fifo[0];
				}
				if (pflastp == pfp) {
					fullflag = YES;
				}
			}
		} while ((stat & SR_CED) == 0);
		pfp += 3;
		if (pfp >= &Fifo[3*PAINTBSZ]) {
			pfp = &Fifo[0];
		}
	}

	/*
	 * Restore the colour registers.
	 */
	Awtcmd(Wpr(RN_CL0), cmdreg);
	Awtcmd(tsp->t_mtbcol, cmdreg);
	Awtcmd(Wpr(RN_CL1), cmdreg);
	Awtcmd(tsp->t_mtfcol, cmdreg);

	return(DRW_OK);
}	/* end of v_paint() */
