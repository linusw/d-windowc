/* sitoa.c */

/*
 * Convert an integer to a decimal ASCII string.
 */

/* 1986-11-23, Peter Andersson, Dataindustrier DIAB AB */

#define		WRKBLEN		(3 * sizeof(int))

#ifdef NOREGS
#define Register /* */
#else
#define Register register
#endif NOREGS


char *
sitoa(s, val)
Register char	*s;		/* destination pointer */
Register int	val;		/* value to convert */
{
	Register char	*cp;		/* pointer into work buffer */
	Register char	*cpe;		/* pointer to end of work buffer */
	char		buf[WRKBLEN];	/* work buffer */

	if (val < 0) {
		*s++ = '-';
		val = -val;
	}
	cp = cpe = &buf[WRKBLEN];
	do {
		*--cp = val % 10 + '0';
	} while ((val /= 10) > 0);

	while (cp < cpe) {
		*s++ = *cp++;
	}

	return(s);
}	/* end of sitoa() */
