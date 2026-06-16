/* sformat.h */

/*
 * This is a modified and stripped down version of sprintf(). Except for the
 * format string it just handles floating point parameters.
 */

/* 1986-04-10, Peter Andersson, Dataindustrier DIAB AB */

/*
 * Functions in this file:
 *	sformat()
 */


#define		MAXECVT		18	/* max. total number of digits in E format */
#define		MAXFCVT		60	/* max. number of digits after decimal point in F format */
#define		MAXFSIG		18	/* max. significant figures in a floating-point number */
#define		MAXESIZ		5	/* max. number of characters in an exponent (e+308) */
#define		MAXEXP		310	/* max (positive) exponent or greater */

/*
 * Format flags.
 */
#define		F_PLUS		(1 << 0)	/* + format flag */
#define		F_MINUS		(1 << 1)	/* - format flag */
#define		F_BLANK		(1 << 2)	/* blank format flag */
#define		F_SHARP		(1 << 3)	/* # format flag */

#define		TONUMBER(x)	((x) - '0')	/* convert a digit character to the corresponding number */
#define		TODIGIT(x)	((x) + '0')	/* convert a number (0 - 9) to the corresponding digit */
#define		MAX(a,b)	((a) > (b) ? (a) : (b))
#define		MIN(a,b)	((a) < (b) ? (a) : (b))

#ifdef NOREGS
#define Register /* */
#else
#define Register register
#endif NOREGS


int
sformat(format, vcnt, vp, destp, maxlen)
char	*format;	/* format string */
int	vcnt;		/* floating point values count */
double	*vp;		/* pointer to floating point values */
char	*destp;		/* pointer to area to receive formatted string */
int	maxlen;		/* maximal length of generated string */
{
	Register char	*cp;		/* current position in format */
	Register int	count;		/* output character count */
	Register char	*bp;		/* starting point for value to be printed */
	Register char	*p;		/* ending point for value to be printed */
	Register int	width;		/* field width */
	Register int	prec;		/* field precision */
	char		fcode;		/* format code */
	int		lzero;		/* # of padding zeroes required on the left */
	char		fflags;		/* format flags */
	char		prefix;		/* sign or empty ('\0') */
	char		*suffixp;	/* pointer to exponent or empty */
	int		rzero;		/* # of padding zeroes required on the right */
	double		dval;		/* the value being converted */
	int		decpt;		/* output value from fcvt() and ecvt() */
	int		sign;		/* output value from fcvt() and ecvt() */
	int		k;		/* various uses */
	int		n;		/* various uses */
	char		expbuf[MAXESIZ+1];	/* buffer to create exponent */
#if (MAXFCVT + MAXEXP > MAXECVT)
	char		buf[MAXFCVT+MAXEXP+1];	/* values are developed in this buffer */
#else
	char		buf[MAXECVT+1];		/* values are developed in this buffer */
#endif
	char		*fcvt();
	char		*ecvt();

	cp = format;
	count = 0;

	/*
	 * The main loop -- this loop goes through one iteration
	 * for each ordinary character or format specification.
	 */
	while (*cp != '\0') {
		if (*cp != '%') {

			/*
			 * Ordinary (non-%) character.
			 */
			if (count < maxlen) {
				*destp++ = *cp;
				count++;
			}
			cp++;
		}
		else {

			/*
			 * % has been found.
			 * First, parse the format specification.
			 *
			 * Scan the <flags>.
			 */
			fflags = 0;

		scan:	switch (*++cp) {

			case '+':
				fflags |= F_PLUS;
				goto scan;

			case '-':
				fflags |= F_MINUS;
				goto scan;

			case ' ':
				fflags |= F_BLANK;
				goto scan;

			case '#':
				fflags |= F_SHARP;
				goto scan;
			}

			/*
			 * Scan the field width.
			 */
			if (*cp == '*') {
				if (vcnt <= 0) {
					width = 0;
				}
				else {
					width = (int)*vp;
					vp++;
					vcnt--;
				}
				if (width < 0) {
					width = -width;
					fflags |= F_MINUS;
				}
				cp++;
			}
			else {
				width = 0;
				while (*cp >= '0' && *cp <= '9') {
					n = TONUMBER(*cp++);
					width = width * 10 + n;
				}
			}

			/*
			 * Scan the precision.
			 */
			if (*cp != '.') {
				prec = -1;
			}
			else {

				/*
				 * '*' instead of digits?
				 */
				if (*++cp == '*') {
					if (vcnt <= 0) {
						prec = 0;
					}
					else {
						prec = (int)*vp;
						vp++;
						vcnt--;
					}
					cp++;
				}
				else {
					prec = 0;
					while (*cp >= '0' && *cp <= '9') {
						n = TONUMBER(*cp++);
						prec = prec * 10 + n;
					}
				}
			}

			/*
			 * The character addressed by cp must be the
			 * format letter -- there is nothing left for
			 * it to be.
			 *
			 * The status of the +, -, #, and blank
			 * format flags are reflected by the flags
			 * F_PLUS, F_MINUS, F_SHARP, and F_BLANK,
			 * respectively.
			 * "width" and "prec" contain numbers
			 * corresponding to the digit strings
			 * before and after the decimal point,
			 * respectively. If there was no decimal
			 * point, "prec" is -1.
			 *
			 * The following switch sets things up
			 * for printing.  What ultimately gets
			 * printed will be padding blanks, a prefix,
			 * left padding zeroes, a value, right padding
			 * zeroes, a suffix, and more padding
			 * blanks.  Padding blanks will not appear
			 * simultaneously on both the left and the
			 * right.  Each case in this switch will
			 * compute the value, and leave in several
			 * variables the information necessary to
			 * construct what is to be printed.
			 *
			 * The prefix is a sign, a blank, or null,
			 * and is in "prefix".
			 *
			 * The suffix is either null or an exponent,
			 * and is addressed by "suffixp".
			 *
			 * The value to be printed starts at "bp"
			 * and continues up to and not including "p".
			 *
			 * "lzero" and "rzero" will contain the number
			 * of padding zeroes required on the left
			 * and right, respectively.  If either of
			 * these variables is negative, it will be
			 * treated as if it were zero.
			 *
			 * The number of padding blanks, and whether
			 * they go on the left or the right, will be
			 * computed on exit from the switch.
			 */
			lzero = 0;
			prefix = '\0';
			rzero = lzero;
			suffixp = "";
			switch (fcode = *cp++) {

			case 'E':
			case 'e':

				/*
				 * E-format.  The general strategy
				 * here is fairly easy: we take
				 * what ecvt() gives us and re-format it.
				 *
				 * Establish default precision.
				 */
				if (prec < 0) {
					prec = 6;
				}

				/*
				 * Fetch the value.
				 */
				if (vcnt <= 0) {
					dval = 0.0;
				}
				else {
					dval = *vp;
					vp++;
					vcnt--;
				}

				/*
				 * Develop the mantissa.
				 */
				bp = ecvt(dval, MIN(prec + 1, MAXECVT), &decpt, &sign);

				/*
				 * Determine the prefix.
				 */
e_merge:
				if (sign != 0) {
					prefix = '-';
				}
				else if (fflags & F_PLUS) {
					prefix = '+';
				}
				else if (fflags & F_BLANK) {
					prefix = ' ';
				}

				/*
				 * Place the first digit in the buffer.
				 */
				p = &buf[0];
				*p++ = (*bp != '\0') ? *bp++ : '0';

				/*
				 * Put in a decimal point if needed.
				 */
				if (prec != 0 || (fflags & F_SHARP)) {
					*p++ = '.';
				}

				/*
				 * Create the rest of the mantissa.
				 */
				rzero = prec;
				while (rzero > 0 && *bp!= '\0') {
					rzero--;
					*p++ = *bp++;
				}
				bp = &buf[0];

				/*
				 * Create the exponent.
				 */
				suffixp = &expbuf[MAXESIZ];
				*suffixp = '\0';
				if (dval != 0.0) {
					n = decpt - 1;
					if (n < 0) {
						n = -n;
					}
					while (n != 0) {
						*--suffixp = TODIGIT(n % 10);
						n /= 10;
					}
				}

				/*
				 * Prepend leading zeroes to the exponent.
				 */
				while (suffixp > &expbuf[MAXESIZ-2]) {
					*--suffixp = '0';
				}

				/*
				 * Put in the exponent sign.
				 */
				*--suffixp = (decpt > 0 || dval == 0.0) ? '+' : '-';

				/*
				 * Put in the e.
				 */
				*--suffixp = (fcode >= 'A' && fcode <= 'Z') ? 'E' : 'e';
				break;

			case 'f':

				/*
				 * F-format floating point.  This is
				 * a good deal less simple than E-format.
				 * The overall strategy will be to call
				 * fcvt(), reformat its result into buf[],
				 * and calculate how many trailing
				 * zeroes will be required.  There will
				 * never be any leading zeroes needed.
				 *
				 * Establish default precision.
				 */
				if (prec < 0) {
					prec = 6;
				}

				/*
				 * Fetch the value.
				 */
				if (vcnt <= 0) {
					dval = 0.0;
				}
				else {
					dval = *vp;
					vp++;
					vcnt--;
				}

				/*
				 * Do the conversion.
				 */
				bp = fcvt(dval, MIN(prec, MAXFCVT), &decpt, &sign);

				/*
				 * Determine the prefix.
				 */
f_merge:
				if (sign != 0 && decpt > -prec && *bp != '\0' && *bp != '0') {
					prefix = '-';
				}
				else if (fflags & F_PLUS) {
					prefix = '+';
				}
				else if (fflags & F_BLANK) {
					prefix = ' ';
				}

				/*
				 * Initialize buffer pointer.
				 */
				p = &buf[0];

				/*
				 * Emit the digits before the decimal point.
				 */
				n = decpt;
				k = 0;
				if (n <= 0) {
					*p++ = '0';
				}
				else {
					do {
						if (*bp == '\0' || k >= MAXFSIG) {
							*p++ = '0';
						}
						else {
							*p++ = *bp++;
							k++;
						}
					} while (--n != 0);
				}

				/*
				 * Decide whether we need a decimal point.
				 */
				if ((fflags & F_SHARP) || prec > 0) {
					*p++ = '.';
				}

				/*
				 * Digits (if any) after the decimal point.
				 */
				n = MIN(prec, MAXFCVT);
				rzero = prec - n;
				while (--n >= 0) {
					if (++decpt <= 0 || *bp == '\0' || k >= MAXFSIG) {
						*p++ = '0';
					}
					else {
						*p++ = *bp++;
						k++;
					}
				}
				bp = &buf[0];
				break;

			case 'G':
			case 'g':

				/*
				 * g-format.  We play around a bit
				 * and then jump into e or f, as needed.
				 *
				 * Establish default precision.
				 */
				if (prec < 0) {
					prec = 6;
				}

				/*
				 * Fetch the value.
				 */
				if (vcnt <= 0) {
					dval = 0.0;
				}
				else {
					dval = *vp;
					vp++;
					vcnt--;
				}

				/*
				 * Do the conversion.
				 */
				bp = ecvt(dval, MIN(prec, MAXECVT), &decpt, &sign);
				if (dval == 0.0) {
					decpt = 1;
				}

				k = prec;
				if ((fflags & F_SHARP) == 0) {
					n = strlen(bp);
					if (n < k) {
						k = n;
					}
					while (k >= 1 && *(bp + k - 1) == '0') {
						k--;
					}
				}
					
				if (decpt < -3 || decpt > prec) {
					prec = k - 1;
					goto e_merge;
				}
				else {
					prec = k - decpt;
					goto f_merge;
				}

			case '\0':
				cp--;
				break;

			/* case '%': */
			default:
				p = bp = &fcode;
				p++;
				break;

			}

			if (fcode != '\0') {

				/*
				 * Calculate number of padding blanks.
				 */
				k = width - ((rzero < 0) ? 0 : rzero) - strlen(suffixp) -
				    (p - bp) - ((lzero < 0) ? 0 : lzero);
				if (prefix != '\0') {
					k--;
				}

				/*
				 * Blanks on left if required.
				 */
				if ((fflags & F_MINUS) == 0) {
					while (--k >= 0) {
						if (count < maxlen) {
							*destp++ = ' ';
							count++;
						}
					}
				}

				/*
				 * Prefix, if any.
				 */
				if (prefix != '\0') {
					if (count < maxlen) {
						*destp++ = prefix;
						count++;
					}
				}

				/*
				 * Zeroes on the left.
				 */
				while (--lzero >= 0) {
					if (count < maxlen) {
						*destp++ = '0';
						count++;
					}
				}

				/*
				 * The value itself.
				 */
				while (bp < p) {
					if (count < maxlen) {
						*destp++ = *bp;
						count++;
					}
					bp++;
				}

				/*
				 * Zeroes on the right.
				 */
				while (--rzero >= 0) {
					if (count < maxlen) {
						*destp++ = '0';
						count++;
					}
				}

				/*
				 * The suffix.
				 */
				while (*suffixp != '\0') {
					if (count < maxlen) {
						*destp++ = *suffixp;
						count++;
					}
					suffixp++;
				}

				/*
				 * Blanks on the right if required.
				 */
				if (fflags & F_MINUS) {
					while (--k >= 0) {
						if (count < maxlen) {
							*destp++ = ' ';
							count++;
						}
					}
				}
			}
		}
	}

	return(count);
}	/* end of sformat() */
