/* dpl2.c */

/*
 * This file contains one part of the code for the DPPL object module linker.
 */

/* 1986-01-08, Peter Andersson, Dataindustrier DIAB AB */

/*
 * Functions in this file:
 *	fndynamic()
 *	mdynamic()
 *	evaltexpr()
 *	evalexpr()
 *	evexpr2()
 *	statcode()
 *	statval()
 *	statmval()
 *	outsdata()
 *	evalcoord()
 *	adjmodif()
 *	invmod()
 *	dyngen()
 *	addjump()
 *	destchk()
 *	nxtjmp()
 *	mdynexpr()
 *	dyntexpr()
 *	dynexpr()
 *	newoffs()
 *	putdyn()
 */


#include	<math.h>
#include	<picture.h>
#include	"../h/defs.h"
#include	"../h/types.h"
#include	"../h/globals.h"

#ifdef NOREGS
#define Register /* */
#else
#define Register register
#endif NOREGS



/*
 * This function marks all picture references which must remain in the
 * dynamic part for one picture and all picture refered by it, etc.
 */

int
fndynamic(symp, tilt, dynstat)
struct	symbst	*symp;		/* pointer to symbol table entry for picture */
int		tilt;		/* the tilt of the picture (0 - 3) */
int		dynstat;	/* STATIC / DYNAMIC flag */
{
	Register	int	pos;	/* flag indicating if the position is STATIC or DYNAMIC */
	Register	int	retval;	/* returned value (STATIC or DYNAMIC) */
	Register	int	cnt;	/* counter */
	Register	ipc	code;	/* pseudo code */
	Register	int	ds;	/* to compute STATIC / DYNAMIC flag */
	short			bval;	/* result of logical test expression */
	Register struct	varst	*varp;	/* pointer to locals for this picture */
	Register struct	varst	*varp2;	/* pointer to locals for refered picture */
	Register	ipc	*codep;	/* pointer into pseudo code */
	Register	ipc	*savcodep;
	ipc			*codep1;
	struct		symbst	*symp2;	/* pointer to entry for refered picture */
	statc			tmp;
	statc			svalcnt;/* save of string values count */
	struct		varst	*svalp;	/* pointer into str. values temp. buffer */
	struct		varst	result[5];	/* result of evaluated expressions */
	extern		int	errno;
	ipc			*evaltexpr();
	ipc			*evalexpr();

	pos = retval = STATIC;
	varp = Argareap + symp->s_tmp;
	codep = Prgmp + symp->s_prog;
	code = *codep;
	codep += 2;
	while (*codep == C_LOGIN || *codep == C_LOGOUT || *codep == C_DESCR) {
		if (*codep == C_DESCR) {
			codep += 5;
		}
		else {
			codep += 3;
		}
	}

	/*
	 * If the position of this picture is not static this picture and
	 * all pictures refered by it shall be considered to be dynamic.
	 */
	cnt = 5;
	do {
		if ((varp++)->v_flag != STATIC) {
			pos = retval = DYNAMIC;
		}
	} while (--cnt > 0);

	switch (code) {

	case C_DOT:		/* dot primitive */
	case C_PAINT:		/* paint primitive */
	case C_STRING:		/* string primitive */
		cnt = 2;
		varp2 = &result[0];
		do {
			codep = evalexpr(codep, varp, varp2);
			if (varp2->v_flag != STATIC) {
				retval = DYNAMIC;
			}
			(varp2++)->v_flag = *codep++;
		} while (--cnt > 0);
		codep = evalexpr(codep, varp, varp2);
		if (varp2->v_flag != STATIC) {
			retval = DYNAMIC;
		}
		if (code == C_STRING) {
			codep = evalexpr(codep, varp, ++varp2);
			if (varp2->v_flag != STATIC) {
				retval = DYNAMIC;
			}
			tmp = *codep++;			/* save index to string */
			svalcnt = cnt = *codep++;	/* get value count */
			svalp = Svalp;
			while (--cnt >= 0) {
				codep = evalexpr(codep, varp, svalp);
				if (svalp->v_flag != STATIC) {
					retval = DYNAMIC;
				}
				svalp++;
			}
		}
		if (retval == STATIC && Pass == STATGEN) {
			statcode((int)code);
			evalcoord((varp - 5)->v_val, (varp - 4)->v_val, (varp - 3)->v_val,
				  (varp - 2)->v_val, &result[0].v_val, &result[1].v_val, tilt);
			adjmodif(tilt, &result[0].v_flag, &result[1].v_flag);
			cnt = 0;
			if (result[0].v_flag == C_ADD) {
				cnt |= SF_INCR;
			}
			else if (result[0].v_flag == C_SUB) {
				cnt |= SF_DECR;
			}
			statmval(result[0].v_val, cnt);
			cnt = 0;
			if (result[1].v_flag == C_ADD) {
				cnt |= SF_INCR;
			}
			else if (result[1].v_flag == C_SUB) {
				cnt |= SF_DECR;
			}
			statmval(result[1].v_val, cnt);
			statval(result[2].v_val);
			if (code == C_STRING) {
				statval(result[3].v_val);
				outsdata((char *)&tmp, sizeof(statc)); /* string index */
				outsdata((char *)&svalcnt, sizeof(statc));
				svalp = Svalp;
				cnt = svalcnt;
				while (--cnt >= 0) {
					statval((svalp++)->v_val);
				}
			}
		}
		break;

	case C_LINE:		/* line primitive */
	case C_BOX:		/* box primitive */
	case C_FILLBOX:		/* fillbox primitive */
	case C_ELLIPSE:		/* ellipse primitive */
		cnt = 4;
		varp2 = &result[0];
		do {
			codep = evalexpr(codep, varp, varp2);
			if (varp2->v_flag != STATIC) {
				retval = DYNAMIC;
			}
			(varp2++)->v_flag = *codep++;
		} while (--cnt > 0);
		codep = evalexpr(codep, varp, varp2);
		if (varp2->v_flag != STATIC) {
			retval = DYNAMIC;
		}
		if (retval == STATIC && Pass == STATGEN) {
			statcode((int)code);
			evalcoord((varp - 5)->v_val, (varp - 4)->v_val, (varp - 3)->v_val,
				  (varp - 2)->v_val, &result[0].v_val, &result[1].v_val, tilt);
			adjmodif(tilt, &result[0].v_flag, &result[1].v_flag);
			if (code != C_ELLIPSE) {

				/*
				 * It is not an ellipse, convert the second
				 * coordinate too.
				 */
				evalcoord((varp - 5)->v_val, (varp - 4)->v_val, (varp - 3)->v_val,
					  (varp - 2)->v_val, &result[2].v_val, &result[3].v_val, tilt);
				adjmodif(tilt, &result[2].v_flag, &result[3].v_flag);
			}
			else {

				/*
				 * Adjust the sizes of the ellipse.
				 */
				result[2].v_val *= (varp - 3)->v_val;
				result[3].v_val *= (varp - 2)->v_val;
				if (tilt == 1 || tilt == 3) {

					/*
					 * Swap the sizes.
					 */
					result[5].v_val = result[2].v_val;
					result[5].v_flag = result[2].v_flag;
					result[2].v_val = result[3].v_val;
					result[2].v_flag = result[3].v_flag;
					result[3].v_val = result[5].v_val;
					result[3].v_flag = result[5].v_flag;
				}
			}

			cnt = 0;
			if (result[0].v_flag == C_ADD) {
				cnt |= SF_INCR;
			}
			else if (result[0].v_flag == C_SUB) {
				cnt |= SF_DECR;
			}
			statmval(result[0].v_val, cnt);
			cnt = 0;
			if (result[1].v_flag == C_ADD) {
				cnt |= SF_INCR;
			}
			else if (result[1].v_flag == C_SUB) {
				cnt |= SF_DECR;
			}
			statmval(result[1].v_val, cnt);
			cnt = 0;
			if (result[2].v_flag == C_ADD) {
				cnt |= SF_INCR;
			}
			else if (result[2].v_flag == C_SUB) {
				cnt |= SF_DECR;
			}
			statmval(result[2].v_val, cnt);
			cnt = 0;
			if (result[3].v_flag == C_ADD) {
				cnt |= SF_INCR;
			}
			else if (result[3].v_flag == C_SUB) {
				cnt |= SF_DECR;
			}
			statmval(result[3].v_val, cnt);
			statval(result[4].v_val);
		}
		break;

	case C_PICTURE:		/* picture declaration */
		while (*codep != C_END) {

			switch (code = *codep++) {

			case C_ASSIGN:		/* assignment */
				codep = evalexpr(codep + 1, varp, varp + *codep);
				break;

			case C_IFGOTO:
			case C_TSTFALSE:	/* conditional jump */
				savcodep = codep - 1;	/* save pointer to start */

				/*
				 * Evaluate the test.
				 */
				if (code == C_IFGOTO) {
					codep++;
				}
				codep = evaltexpr(codep + 1, varp, &bval);
				if (bval == FALSE) {

					/*
					 * Do the jump.
					 */
					codep = savcodep + *(savcodep + 1);
				}
				else if (bval == DYNAMIC) {
					retval = DYNAMIC;

					/*
					 * We cannot evaluate the expression,
					 * mark everything from here to the
					 * destination of the jump as dynamic.
					 * Note that it is always forward
					 * jumps.
					 */
					codep1 = codep;
					if (code == C_IFGOTO) {
						codep = savcodep + 1 + *(savcodep + 2);
					}
					else {
						codep = savcodep + *(savcodep + 1);
					}
					mdynamic(codep1, codep, varp);
				}
				break;

			case C_GOTO:		/* jump */
				codep = codep - 1 + *codep;
				break;

			case C_REFER:		/* picture reference */
			case C_REFER | CF_DYNAMIC:
				savcodep = codep - 1;	/* save start of reference */
				symp2 = Symbp + *codep++;
				if (symp2->s_id < 0) {
					symp2 = symp2->s_next;
				}

				/*
				 * Compute the arguments.
				 */
				varp2 = Argareap + symp2->s_tmp + 5;
				cnt = symp2->s_args;
				while (--cnt >= 0) {
					codep = evalexpr(codep, varp, varp2++);
				}

				/*
				 * Compute the position.
				 */
				varp2 = Argareap + symp2->s_tmp;
				code = *codep++;
				if ((code & PF_POS) == 0) {

					/*
					 * No position at all has been
					 * given.
					 */
					cnt = 5;
					do {
						if (pos != STATIC) {
							varp2->v_flag = DYNAMIC;
						}
						else {
							varp2->v_flag = STATIC;
						}
						varp2++;
					} while (--cnt > 0);
					(varp2 - 5)->v_val = (varp2 - 4)->v_val = (varp2 - 1)->v_val = 0.0;
					(varp2 - 3)->v_val = (varp2 - 2)->v_val = 1.0;
				}
				else {

					/*
					 * The position and size has
					 * been given.
					 */
					cnt = 4;
					do {
						codep = evalexpr(codep, varp, varp2);
						if (pos != STATIC) {
							varp2->v_flag = DYNAMIC;
						}
						varp2++;
					} while (--cnt > 0);

					if ((code & PF_TILT) == 0) {

						/*
						 * No tilt has been
						 * given.
						 */
						if (pos != STATIC) {
							varp2->v_flag = DYNAMIC;
						}
						else {
							varp2->v_flag = STATIC;
							varp2->v_val = 0.0;
						}
					}
					else {

						/*
						 * The tilt has been
						 * given.
						 */
						codep = evalexpr(codep, varp, varp2);
						if (pos != STATIC) {
							varp2->v_flag = DYNAMIC;
						}
					}
				}

				/*
				 * Now adjust the position and size according
				 * to the position and size of the caller.
				 */
				cnt = tilt;
				varp2 = Argareap + symp2->s_tmp;
				if (varp2->v_flag == STATIC && (varp2 + 1)->v_flag == STATIC &&
				    (varp2 + 2)->v_flag == STATIC && (varp2 + 3)->v_flag == STATIC &&
				    (varp2 + 4)->v_flag == STATIC) {

					/*
					 * Compute the tilt for the refered
					 * picture.
					 */
					if ((varp2 + 4)->v_val < -0.625) {
						cnt++;
					}
					else if ((varp2 + 4)->v_val < -0.375) {
						cnt += 2;
					}
					else if ((varp2 + 4)->v_val < -0.125) {
						cnt += 3;
					}
					else if ((varp2 + 4)->v_val > 0.625) {
						cnt += 3;
					}
					else if ((varp2 + 4)->v_val > 0.375) {
						cnt += 2;
					}
					else if ((varp2 + 4)->v_val > 0.125) {
						cnt++;
					}
					if (cnt >= 4) {
						cnt -= 4;
					}

					/*
					 * Compute the origin for the refered
					 * picture.
					 */
					evalcoord((varp - 5)->v_val, (varp - 4)->v_val,
						  (varp - 3)->v_val, (varp - 2)->v_val,
						  &varp2->v_val, &(varp2 + 1)->v_val, tilt);

					/*
					 * Compute the size of the refered
					 * picture.
					 */
					(varp2 + 2)->v_val *= (varp - 3)->v_val;
					(varp2 + 3)->v_val *= (varp - 2)->v_val;
				}

				/*
				 * Now process the refered picture
				 * by calling myself.
				 */
				if (Fperrflag != OK || errno != 0) {
					symberr(&symp->s_name[0], "caused floating point error");
					terminate(1);
				}
				if (Pass == STATGEN) {
					ds = STATIC;
					if (dynstat != STATIC && (*savcodep & CF_DYNAMIC)) {
						ds = DYNAMIC;
					}
					if (ds == STATIC || (symp2->s_type & F_PICTURE)) {
						fndynamic(symp2, cnt, ds);
					}
				}
				else if (Pass == FNDDYN) {
					if (fndynamic(symp2, cnt, VOID) != STATIC) {
						retval = DYNAMIC;
						*savcodep |= CF_DYNAMIC;
						symp2->s_ref++;
					}
				}
				break;
			}
		}
		break;
	}
	if (Fperrflag != OK || errno != 0) {
		symberr(&symp->s_name[0], "caused floating point error");
		terminate(1);
	}

	return(retval);
}	/* end of fndynamic() */



/*
 * This function marks all picture references and all assigned variables
 * in the specified area as dynamic.
 */

mdynamic(codep1, codep2, varp)
Register ipc		*codep1;	/* pointer to start of area */
ipc			*codep2;	/* pointer to end of area */
Register struct	varst	*varp;		/* pointer to locals for the picture */
{
	Register struct	symbst	*symp;	/* pointer into symbol table */
	Register	int	cnt;	/* counter */
	Register	ipc	code;	/* save of pseudo code */
	ipc			*skiptexpr();
	ipc			*skipexpr();

	while (codep1 < codep2) {

		switch (*codep1++) {

		case C_ASSIGN:
			(varp + *codep1)->v_flag = DYNAMIC;
			codep1 = skipexpr(codep1 + 1);
			break;

		case C_IFGOTO:
			codep1++;

		case C_TSTFALSE:
			codep1 = skiptexpr(codep1 + 1);
			break;

		case C_GOTO:
			codep1++;
			break;

		case C_REFER:
		case C_REFER | CF_DYNAMIC:
			*(codep1 - 1) |= CF_DYNAMIC;
			symp = Symbp + *codep1++;
			if (symp->s_id < 0) {
				symp = symp->s_next;
			}

			/*
			 * Mark the position and the arguments as dynamic.
			 */
			varp = Argareap + symp->s_tmp;
			cnt = 5;
			do {
				(varp++)->v_flag = DYNAMIC;
			} while (--cnt > 0);
			cnt = symp->s_args;
			while (--cnt >= 0) {
				codep1 = skipexpr(codep1);
				(varp++)->v_flag = DYNAMIC;
			}

			/*
			 * Skip the position.
			 */
			code = *codep1++;
			if (code & PF_POS) {
				cnt = 4;
				if (code & PF_TILT) {
					cnt++;
				}
				do {
					codep1 = skipexpr(codep1);
				} while (--cnt > 0);
			}

			/*
			 * Now process the refered picture
			 * by calling myself.
			 */
			if (Pass == FNDDYN) {
				fndynamic(symp, 0, VOID);
				symp->s_ref++;
			}
			break;
		}
	}

	return;
}	/* end of mdynamic() */



/*
 * Evaluate (if possible) a logical expression.
 * The result (FALSE, DYNAMIC, or TRUE) is returned in the place pointed to
 * by 'bvalp'.
 */

ipc *
evaltexpr(codep, varp, bvalp)
Register	ipc	*codep;		/* pointer to logical expression */
Register struct	varst	*varp;		/* pointer to locals for this picture */
short			*bvalp;		/* where to return the result */
{
	Register char	*lestkp;	/* pointer into logical stack */
	struct	 varst	result1;	/* to hold result of 1st expression */
	struct	 varst	result2;	/* to hold result of 2nd expression */
	ipc		*evalexpr();

	lestkp = Lstkp;
	while (*codep != C_END) {

		/*
		 * Two expressions must follow, try to evaluate them.
		 */
		codep = evalexpr(codep, varp, &result1);
		codep = evalexpr(codep, varp, &result2);

		/*
		 * If the result of both the expressions were static, apply
		 * the logical operator. Otherwise mark the result of the
		 * logical operation as dynamic.
		 */
		if (result1.v_flag != STATIC || result2.v_flag != STATIC) {
			*lestkp = DYNAMIC;
		}
		else {
			*lestkp = FALSE;
			switch (*codep) {

			case C_LESS:
				if (result1.v_val < result2.v_val) {
					*lestkp = TRUE;
				}
				break;

			case C_LESSEQ:
				if (result1.v_val <= result2.v_val) {
					*lestkp = TRUE;
				}
				break;

			case C_GRTR:
				if (result1.v_val > result2.v_val) {
					*lestkp = TRUE;
				}
				break;

			case C_GRTREQ:
				if (result1.v_val >= result2.v_val) {
					*lestkp = TRUE;
				}
				break;

			case C_EQUAL:
				if (result1.v_val == result2.v_val) {
					*lestkp = TRUE;
				}
				break;

			case C_NOTEQ:
				if (result1.v_val != result2.v_val) {
					*lestkp = TRUE;
				}
				break;
			}
		}
		lestkp++;
		codep++;

		/*
		 * Now there may follow a number of logical operators.
		 * If so apply these operators to the values on the stack.
		 */
		while (*codep == C_AND || *codep == C_OR || *codep == C_XOR ||
		       *codep == C_IMP || *codep == C_EQV || *codep == C_NOT) {
			lestkp--;
			switch (*codep++) {

			case C_AND:
				if (*lestkp == DYNAMIC || *(lestkp - 1) == DYNAMIC) {
					*(lestkp - 1) = DYNAMIC;
				}
				else if (*lestkp != TRUE || *(lestkp - 1) != TRUE) {
					*(lestkp - 1) = FALSE;
				}
				break;

			case C_OR:
				if (*lestkp == TRUE || *(lestkp - 1) == TRUE) {
					*(lestkp - 1) = TRUE;
				}
				else if (*lestkp == DYNAMIC || *(lestkp - 1) == DYNAMIC) {
					*(lestkp - 1) = DYNAMIC;
				}
				break;

			case C_XOR:
				if (*lestkp == DYNAMIC || *(lestkp - 1) == DYNAMIC) {
					*(lestkp - 1) = DYNAMIC;
				}
				else if ((*lestkp == FALSE && *(lestkp - 1) == FALSE) ||
					 (*lestkp == TRUE && *(lestkp - 1) == TRUE)) {
					*(lestkp - 1) = FALSE;
				}
				else {
					*(lestkp - 1) = TRUE;
				}
				break;

			case C_IMP:
				if (*lestkp == DYNAMIC || *(lestkp - 1) == DYNAMIC) {
					*(lestkp - 1) = DYNAMIC;
				}
				else if (*lestkp == FALSE && *(lestkp - 1) == TRUE) {
					*(lestkp - 1) = FALSE;
				}
				else {
					*(lestkp - 1) = TRUE;
				}
				break;

			case C_EQV:
				if (*lestkp == DYNAMIC || *(lestkp - 1) == DYNAMIC) {
					*(lestkp - 1) = DYNAMIC;
				}
				else if ((*lestkp == FALSE && *(lestkp - 1) == TRUE) ||
					 (*lestkp == TRUE && *(lestkp - 1) == FALSE)) {
					*(lestkp - 1) = FALSE;
				}
				else {
					*(lestkp - 1) = TRUE;
				}
				break;

			case C_NOT:
				if (*lestkp == FALSE) {
					*lestkp = TRUE;
				}
				else if (*lestkp == TRUE) {
					*lestkp = FALSE;
				}
				lestkp++;
				break;
			}
		}
	}

	*bvalp = *(lestkp - 1);

	return(codep + 1);
}	/* end of evaltexpr() */



/*
 * Evaluate (if possible) an arithmetic expression.
 */

ipc *
evalexpr(codep, varp, destp)
ipc		*codep;		/* pointer to start of expression */
struct	varst	*varp;		/* pointer to locals area for picture */
struct	varst	*destp;		/* area receiving the result */
{
	ipc	*evexpr2();

	codep = evexpr2(codep, varp, Astkp);
	destp->v_val = Astkp->v_val;
	destp->v_flag = Astkp->v_flag;

	return(codep);
}	/* end of evalexpr() */



/*
 * Support function to evalexpr().
 */

ipc *
evexpr2(codep, varp, aestkp)
Register	ipc	*codep;		/* pointer to start of expression */
Register struct	varst	*varp;		/* pointer to locals area for picture */
Register struct	varst	*aestkp;	/* pointer into arithmetic stack */
{
	Register ipc	code;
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

	switch (*codep++) {

	case C_VAR:
		aestkp->v_val = (varp + *codep)->v_val;
		aestkp->v_flag = (varp + *codep)->v_flag;
		break;

	case C_CONST:
		aestkp->v_val = *(Constp + *codep);
		aestkp->v_flag = STATIC;
		break;

	case C_EXPR:
		while (*codep != C_END) {

			switch (*codep++) {

			case C_VAR:
				aestkp->v_val = (varp + *codep)->v_val;
				(aestkp++)->v_flag = (varp + *codep++)->v_flag;
				break;

			case C_CONST:
				aestkp->v_val = *(Constp + *codep++);
				(aestkp++)->v_flag = STATIC;
				break;

			case C_ADD:
				aestkp--;
				if (aestkp->v_flag != STATIC || (aestkp - 1)->v_flag != STATIC) {
					(aestkp - 1)->v_flag = DYNAMIC;
				}
				else {
					(aestkp - 1)->v_val += aestkp->v_val;
				}
				break;

			case C_SUB:
				aestkp--;
				if (aestkp->v_flag != STATIC || (aestkp - 1)->v_flag != STATIC) {
					(aestkp - 1)->v_flag = DYNAMIC;
				}
				else {
					(aestkp - 1)->v_val -= aestkp->v_val;
				}
				break;

			case C_MUL:
				aestkp--;
				if (aestkp->v_flag != STATIC || (aestkp - 1)->v_flag != STATIC) {
					(aestkp - 1)->v_flag = DYNAMIC;
				}
				else {
					(aestkp - 1)->v_val *= aestkp->v_val;
				}
				break;

			case C_DIV:
				aestkp--;
				if (aestkp->v_flag != STATIC || (aestkp - 1)->v_flag != STATIC) {
					(aestkp - 1)->v_flag = DYNAMIC;
				}
				else {
					(aestkp - 1)->v_val /= aestkp->v_val;
				}
				break;

			case C_EXP:
				aestkp--;
				if (aestkp->v_flag != STATIC || (aestkp - 1)->v_flag != STATIC) {
					(aestkp - 1)->v_flag = DYNAMIC;
				}
				else {
					(aestkp - 1)->v_val = pow((aestkp - 1)->v_val, aestkp->v_val);
				}
				break;

			case C_UMINUS:
				if ((aestkp - 1)->v_flag == STATIC) {
					(aestkp - 1)->v_val = -(aestkp - 1)->v_val;
				}
				break;

			case C_IFUNC:
				code = *codep++;
				if ((aestkp - 1)->v_flag == STATIC) {
					aestkp--;

					switch (code) {

					case IB_EXP:
						aestkp->v_val = exp(aestkp->v_val);
						break;

					case IB_LOG:
						aestkp->v_val = log(aestkp->v_val);
						break;

					case IB_LOG10:
						aestkp->v_val = log10(aestkp->v_val);
						break;

					case IB_SQRT:
						aestkp->v_val = sqrt(aestkp->v_val);
						break;

					case IB_SIN:
						aestkp->v_val = sin(aestkp->v_val);
						break;

					case IB_COS:
						aestkp->v_val = cos(aestkp->v_val);
						break;

					case IB_TAN:
						aestkp->v_val = tan(aestkp->v_val);
						break;

					case IB_ARCSIN:
						aestkp->v_val = asin(aestkp->v_val);
						break;

					case IB_ARCCOS:
						aestkp->v_val = acos(aestkp->v_val);
						break;

					case IB_ARCTAN:
						aestkp->v_val = atan(aestkp->v_val);
						break;

					case IB_ABS:
						if (aestkp->v_val < 0.0) {
							aestkp->v_val = -aestkp->v_val;
						}
						break;

					case IB_FLOOR:
						aestkp->v_val = floor(aestkp->v_val);
						break;

					case IB_CEIL:
						aestkp->v_val = ceil(aestkp->v_val);
						break;
					}
					aestkp++;
				}
				break;
			}
		}
		break;
	}

	return(codep + 1);
}	/* end of evexpr2() */



/*
 * Output the code for an object in the static part.
 */

statcode(code)
statc	code;
{
#ifdef PDEBUG
	char	*cp;

	switch (code) {
	case C_DOT:
		cp = "dot";
		break;

	case C_LINE:
		cp = "line";
		break;

	case C_BOX:
		cp = "box";
		break;

	case C_FILLBOX:
		cp = "fillbox";
		break;

	case C_ELLIPSE:
		cp = "ellipse";
		break;

	case C_PAINT:
		cp = "paint";
		break;

	case C_STRING:
		cp = "string";
		break;

	default:
		cp = "error";
		break;
	}
	printf("%s: ", cp);
#endif PDEBUG
	outsdata((char *)&code, sizeof(statc));

	return;
}	/* end of statcode() */



/*
 * Output a float value for an object in the static part.
 */

statval(val)
double	val;
{
#ifdef PDEBUG
	printf(" %g\n", val);
#endif PDEBUG
	outsdata((char *)&val, sizeof(double));

	return;
}	/* end of statval() */



/*
 * Output a float value and an increment/decrement flag for an object in
 * the static part.
 */

statmval(val, flags)
double	val;
statc	flags;
{
#ifdef PDEBUG
	int	c;

	c = ' ';
	if (flags & SF_INCR) {
		c = '+';
	}
	if (flags & SF_DECR) {
		c = '-';
	}
	printf(" %g:%c", val, c);
#endif PDEBUG
	outsdata((char *)&val, sizeof(double));
	outsdata((char *)&flags, sizeof(statc));

	return;
}	/* end of statmval() */



/*
 * Add data to the static part of the picture.
 */

outsdata(p, size)
char	*p;	/* pointer to data to add */
int	size;	/* size of data */
{
	Register struct	statblk	*sbp;	/* pointer to allocated block */
	char			*allocmem();

	do {
		if (Sbleft <= 0) {

			/*
			 * We have to allocate a new block.
			 */
			sbp = (struct statblk *)allocmem(sizeof(struct statblk));
			if (Sblastp != NULL) {
				Sblastp->sb_next = sbp;
			}
			else {
				Sblkp = sbp;
			}
			Sblastp = sbp;
			Statbp = &sbp->sb_data[0];
			Sbleft = SBLKSIZE;
		}
		*Statbp++ = *p++;
		Sbleft--;
		Statbsize++;
	} while (--size > 0);

	return;
}	/* end of outsdata() */



/*
 * Evaluate a coordinate (or a picture origin).
 */

evalcoord(xo, yo, xs, ys, xp, yp, tilt)
double	xo;		/* x origin of father picture */
double	yo;		/* y origin of father picture */
double	xs;		/* x size of father picture */
double	ys;		/* y size of father picture */
double	*xp;		/* pointer to x coordinate */
double	*yp;		/* pointer to y coordinate */
int	tilt;		/* tilt of father picture */
{
	double	tmp;	/* temporary used for swapping */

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

	case 2:		/* 180 degree */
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



/*
 * Adjust the increment/decrement modifier for a coordinate in a primitive
 * according to the tilt for the primitive.
 */

adjmodif(tilt, modxp, modyp)
int		tilt;		/* tilt for the primitive */
Register short	*modxp;		/* pointer to x modifier */
Register short	*modyp;		/* pointer to y modifier */
{
	Register short	tmp;	/* temporary */

	switch (tilt) {
	case 1:		/* 90 degrees */
		tmp = *modxp;
		*modxp = *modyp;
		*modyp = tmp;
		*modxp = invmod(*modxp);
		break;

	case 2:		/* 180 degrees */
		*modxp = invmod(*modxp);
		*modyp = invmod(*modyp);
		break;

	case 3:		/* 270 degrees */
		tmp = *modxp;
		*modxp = *modyp;
		*modyp = tmp;
		*modyp = invmod(*modyp);
		break;
	}

	return;
}	/* end of adjmodif() */



/*
 * Invert a increment/decrement modifier.
 */

int
invmod(mod)
int	mod;	/* old value of modifier */
{
	if (mod == C_ADD) {
		return(C_SUB);
	}
	if (mod == C_SUB) {
		return(C_ADD);
	}

	return(0);
}	/* end of invmod() */



/*
 * Generate code for one picture or primitive for the dynamic part of the
 * picture.
 */

dyngen(symp)
Register struct	symbst	*symp;	/* pointer to symbol table entry for picture */
{
	Register	ipc	*codep;		/* pointer into pseudo code */
	Register	ipc	*codep2;	/* pointer into pseudo code */
	ipc			*codepsav;	/* save of start of picture code */
	Register struct	symbst	*symp2;		/* table entry for refered picture */
	Register	int	cnt;		/* counter */
	Register	ipc	code;		/* save of pseudo code */
	Register	int	nindex;		/* index into dynamic part */
	Register	int	argoffs;	/* argument offset */
	ipc			*skipexpr();
	ipc			*skiptexpr();
	ipc			*nxtjmp();
	ipc			*mdynexpr();
	ipc			*dyntexpr();
	ipc			*dynexpr();

	codep = Prgmp + symp->s_prog;
	code = *codep;
	codep += 2;
	while (*codep == C_LOGIN || *codep == C_LOGOUT || *codep == C_DESCR) {
		if (*codep == C_DESCR) {
			codep += 5;
		}
		else {
			codep += 3;
		}
	}
	codepsav = codep;

	if (code == C_PICTURE) {

		/*
		 * The dynamic code for a picture is generated in a three
		 * pass procedure:
		 * 1) All jump destinations are found.
		 * 2) The destinations in the dynamic code part are computed.
		 * 3) The code for the dynamic part is generated.
		 */
		if (Jlbegp != NULL) {
			Jlbegp->j_dest = NULL;	/* empty the list with jump destinations */
		}

		/*
		 * Pass 1.
		 */
		while (*codep != C_END) {

			switch (*codep) {

			case C_ASSIGN:		/* assignment */
				codep = skipexpr(codep + 2);
				break;

			case C_IFGOTO:		/* conditional jump */
				addjump(codep);
				codep = skiptexpr(codep + 3);
				break;

			case C_TSTFALSE:	/* conditional jump */
				addjump(codep);
				codep = skiptexpr(codep + 2);
				break;

			case C_GOTO:		/* unconditional jump */
				addjump(codep);
				codep += 2;
				break;

			case C_REFER:		/* picture reference */
			case C_REFER | CF_DYNAMIC:
				symp2 = Symbp + *(codep + 1);
				cnt = symp2->s_args;
				codep += 2;
				while (--cnt >= 0) {
					codep = skipexpr(codep);
				}
				code = *codep++;
				if (code & PF_POS) {
					cnt = 4;
					if (code & PF_TILT) {
						cnt++;
					}
					do {
						codep = skipexpr(codep);
					} while (--cnt > 0);
				}
				break;
			}
		}

		/*
		 * Pass 2.
		 */
		codep = codepsav;
		nindex = Dynbsize;
		while (*codep != C_END) {

			/*
			 * Check if any jump to this address and if so save
			 * the corresponding address in the dynamic part.
			 */
			destchk(codep, nindex);

			switch (*codep) {

			case C_ASSIGN:
				codep2 = skipexpr(codep + 2);
				nindex += codep2 - codep;
				codep = codep2;
				break;

			case C_IFGOTO:
				codep2 = skiptexpr(codep + 3);
				nindex += codep2 - codep - 1;
				codep = codep2;
				break;

			case C_TSTFALSE:
				codep2 = skiptexpr(codep + 2);
				nindex += codep2 - codep;
				codep = codep2;
				break;

			case C_GOTO:
				codep += 2;
				nindex += 2;

				/*
				 * Skip possible not reachable code.
				 */
				if ((codep2 = nxtjmp(codep)) != NULL) {
					codep = codep2;
				}
				else {
					codep -= 2;
					*codep = C_END;
				}
				break;

			case C_REFER:
			case C_REFER | CF_DYNAMIC:
				symp2 = Symbp + *(codep + 1);
				codep2 = codep + 2;
				cnt = symp2->s_args;
				while (--cnt >= 0) {
					codep2 = skipexpr(codep2);
				}
				code = *codep2++;
				if (code & PF_POS) {
					cnt = 4;
					if (code & PF_TILT) {
						cnt++;
					}
					do {
						codep2 = skipexpr(codep2);
					} while (--cnt > 0);
				}
				if (*codep & CF_DYNAMIC) {

					/*
					 * This picture reference shall be
					 * included in the dynamic part.
					 */
					nindex += codep2 - codep;
				}
				codep = codep2;
				break;
			}
		}

		/*
		 * Check if any jump to the end of the picture.
		 */
		destchk(codep, nindex);
	}

	/*
	 * Pass 3.
	 * Now we are ready to generate the code.
	 */
	argoffs = symp->s_tmp + 5;
	codep = codepsav;
	cnt = *(Prgmp + symp->s_prog);
	symp->s_prog = Dynbsize;

	switch (cnt) {

	case C_DOT:
	case C_PAINT:
		codep = mdynexpr(codep, argoffs);
		codep = mdynexpr(codep, argoffs);
		codep = dynexpr(codep, argoffs);
		break;

	case C_LINE:
	case C_BOX:
	case C_FILLBOX:
	case C_ELLIPSE:
		codep = mdynexpr(codep, argoffs);
		codep = mdynexpr(codep, argoffs);
		codep = mdynexpr(codep, argoffs);
		codep = mdynexpr(codep, argoffs);
		codep = dynexpr(codep, argoffs);
		break;

	case C_STRING:
		codep = mdynexpr(codep, argoffs);
		codep = mdynexpr(codep, argoffs);
		codep = dynexpr(codep, argoffs);
		codep = dynexpr(codep, argoffs);
		putdyn((int)*codep++);		/* string index */
		cnt = *codep++;			/* value count */
		putdyn(cnt);
		while (--cnt >= 0) {
			codep = dynexpr(codep, argoffs);
		}
		break;

	case C_PICTURE:
		while (*codep != C_END) {

			switch (*codep++) {

			case C_ASSIGN:
				putdyn(C_ASSIGN);
				putdyn((int)(*codep + argoffs));
				codep = dynexpr(codep + 1, argoffs);
				break;

			case C_IFGOTO:
				putdyn(C_TSTFALSE);
				putdyn(newoffs(Dynbsize - 1, codep - 1 + *codep));
				codep = dyntexpr(codep + 2, argoffs);
				break;

			case C_TSTFALSE:
				putdyn(C_TSTFALSE);
				putdyn(newoffs(Dynbsize - 1, codep - 1 + *codep));
				codep = dyntexpr(codep + 1, argoffs);
				break;

			case C_GOTO:
				putdyn(C_GOTO);
				putdyn(newoffs(Dynbsize - 1, codep - 1 + *codep));
				if ((codep2 = nxtjmp(++codep)) != NULL) {
					codep = codep2;
				}
				break;

			case C_REFER:	/* picture reference not belonging to the dynamic part */
				symp2 = Symbp + *codep++;
				cnt = symp2->s_args;
				while (--cnt >= 0) {
					codep = skipexpr(codep);
				}
				code = *codep++;
				if (code & PF_POS) {
					cnt = 4;
					if (code & PF_TILT) {
						cnt++;
					}
					do {
						codep = skipexpr(codep);
					} while (--cnt > 0);
				}
				break;

			case C_REFER | CF_DYNAMIC:	/* include in dynamic part */
				putdyn(C_REFER);
				symp2 = Symbp + *codep++;
				if (symp2->s_id >= 0) {
					cnt = symp2->s_id;
				}
				else {
					cnt = symp2->s_next->s_id;
				}
				putdyn(cnt);
				cnt = symp2->s_args;
				while (--cnt >= 0) {
					codep = dynexpr(codep, argoffs);
				}
				putdyn((int)(code = *codep++));
				if (code & PF_POS) {
					cnt = 4;
					if (code & PF_TILT) {
						cnt++;
					}
					do {
						codep = dynexpr(codep, argoffs);
					} while (--cnt > 0);
				}
				break;
			}
		}
		putdyn(C_END);
		break;
	}

	return;
}	/* end of dyngen() */



/*
 * Add a jump destination to the list of jump destinations for the currently
 * processed picture.
 */

addjump(codep)
ipc	*codep;		/* pointer to the jump instruction */
{
	Register	ipc	*destp;		/* jump destination */
	Register struct	jmpdata	**jlpp;		/* pointer into jump list */
	char			*allocmem();

	destp = codep + *(codep + 1);
	jlpp = &Jlbegp;

	/*
	 * Check if the jump already is in the list.
	 */
	while (*jlpp != NULL && (*jlpp)->j_dest != NULL) {
		if ((*jlpp)->j_dest == destp) {
			return;		/* already in the list */
		}
		jlpp = &(*jlpp)->j_next;
	}

	/*
	 * Add the jump destination to the list.
	 */
	if (*jlpp != NULL) {
		if ((*jlpp)->j_next != NULL) {
			(*jlpp)->j_next->j_dest = NULL;
		}
	}
	else {
		*jlpp = (struct jmpdata *)allocmem(sizeof(struct jmpdata));
		(*jlpp)->j_next = NULL;
	}
	(*jlpp)->j_dest = destp;

	/*
	 * Compute the adjusted jump. This is the jump destination when jump to
	 * jumps are removed.
	 */
	while (*destp == C_GOTO) {
		destp += *(destp + 1);
	}
	(*jlpp)->j_adest = destp;

	return;
}	/* end of addjump() */



/*
 * Check if there is a jump to the specified object code address and if so
 * save the corresponding "executable" code address.
 */

destchk(codep, dynindex)
ipc	*codep;		/* pointer into object code */
int	dynindex;	/* index into "executable" code */
{
	Register struct	jmpdata	*jlp;	/* pointer into jump destination list */

	jlp = Jlbegp;
	while (jlp != NULL && jlp->j_dest != NULL) {
		if (jlp->j_adest == codep) {
			jlp->j_ndest = dynindex;
		}
		jlp = jlp->j_next;
	}

	return;
}	/* end of destchk() */



/*
 * Check if there are any jumps to the specified object code address and if
 * so return the address. If not return the smallest address greater than the
 * specified one with a jump to it.
 * If no such jump return NULL.
 */

ipc *
nxtjmp(codep)
Register ipc	*codep;		/* address to check */
{
	Register struct	jmpdata	*jlp;	/* pointer into jump destination list */
	Register	ipc	*newdp;	/* returned address */

	jlp = Jlbegp;
	while (jlp != NULL && jlp->j_dest != NULL) {
		if (codep == jlp->j_adest) {
			return(codep);
		}
		jlp = jlp->j_next;
	}

	jlp = Jlbegp;
	newdp = NULL;
	while (jlp != NULL && jlp->j_dest != NULL) {
		if (codep < jlp->j_adest) {
			if (newdp == NULL || newdp > jlp->j_adest) {
				newdp = jlp->j_adest;
			}
		}
		jlp = jlp->j_next;
	}

	return(newdp);
}	/* end of nxtjmp() */



/*
 * Output a modified (increment/decrement) arithmetic expression to the
 * dynamic part of the picture.
 */

ipc *
mdynexpr(codep, argoffs)
Register ipc	*codep;		/* pointer to expression */
Register int	argoffs;	/* argument offset */
{
	ipc	*dynexpr();

	codep = dynexpr(codep, argoffs);
	putdyn((int)*codep);

	return(codep + 1);
}	/* end of mdynexpr() */



/*
 * Output a logical test expression to the dynamic part of the picture.
 */

ipc *
dyntexpr(codep, argoffs)
Register ipc	*codep;		/* pointer to test expression */
Register int	argoffs;	/* argument offset */
{
	ipc	*dynexpr();

	while (*codep != C_END) {

		switch (*codep) {

		case C_CONST:
		case C_VAR:
		case C_EXPR:
			codep = dynexpr(codep, argoffs);
			break;

		default:	/* logical operator */
			putdyn((int)*codep++);
			break;
		}
	}
	putdyn(C_END);

	return(codep + 1);
}	/* end of dyntexpr() */



/*
 * Output an arithmetic expression to the dynamic part of the picture.
 */

ipc *
dynexpr(codep, argoffs)
Register ipc	*codep;		/* pointer to expression */
Register int	argoffs;	/* argument offset */
{
	putdyn((int)*codep);

	switch (*codep++) {

	case C_VAR:
		putdyn((int)(*codep + argoffs));
		break;

	case C_CONST:
		putdyn(inewconst((int)*codep));
		break;

	case C_EXPR:
		while (*codep != C_END) {
			putdyn((int)*codep);

			switch (*codep++) {

			case C_VAR:
				putdyn((int)(*codep++ + argoffs));
				break;

			case C_CONST:
				putdyn(inewconst((int)*codep++));
				break;

			case C_ADD:
			case C_SUB:
			case C_MUL:
			case C_DIV:
			case C_EXP:
			case C_UMINUS:
				break;

			case C_IFUNC:
				putdyn((int)*codep++);
				break;
			}
		}
		putdyn(C_END);
		break;
	}

	return(codep + 1);
}	/* end of dynexpr() */



/*
 * Return a new jump offset to be used in the dynamic part of the picture.
 */

int
newoffs(dynindex, destp)
int		dynindex;	/* current index into dynamic part */
Register ipc	*destp;		/* destination of the jump in the object code */
{
	Register struct	jmpdata	*jlp;	/* pointer into jump destinations list */

	jlp = Jlbegp;
	while (jlp != NULL && jlp->j_dest != NULL) {
		if (jlp->j_dest == destp) {
			return(jlp->j_ndest - dynindex);
		}
		jlp = jlp->j_next;
	}

	perrexit("internal linker error (dynamic jumps)");
}	/* end of newoffs() */



/*
 * Output data to the dynamic part of the picture.
 */

putdyn(code)
int	code;		/* data to output */
{
	Register struct	dynblk	*dbp;	/* pointer to allocated block */
	char			*allocmem();

	if (Dbleft <= 0) {

		/*
		 * We have to allocate a new block.
		 */
		dbp = (struct dynblk *)allocmem(sizeof(struct dynblk));
		if (Dblastp != NULL) {
			Dblastp->db_next = dbp;
		}
		else {
			Dblkp = dbp;
		}
		Dblastp = dbp;
		Dynbp = &dbp->db_data[0];
		Dbleft = DBLKSIZE;
	}
	*Dynbp++ = code;
	Dbleft--;
	Dynbsize++;

	return;
}	/* end of putdyn() */
