/* dpilib.c */

/*
 * This file contains functions to handle the interpretation of pictures.
 */

/* 1986-03-11, Peter Andersson, Dataindustrier DIAB AB */

/*
 * Functions in this file:
 *	i_init()
 *	i_calcstat()
 *	i_interprete()
 *	interprete()
 *	makeprim()
 *	evaltexpr()
 *	evalexpr()
 *	evalcoord()
 *	adjmodif()
 *	invmod()
 */

#include	<math.h>
#include	<picture.h>
#include	"../h/types.h"

#define	ROUND(x)	{ if ((x) >= 0.0) { (x) += 0.5; } else { (x) -= 0.5; } }

#ifdef NOREGS
#define Register /* */
#else
#define Register register
#endif NOREGS



/*
 * Initialize the Picture Interpreter.
 */

static	int	Cols;		/* number of colours */
static	double	Fcols;		/* as above but in floating point */
static	int	Fonts;		/* number of character fonts */
static	double	Ffonts;		/* as above but in floating point */

i_init(colors, fonts)
int	colors;		/* number of different colours */
int	fonts;		/* number of different character fonts */
{
	Cols = colors;
	Fcols = (double)colors;
	Fonts = fonts;
	Ffonts = (double)fonts;

	return;
}	/* end of i_init() */



/*
 * This function computes the pixel coordinates and the attributes from the
 * floating point values for the primitives in the static part of the picture.
 */

i_calcstat(width, height, statp, size)
int		width;		/* width of the screen in unit of pixles */
int		height;		/* height of the screen in unit of pixels */
Register char	*statp;		/* pointer to start of static area of picture */
int		size;		/* size of static area (bytes) */
{
	Register int	val;		/* calculated value */
	Register int	tmp;		/* temporary */
	Register double	*valp;		/* pointer to string values */
	int		primitive;	/* save of primitive code */
	double		fwidth;		/* width of screen */
	double		fheight;	/* height of screen */
	double		dval;		/* value before rounding to integer */
	int		x1;		/* save of computed value */
	int		y1;		/* save of computed value */
	int		x2;		/* save of computed value */
	int		y2;		/* save of computed value */
	int		col;		/* save of computed value */

	fwidth = (double)width;
	fheight = (double)height;

	while (size > 0) {
		primitive = *((statc *)statp);
		statp += sizeof(statc);
		size -= sizeof(statc);

		dval = *((double *)statp) * fwidth;
		ROUND(dval);
		val = (int)dval;
		tmp = *((statc *)(statp + sizeof(double)));
		if (tmp == SF_INCR) {
			val++;
		}
		else if (tmp == SF_DECR) {
			val--;
		}
		x1 = val;
		statp += sizeof(double) + sizeof(statc);
		size -= sizeof(double) + sizeof(statc);

		dval = *((double *)statp) * fheight;
		ROUND(dval);
		val = (int)dval;
		tmp = *((statc *)(statp + sizeof(double)));
		if (tmp == SF_INCR) {
			val++;
		}
		else if (tmp == SF_DECR) {
			val--;
		}
		y1 = val;
		statp += sizeof(double) + sizeof(statc);
		size -= sizeof(double) + sizeof(statc);

		if (primitive == C_LINE || primitive == C_BOX ||
		    primitive == C_FILLBOX || primitive == C_ELLIPSE) {
			dval = *((double *)statp) * fwidth;
			ROUND(dval);
			val = (int)dval;
			tmp = *((statc *)(statp + sizeof(double)));
			if (tmp == SF_INCR) {
				val++;
			}
			else if (tmp == SF_DECR) {
				val--;
			}
			x2 = val;
			statp += sizeof(double) + sizeof(statc);
			size -= sizeof(double) + sizeof(statc);

			dval = *((double *)statp) * fheight;
			ROUND(dval);
			val = (int)dval;
			tmp = *((statc *)(statp + sizeof(double)));
			if (tmp == SF_INCR) {
				val++;
			}
			else if (tmp == SF_DECR) {
				val--;
			}
			y2 = val;
			statp += sizeof(double) + sizeof(statc);
			size -= sizeof(double) + sizeof(statc);
		}

		/*
		 * Compute the colour number.
		 */
		dval = *((double *)statp) * Fcols;
		ROUND(dval);
		if ((val = (int)dval) < 0) {
			val = 0;
		}
		else if (val >= Cols) {
			val = Cols - 1;
		}
		col = val;
		statp += sizeof(double);
		size -= sizeof(double);

		if (primitive == C_STRING) {

			/*
			 * Compute the character font number.
			 */
			dval = *((double *)statp) * Ffonts;
			ROUND(dval);
			if ((val = (int)dval) < 0) {
				val = 0;
			}
			else if (val >= Fonts) {
				val = Fonts - 1;
			}
			x2 = val;
			statp += sizeof(double);
			y2 = *((statc *)statp);		/* string index */
			statp += sizeof(statc);
			val = *((statc *)statp);	/* value count */
			statp += sizeof(statc);
			valp = (double *)statp;
			statp += val * sizeof(double);
			size -= sizeof(double) + 2 * sizeof(statc) + val * sizeof(double);
		}

		/*
		 * Save the computed primitive.
		 */
		switch (primitive) {

		case C_DOT:		/* dot primitive */
			ui_pdot(x1, y1, col);
			break;

		case C_PAINT:		/* paint primitive */
			ui_ppaint(x1, y1, col);
			break;

		case C_STRING:		/* string primitive */
			ui_pstring(x1, y1, col, x2, y2, val, valp);
			break;

		case C_LINE:		/* line primitive */
			ui_pline(x1, y1, x2, y2, col);
			break;

		case C_BOX:		/* box primitive */
			ui_pbox(x1, y1, x2, y2, col);
			break;

		case C_FILLBOX:		/* fillbox primitive */
			ui_pfillbox(x1, y1, x2, y2, col);
			break;

		case C_ELLIPSE:		/* ellipse primitive */
			ui_pellipse(x1, y1, x2, y2, col);
			break;
		}
	}

	return;
}	/* end of i_calcstat() */



/*
 * Interprete the dynamic part of a picture. Returns 0 if no errors, otherwise
 * a non-zero value.
 */

#define		FALSE		0
#define		TRUE		1

static		pseudoc	*Dynp;		/* pointer to start of dynamic part */
static	struct	pictdat	*Pinfp;		/* pointer to picture information table */
static		double	*Constp;	/* pointer to constants table */
static		char	*Strp;		/* pointer to string table */
static		double	*Locp;		/* pointer to local variables area */
static		double	*Astkp;		/* pointer to arithmetic stack */
static		char	*Lstkp;		/* pointer to logical stack */
static		double	*Svalp;		/* pointer to string values buffer */
static		double	Xsize;		/* width of terminal in unit of pixels */
static		double	Ysize;		/* height of terminal in unit of pixels */

int
i_interprete(idp)
Register struct	intpdat	*idp;	/* pointer to data necessary for the interpretation */
{
	Register	double	*argp;	/* pointer to "root" picture arguments */
	Register struct	pictdat	*pip;	/* pointer to "root" picture info */
	Register	int	cnt;	/* counter */
	Register	double	*dp;	/* pointer to new picture data */

	Dynp = idp->id_pdyn;
	Pinfp = idp->id_pinf;
	Constp = idp->id_const;
	Strp = idp->id_str;
	Locp = idp->id_loc;
	Astkp = idp->id_astk;
	Lstkp = idp->id_lstk;
	Svalp = idp->id_sargs;
	Xsize = (double)idp->id_xsize;
	Ysize = (double)idp->id_ysize;

	/*
	 * Compute a pointer to the picture information structure for the
	 * "root" picture.
	 */
	pip = idp->id_rpict;
	argp = idp->id_loc + pip->pd_locind;	/* locals vars for "root" */

	/*
	 * The "root" picture has its origin in 0,0 and the size is 1,1.
	 */
	*argp = 0.0;
	argp++;
	*argp = 0.0;
	argp++;
	*argp = 1.0;
	argp++;
	*argp = 1.0;
	argp++;
	*argp = 0.0;	/* no tilt */

	/*
	 * Move the new picture data to the "root" picture arguments.
	 */
	cnt = pip->pd_args;
	dp = idp->id_data;
	while (--cnt >= 0) {
		argp++;
		*argp = *dp;
		dp++;
	}

	/*
	 * Now we are ready to interprete the picture.
	 */
	return(interprete(pip, 0));
}	/* end of i_interprete() */



/*
 * This function interpretes one picture. When it encounters a reference to
 * a primitive or another picture it recursively calls itself in order to
 * interprete the refered picture or primitive.
 * When the interpretation is finished a number of primitives have been
 * generated.
 * This function returns 0 if no errors, otherwise a non-zero value.
 */

static int
interprete(pip, tilt)
struct	pictdat	*pip;	/* pointer to picture info for the picture to interprete */
int		tilt;	/* the tilt of this picture */
{
	Register	pseudoc	*codep;		/* pointer into the code */
	Register	double	*argp;		/* pointer to picture arguments */
	Register	double	*argp2;		/* pointer to picture arguments */
	Register	int	cnt;		/* counter */
	Register struct	pictdat	*pip2;		/* pointer to picture info for refered picture */
	Register	pseudoc	*savcodp;	/* save of 'codep' */
	Register	pseudoc	code;
	char			bval;		/* value of logical test */
	pseudoc			*evaltexpr();
	pseudoc			*evalexpr();

	if (pip->pd_type != F_PICTURE) {

		/*
		 * It is a primitive.
		 */
		makeprim(pip, tilt);
	}
	else {

		/*
		 * It is a picture.
		 */
		codep = Dynp + pip->pd_prog.pd_ind;	/* point to start of picture code */
		while (*codep != C_END) {

			switch (*codep++) {

			case C_ASSIGN:		/* assignment */
				codep = evalexpr(codep + 1, Locp + *codep);
				break;

			case C_TSTFALSE:	/* jump if logical test false */
				savcodp = codep;
				codep = evaltexpr(codep + 1, &bval);
				if (bval == FALSE) {

					/*
					 * Do the jump.
					 */
					codep = savcodp - 1 + *savcodp;
				}
				break;

			case C_GOTO:		/* goto */
				codep = codep - 1 + *codep;
				break;

			case C_REFER:		/* picture reference */
				pip2 = Pinfp + *codep++;

				/*
				 * Compute the arguments.
				 */
				argp = Locp + pip2->pd_locind + 5;
				cnt = pip2->pd_args;
				while (--cnt >= 0) {
					codep = evalexpr(codep, argp++);
				}

				/*
				 * Compute the position, size, and tilt.
				 */
				argp = Locp + pip2->pd_locind;
				code = *codep++;
				if ((code & PF_POS) == 0) {

					/*
					 * No position, size, or tilt has been
					 * given.
					 */
					*argp = *(argp + 1) = *(argp + 4) = 0.0;
					*(argp + 2) = *(argp + 3) = 1.0;
				}
				else {

					/*
					 * The position and size has been
					 * given.
					 */
					cnt = 4;
					if (code & PF_TILT) {
						cnt++;
					}
					do {
						codep = evalexpr(codep, argp++);
					} while (--cnt > 0);
					if ((code & PF_TILT) == 0) {

						/*
						 * No tilt has been given.
						 */
						*argp = 0.0;
					}
				}

				/*
				 * Now adjust the position and size according
				 * to the caller.
				 */
				cnt = tilt;
				argp = Locp + pip->pd_locind;
				argp2 = Locp + pip2->pd_locind + 4;

				/*
				 * Compute the tilt for the refered picture.
				 */
				if (*argp2 < -0.625) {
					cnt++;
				}
				else if (*argp2 < -0.375) {
					cnt += 2;
				}
				else if (*argp2 < -0.125) {
					cnt += 3;
				}
				else if (*argp2 > 0.625) {
					cnt += 3;
				}
				else if (*argp2 > 0.375) {
					cnt += 2;
				}
				else if (*argp2 > 0.125) {
					cnt++;
				}
				cnt %= 4;

				/*
				 * Compute the origin for the refered picture.
				 */
				evalcoord(*argp, *(argp + 1), *(argp + 2), *(argp + 3),
					  argp2 - 4, argp2 - 4 + 1, tilt);

				/*
				 * Compute the size of the refered picture.
				 */
				*(argp2 - 4 + 2) *= *(argp + 2);
				*(argp2 - 4 + 3) *= *(argp + 3);

				/*
				 * Now we are ready to interprete the picture.
				 */
				if (interprete(pip2, cnt) != 0) {
					return(1);	/* error */
				}
				break;
			}

			/*
			 * Check that no errors has occured.
			 */
			if (ui_echk() != 0) {
				return(1);	/* error has occured */
			}
		}
	}

	return(0);
}	/* end of interprete() */



/*
 * Function called by interprete() when a new primitive shall be computed.
 */

static
makeprim(pip, tilt)
struct	pictdat	*pip;	/* pointer to picture information */
int		tilt;	/* tilt */
{
	Register	pseudoc	*codep;		/* pointer to primitive code */
	Register	double	*argp;		/* pointer to local variables */
	Register struct	modval	*mvalp;		/* pointer to computed values */
	Register	int	cnt;		/* counter */
	Register	int	cnt1;		/* counter */
	double			tmp;		/* temporary */
	struct		modval	result[5];	/* to hold computed values */
	pseudoc			*evalexpr();

	argp = Locp + pip->pd_locind;
	codep = Dynp + pip->pd_prog.pd_ind;

	switch (pip->pd_type) {

	case F_DOT:			/* dot primitive */
		codep = evalexpr(codep, &result[0].mv_val.mv_dval);
		result[0].mv_mod = *codep++;
		codep = evalexpr(codep, &result[1].mv_val.mv_dval);
		result[1].mv_mod = *codep++;
		codep = evalexpr(codep, &result[2].mv_val.mv_dval);
		evalcoord(*argp, *(argp + 1), *(argp + 2), *(argp + 3),
			  &result[0].mv_val.mv_dval, &result[1].mv_val.mv_dval, tilt);
		adjmodif(tilt, &result[0], &result[1]);
		tmp = result[2].mv_val.mv_dval * Fcols;
		ROUND(tmp);
		if ((result[2].mv_val.mv_ival = (int)tmp) < 0) {
			result[2].mv_val.mv_ival = 0;
		}
		else if (result[2].mv_val.mv_ival >= Cols) {
			result[2].mv_val.mv_ival = Cols - 1;
		}
		ui_pdot(result[0].mv_val.mv_ival, result[1].mv_val.mv_ival, result[2].mv_val.mv_ival);
		break;

	case F_PAINT:			/* paint primitive */
		codep = evalexpr(codep, &result[0].mv_val.mv_dval);
		result[0].mv_mod = *codep++;
		codep = evalexpr(codep, &result[1].mv_val.mv_dval);
		result[1].mv_mod = *codep++;
		codep = evalexpr(codep, &result[2].mv_val.mv_dval);
		evalcoord(*argp, *(argp + 1), *(argp + 2), *(argp + 3),
			  &result[0].mv_val.mv_dval, &result[1].mv_val.mv_dval, tilt);
		adjmodif(tilt, &result[0], &result[1]);
		tmp = result[2].mv_val.mv_dval * Fcols;
		ROUND(tmp);
		if ((result[2].mv_val.mv_ival = (int)tmp) < 0) {
			result[2].mv_val.mv_ival = 0;
		}
		else if (result[2].mv_val.mv_ival >= Cols) {
			result[2].mv_val.mv_ival = Cols - 1;
		}
		ui_ppaint(result[0].mv_val.mv_ival, result[1].mv_val.mv_ival, result[2].mv_val.mv_ival);
		break;

	case F_STRING:			/* string primitive */
		codep = evalexpr(codep, &result[0].mv_val.mv_dval);
		result[0].mv_mod = *codep++;
		codep = evalexpr(codep, &result[1].mv_val.mv_dval);
		result[1].mv_mod = *codep++;
		codep = evalexpr(codep, &result[2].mv_val.mv_dval);
		codep = evalexpr(codep, &result[3].mv_val.mv_dval);
		result[4].mv_val.mv_ival = *codep++;	/* string index */
		cnt1 = cnt = *codep++;			/* value count */

		evalcoord(*argp, *(argp + 1), *(argp + 2), *(argp + 3),
			  &result[0].mv_val.mv_dval, &result[1].mv_val.mv_dval, tilt);
		adjmodif(tilt, &result[0], &result[1]);
		tmp = result[2].mv_val.mv_dval * Fcols;
		ROUND(tmp);
		if ((result[2].mv_val.mv_ival = (int)tmp) < 0) {
			result[2].mv_val.mv_ival = 0;
		}
		else if (result[2].mv_val.mv_ival >= Cols) {
			result[2].mv_val.mv_ival = Cols - 1;
		}
		tmp = result[3].mv_val.mv_dval * Ffonts;
		ROUND(tmp);
		if ((result[3].mv_val.mv_ival = (int)tmp) < 0) {
			result[3].mv_val.mv_ival = 0;
		}
		else if (result[3].mv_val.mv_ival >= Fonts) {
			result[3].mv_val.mv_ival = Fonts - 1;
		}

		/*
		 * Evaluate the string values.
		 */
		argp = Svalp;
		while (--cnt1 >= 0) {
			codep = evalexpr(codep, argp++);
		}

		ui_pstring(result[0].mv_val.mv_ival, result[1].mv_val.mv_ival,
			   result[2].mv_val.mv_ival, result[3].mv_val.mv_ival,
			   result[4].mv_val.mv_ival, cnt, Svalp);
		break;

	case F_LINE:			/* line primitive */
	case F_BOX:			/* box primitive */
	case F_FILLBOX:			/* fillbox primitive */
		cnt = 4;
		mvalp = &result[0];
		do {
			codep = evalexpr(codep, &mvalp->mv_val.mv_dval);
			(mvalp++)->mv_mod = *codep++;
		} while (--cnt > 0);
		codep = evalexpr(codep, &mvalp->mv_val.mv_dval);
		evalcoord(*argp, *(argp + 1), *(argp + 2), *(argp + 3),
			  &result[0].mv_val.mv_dval, &result[1].mv_val.mv_dval, tilt);
		adjmodif(tilt, &result[0], &result[1]);
		evalcoord(*argp, *(argp + 1), *(argp + 2), *(argp + 3),
			  &result[2].mv_val.mv_dval, &result[3].mv_val.mv_dval, tilt);
		adjmodif(tilt, &result[2], &result[3]);
		tmp = result[4].mv_val.mv_dval * Fcols;
		ROUND(tmp);
		if ((result[4].mv_val.mv_ival = (int)tmp) < 0) {
			result[4].mv_val.mv_ival = 0;
		}
		else if (result[4].mv_val.mv_ival >= Cols) {
			result[4].mv_val.mv_ival = Cols - 1;
		}

		switch (pip->pd_type) {

		case F_LINE:			/* line primitive */
			ui_pline(result[0].mv_val.mv_ival, result[1].mv_val.mv_ival,
				 result[2].mv_val.mv_ival, result[3].mv_val.mv_ival,
				 result[4].mv_val.mv_ival);
			break;

		case F_BOX:			/* box primitive */
			ui_pbox(result[0].mv_val.mv_ival, result[1].mv_val.mv_ival,
				result[2].mv_val.mv_ival, result[3].mv_val.mv_ival,
				result[4].mv_val.mv_ival);
			break;

		case F_FILLBOX:			/* fillbox primitive */
			ui_pfillbox(result[0].mv_val.mv_ival, result[1].mv_val.mv_ival,
				    result[2].mv_val.mv_ival, result[3].mv_val.mv_ival,
				    result[4].mv_val.mv_ival);
			break;
		}
		break;

	case F_ELLIPSE:			/* ellipse primitive */
		cnt = 4;
		mvalp = &result[0];
		do {
			codep = evalexpr(codep, &mvalp->mv_val.mv_dval);
			(mvalp++)->mv_mod = *codep++;
		} while (--cnt > 0);
		codep = evalexpr(codep, &mvalp->mv_val.mv_dval);
		evalcoord(*argp, *(argp + 1), *(argp + 2), *(argp + 3),
			  &result[0].mv_val.mv_dval, &result[1].mv_val.mv_dval, tilt);
		adjmodif(tilt, &result[0], &result[1]);
		if (tilt == 1 || tilt == 3) {

			/*
			 * Swap the sizes.
			 */
			tmp = result[2].mv_val.mv_dval;
			cnt = result[2].mv_mod;
			result[2].mv_val.mv_dval = result[3].mv_val.mv_dval;
			result[2].mv_mod = result[3].mv_mod;
			result[3].mv_val.mv_dval = tmp;
			result[3].mv_mod = cnt;
		}
		tmp = result[2].mv_val.mv_dval * Xsize;
		ROUND(tmp);
		result[2].mv_val.mv_ival = (int)tmp;
		if (result[2].mv_mod == SF_INCR) {
			result[2].mv_val.mv_ival++;
		}
		else if (result[2].mv_mod == SF_DECR) {
			result[2].mv_val.mv_ival--;
		}
		tmp = result[3].mv_val.mv_dval * Ysize;
		ROUND(tmp);
		result[3].mv_val.mv_ival = (int)tmp;
		if (result[3].mv_mod == SF_INCR) {
			result[3].mv_val.mv_ival++;
		}
		else if (result[3].mv_mod == SF_DECR) {
			result[3].mv_val.mv_ival--;
		}

		tmp = result[4].mv_val.mv_dval * Fcols;
		ROUND(tmp);
		if ((result[4].mv_val.mv_ival = (int)tmp) < 0) {
			result[4].mv_val.mv_ival = 0;
		}
		else if (result[4].mv_val.mv_ival >= Cols) {
			result[4].mv_val.mv_ival = Cols - 1;
		}
		ui_pellipse(result[0].mv_val.mv_ival, result[1].mv_val.mv_ival,
			    result[2].mv_val.mv_ival, result[3].mv_val.mv_ival,
			    result[4].mv_val.mv_ival);
		break;
	}

	return;
}	/* end of makeprim() */



/*
 * Evaluate a logical expression.
 */

static pseudoc *
evaltexpr(codep, bvalp)
Register pseudoc *codep;	/* pointer to logical expression */
char		 *bvalp;	/* pointer to where to put the result */
{
	Register char	*lstkp;		/* pointer into logical stack */
	double		result1;	/* to receive value of an expression */
	double		result2;	/* to receive value of an expression */
	pseudoc		*evalexpr();

	lstkp = Lstkp;

	while (*codep != C_END) {

		/*
		 * Two expressions must follow. Evaluate them.
		 */
		codep = evalexpr(codep, &result1);
		codep = evalexpr(codep, &result2);

		/*
		 * Apply the logical operator.
		 */
		*lstkp = FALSE;
		switch (*codep++) {

		case C_LESS:		/* less than */
			if (result1 < result2) {
				*lstkp = TRUE;
			}
			break;

		case C_LESSEQ:		/* less than or equal to */
			if (result1 <= result2) {
				*lstkp = TRUE;
			}
			break;

		case C_GRTR:		/* greater than */
			if (result1 > result2) {
				*lstkp = TRUE;
			}
			break;

		case C_GRTREQ:		/* greater than or equal to */
			if (result1 >= result2) {
				*lstkp = TRUE;
			}
			break;

		case C_EQUAL:		/* equal to */
			if (result1 == result2) {
				*lstkp = TRUE;
			}
			break;

		case C_NOTEQ:		/* not equal to */
			if (result1 != result2) {
				*lstkp = TRUE;
			}
			break;
		}
		lstkp++;

		/*
		 * Now there may follow a number of AND and/or OR operators.
		 * If so apply these operators to the values on the stack.
		 */
		while (*codep == C_AND || *codep == C_OR || *codep == C_XOR ||
		       *codep == C_IMP || *codep == C_EQV || *codep == C_NOT) {
			lstkp--;

			switch (*codep++) {

			case C_AND:		/* logical AND operator */
				if (*lstkp == FALSE || *(lstkp - 1) == FALSE) {
					*(lstkp - 1) = FALSE;
				}
				break;

			case C_OR:		/* logical OR operator */
				if (*lstkp != FALSE || *(lstkp - 1) != FALSE) {
					*(lstkp - 1) = TRUE;
				}
				break;

			case C_XOR:		/* logical XOR operator */
				if ((*lstkp == FALSE && *(lstkp - 1) == FALSE) ||
				    (*lstkp != FALSE && *(lstkp - 1) != FALSE)) {
					*(lstkp - 1) = FALSE;
				}
				else {
					*(lstkp - 1) = TRUE;
				}
				break;

			case C_IMP:		/* logical IMP operator */
				if (*lstkp == FALSE && *(lstkp - 1) != FALSE) {
					*(lstkp - 1) = FALSE;
				}
				else {
					*(lstkp - 1) = TRUE;
				}
				break;

			case C_EQV:		/* logical EQV operator */
				if ((*lstkp == FALSE && *(lstkp - 1) != FALSE) ||
				    (*lstkp != FALSE && *(lstkp - 1) == FALSE)) {
					*(lstkp - 1) = FALSE;
				}
				else {
					*(lstkp - 1) = TRUE;
				}
				break;

			case C_NOT:		/* logical NOT operator */
				if (*lstkp == FALSE) {
					*lstkp = TRUE;
				}
				else {
					*lstkp = FALSE;
				}
				lstkp++;
				break;
			}
		}
	}

	*bvalp = *(lstkp - 1);

	return(codep + 1);
}	/* end of evaltexpr() */



/*
 * Evaluate an arithmetic expression.
 */

static pseudoc *
evalexpr(codep, destp)
Register pseudoc *codep;	/* pointer to arithmetic expression */
double		 *destp;	/* where to put the result */
{
	Register double	*astkp;		/* pointer into arithmetic stack */
	Register double	*localp;	/* pointer to local variables */
	Register double	*constp;	/* pointer to constants */
	double		pow();
	double		exp();
	double		log();
	double		log10();
	double		sqrt();
	double		sin();
	double		cos();
	double		tan();
	double		asin();
	double		acos();
	double		atan();
	double		floor();
	double		ceil();

	astkp = Astkp;
	localp = Locp;
	constp = Constp;

	switch (*codep++) {

	case C_VAR:		/* just one local variable */
		*astkp = *(localp + *codep);
		break;

	case C_CONST:		/* just one constant */
		*astkp = *(constp + *codep);
		break;

	case C_EXPR:		/* an expression */
		while (*codep != C_END) {

			switch (*codep++) {

			case C_VAR:		/* a local variable */
				*astkp = *(localp + *codep++);
				astkp++;
				break;

			case C_CONST:		/* a constant */
				*astkp = *(constp + *codep++);
				astkp++;
				break;

			case C_ADD:		/* addition */
				astkp--;
				*(astkp - 1) += *astkp;
				break;

			case C_SUB:		/* subtraction */
				astkp--;
				*(astkp - 1) -= *astkp;
				break;

			case C_MUL:		/* multiplication */
				astkp--;
				*(astkp - 1) *= *astkp;
				break;

			case C_DIV:		/* division */
				astkp--;
				*(astkp - 1) /= *astkp;
				break;

			case C_EXP:		/* power */
				astkp--;
				*(astkp - 1) = pow(*(astkp - 1), *astkp);
				break;

			case C_UMINUS:		/* unary minus */
				*(astkp - 1) = -(*(astkp - 1));
				break;

			case C_IFUNC:		/* inbuilt function */
				astkp--;
				switch (*codep++) {

				case IB_EXP:		/* power of e */
					*astkp = exp(*astkp);
					break;

				case IB_LOG:		/* e logarithm */
					*astkp = log(*astkp);
					break;

				case IB_LOG10:		/* 10'th logarithm */
					*astkp = log10(*astkp);
					break;

				case IB_SQRT:		/* square root */
					*astkp = sqrt(*astkp);
					break;

				case IB_SIN:		/* sinus */
					*astkp = sin(*astkp);
					break;

				case IB_COS:		/* cosinus */
					*astkp = cos(*astkp);
					break;

				case IB_TAN:		/* tangens */
					*astkp = tan(*astkp);
					break;

				case IB_ARCSIN:		/* arcus sinus */
					*astkp = asin(*astkp);
					break;

				case IB_ARCCOS:		/* arcus cosinus */
					*astkp = acos(*astkp);
					break;

				case IB_ARCTAN:		/* arcus tangens */
					*astkp = atan(*astkp);
					break;

				case IB_ABS:		/* absolute value */
					if (*astkp < 0.0) {
						*astkp = -(*astkp);
					}
					break;

				case IB_FLOOR:		/* round down */
					*astkp = floor(*astkp);
					break;

				case IB_CEIL:		/* round up */
					*astkp = ceil(*astkp);
					break;
				}
				astkp++;
				break;
			}
		}
		break;
	}

	*destp = *Astkp;

	return(codep + 1);
}	/* end of evalexpr() */



/*
 * Evaluate a coordinate for a primitive or the coordinate for a picture
 * origin.
 */

static
evalcoord(xo, yo, xs, ys, xp, yp, tilt)
double		xo;	/* x origin of father picture */
double		yo;	/* y origin of father picture */
double		xs;	/* x size of father picture */
double		ys;	/* y size of father picture */
Register double	*xp;	/* pointer to x coordinate */
Register double	*yp;	/* pointer to y coordinate */
int		tilt;	/* tilt of father picture */
{
	Register double	tmp;	/* temporary used for swapping */

	switch (tilt) {

	case 0:		/* 0 degrees */
		*xp = xo + *xp * xs;
		*yp = yo + *yp * ys;
		break;

	case 1:		/* 90 degrees */
		tmp = *xp;
		*xp = xo - *yp * ys;
		*yp = yo + tmp * xs;
		break;

	case 2:		/* 180 degrees */
		*xp = xo - *xp * xs;
		*yp = yo - *yp * ys;
		break;

	case 3:		/* 270 degrees */
		tmp = *xp;
		*xp = xo + *yp * ys;
		*yp = yo - tmp * xs;
		break;
	}

	return;
}	/* end of evalcoord() */

#undef	FALSE
#undef	TRUE



/*
 * Adjust the incremet / decrement modifier for a coordinate in a primitive
 * according to the tilt for the primitive. Then convert the coordinate to
 * integers.
 */

static
adjmodif(tilt, xcp, ycp)
int			tilt;		/* tilt for the primitive */
Register struct	modval	*xcp;		/* pointer to data for x coordinate */
Register struct	modval	*ycp;		/* pointer to data for y coordinate */
{
	Register int	tmp;		/* temporary */
	double		dval;		/* value to round */

	switch (tilt) {

	case 1:			/* 90 degrees tilt */
		tmp = ycp->mv_mod;
		ycp->mv_mod = xcp->mv_mod;
		xcp->mv_mod = invmod(tmp);
		break;

	case 2:			/* 180 degrees tilt */
		xcp->mv_mod = invmod(xcp->mv_mod);
		ycp->mv_mod = invmod(ycp->mv_mod);
		break;

	case 3:			/* 270 degrees tilt */
		tmp = xcp->mv_mod;
		xcp->mv_mod = ycp->mv_mod;
		ycp->mv_mod = invmod(tmp);
		break;
	}

	/*
	 * Convert the coordinate to integers.
	 */
	dval = xcp->mv_val.mv_dval * Xsize;
	ROUND(dval);
	xcp->mv_val.mv_ival = (int)dval;
	if (xcp->mv_mod == SF_INCR) {
		xcp->mv_val.mv_ival++;
	}
	else if (xcp->mv_mod == SF_DECR) {
		xcp->mv_val.mv_ival--;
	}
	dval = ycp->mv_val.mv_dval * Ysize;
	ROUND(dval);
	ycp->mv_val.mv_ival = (int)dval;
	if (ycp->mv_mod == SF_INCR) {
		ycp->mv_val.mv_ival++;
	}
	else if (ycp->mv_mod == SF_DECR) {
		ycp->mv_val.mv_ival--;
	}

	return;
}	/* end of adjmodif() */



/*
 * Invert an increment / decrement modifier.
 */

static int
invmod(mod)
int	mod;		/* modifier to invert */
{
	if (mod == SF_INCR) {
		return(SF_DECR);
	}
	if (mod == SF_DECR) {
		return(SF_INCR);
	}

	return(0);
}	/* end of invmod() */
