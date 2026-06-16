/* parsesupport.c */

/*
 * Routines used during the parsing phase of the compilation.
 */

/* 1985-12-02, Peter Andersson, Dataindustrier DIAB AB */

/*
 * Functions in this file:
 *	insrword()
 *	rword()
 *	instmpsymb()
 *	inbuilt()
 *	initlocal()
 *	inslocsymb()
 *	localsymb()
 *	ins1pcod()
 *	ins2pcod()
 *	inssymb()
 *	insconst()
 *	inschar()
 *	getconst()
 *	argsave()
 *	locsave()
 *	fndsymb()
 *	evalhash()
 *	symbcmp()
 *	strcopy()
 *	strcomp()
 */

#include	<picture.h>
#include	"../h/defs.h"
#include	"../h/types.h"
#include	"../h/macros.h"
#include	"../h/globals.h"

#ifdef NOREGS
#define Register
#else
#define Register register
#endif



/*
 * This function is used to insert one reserved word into the symbol table.
 */

insrword(cp, code)
Register char	*cp;	/* pointer to reserved word */
int		code;	/* code for reserved word */
{
	Register struct	symbst	*symp;		/* pointer to symbol data */
	Register struct	symbst	**sympp;	/* pointer to next pointer */
	char			*allocmem();

	sympp = &Hashvect[evalhash(cp)];
	symp = *sympp;
	while (symp != NULL && strcomp(cp, &symp->s_name[0]) > 0) {
		sympp = &symp->s_next;
		symp = *sympp;
	}
	*sympp = (struct symbst *)allocmem(sizeof(struct symbst));
	(*sympp)->s_next = symp;
	symp = *sympp;
	strcopy(&symp->s_name[0], cp);
	symp->s_type = F_RWORD;
	symp->s_id = code;

	return;
}	/* end of insrword() */



/*
 * Check if an identifier is a reserved word. If so return the code for
 * the reserved word otherwise return a negative value.
 */

int
rword(cp)
Register char	*cp;	/* pointer to symbol */
{
	Register struct	symbst	*symp;	/* pointer to symbol data */
	Register	int	s;	/* status from compare */

	symp = Hashvect[evalhash(cp)];
	while (symp != NULL && (s = strcomp(cp, &symp->s_name[0])) > 0) {
		symp = symp->s_next;
	}
	if (symp == NULL || s != 0 || (symp->s_type & F_RWORD) == 0) {
		return(-1);	/* not a reserved word */
	}

	return(symp->s_id);
}	/* end of rword() */



/*
 * This function inserts a symbol into the temporary symbol save list.
 * A pointer to the element in the list holding the symbol is returned.
 */

struct tmpsymb *
instmpsymb(sp)
Register char	*sp;	/* pointer to symbol */
{
	Register struct	tmpsymb	*tsp;	/* pointer to next element in list */
	Register struct	tmpsymb	**tspp;	/* pointer to next pointer */
	char			*allocmem();

	/*
	 * Limit the length of the symbol.
	 */
	*(sp + MAXNAMELEN) = '\0';

	/*
	 * First try to find an identifier with the same name in the list.
	 */
	tsp = Symbsavp;
	while (tsp != NULL) {
		if (tsp->ss_used != 0 && strcomp(sp, &tsp->ss_name[0]) == 0) {

			/*
			 * Found an existing symbol with the same name.
			 */
			tsp->ss_used++;
			return(tsp);
		}
		tsp = tsp->ss_next;
	}

	/*
	 * Insert the new symbol in the list or add it at the end.
	 */
	tspp = &Symbsavp;
	tsp = *tspp;
	while (tsp != NULL) {
		if (tsp->ss_used == 0) {
			goto insert;
		}
		tspp = &tsp->ss_next;
		tsp = *tspp;
	}

	/*
	 * Add the symbol at the end of the list.
	 */
	*tspp = tsp = (struct tmpsymb *)allocmem(sizeof(struct tmpsymb));
	tsp->ss_next = NULL;
insert:
	tsp->ss_used = 1;
	strcopy(&tsp->ss_name[0], sp);

	return(tsp);
}	/* end of instmpsymb() */



/*
 * This function checks if an identifier is the name of an inbuilt function
 * and if so returns the code for it. If not, a negative value is returned.
 * This function does not free the temporary area holding the identifier.
 * This must be done by the caller.
 */

int
inbuilt(sp)
Register struct	tmpsymb	*sp;	/* identifier to check */
{
	Register char	**cpp;	/* pointer into list of names */
	Register int	code;	/* function code */

	/*
	 * Free the temporary area.
	 */
	sp->ss_used--;

	code = 0;
	cpp = &Inbuiltnames[0];
	while (*cpp != NULL) {
		if (strcomp(&sp->ss_name[0], *cpp++) == 0) {
			return(code);
		}
		code++;
	}

	/*
	 * It is not the name of an inbuilt function.
	 */
	return(-1);
}	/* end of inbuilt() */



/*
 * This function initializes the local symbol list.
 * This shall be done when a picture or a primitive header is encountered.
 */

initlocal()
{
	if (Loclstp != NULL) {
		Loclstp->ls_name[0] = '\0';
	}
	Argcnt = 0;

	return;
}	/* end of initlocal() */



/*
 * This function inserts a symbol in the linear list used to hold the local
 * symbols for a picture or a primitive.
 * If the symbol already is in the list an error message is displayed and
 * the global error flag set.
 */

inslocsymb(sp)
Register struct	tmpsymb	*sp;	/* pointer to local symbol to insert */
{
	Register struct	locsymb	*lsp;	/* pointer to next element in list */
	Register struct	locsymb	**lspp;	/* pointer to next pointer */
	char			*allocmem();

	/*
	 * Free the temporary area.
	 */
	sp->ss_used--;

	/*
	 * Go through all the symbols and check if the symbol already is in
	 * the list.
	 */
	lspp = &Loclstp;
	lsp = *lspp;
	while (lsp != NULL && lsp->ls_name[0] != '\0') {
		if (strcomp(&sp->ss_name[0], &lsp->ls_name[0]) == 0) {
			errnmline("multiple defined", &sp->ss_name[0]);
			return;
		}
		lspp = &lsp->ls_next;
		lsp = *lspp;
	}

	/*
	 * Add the symbol at the end of the list.
	 */
	if (lsp == NULL) {
		*lspp = lsp = (struct locsymb *)allocmem(sizeof(struct locsymb));
		lsp->ls_next = NULL;
	}
	else if (lsp->ls_next != NULL) {
		lsp->ls_next->ls_name[0] = '\0';
	}
	strcopy(&lsp->ls_name[0], &sp->ss_name[0]);
	Argcnt++;			/* one more local variable */

	return;
}	/* end of inslocsymb() */



/*
 * This function scans the list holding local symbols and returns an index
 * indicating which local symbol it was.
 * If the symbol is not in the list an error message is displayed and the
 * global error flag set.
 */

int
localsymb(sp)
Register struct	tmpsymb	*sp;	/* pointer to symbol */
{
	Register struct	locsymb	*lsp;	/* pointer into local symbols list */
	Register	int	index;	/* index for the symbol */

	/*
	 * Free the temporary area.
	 */
	sp->ss_used--;

	lsp = Loclstp;
	index = 0;
	while (lsp != NULL && lsp->ls_name[0] != '\0') {
		if (strcomp(&sp->ss_name[0], &lsp->ls_name[0]) == 0) {
			return(index);
		}
		lsp = lsp->ls_next;
		index++;
	}
	errnmline("undefined", &sp->ss_name[0]);

	return(0);
}	/* end of localsymb() */



/*
 * Insert one pseudo code word generated by the parse phase of the compilation.
 * A pointer to the inserted pseudo code word is returned.
 */

ipc *
ins1pcod(code)
ipc	code;
{
	Register struct	ipcblk	*tmpp;	/* pointer to allocated block */
	char			*allocmem();

	if (Ipcleft <= 0) {

		/*
		 * We have to allocate a new block.
		 */
		tmpp = (struct ipcblk *)allocmem(sizeof(struct ipcblk));
		if (Ipclastp != NULL) {
			Ipclastp->ip_next = tmpp;
		}
		else {
			Ipcodep = tmpp;
		}
		Ipclastp = tmpp;
		Ipcbp = &tmpp->ip_code[0];
		Ipcleft = IPCBLKSIZE;
	}
	*Ipcbp = code;
	Ipcleft--;
	Ipcindex++;

	return(Ipcbp++);
}	/* end of ins1pcod() */



/*
 * Insert two pseudo code words generated by the parse phase of the
 * compilation.
 */

ins2pcod(code1, code2)
ipc	code1;
ipc	code2;
{
	ins1pcod(code1);
	ins1pcod(code2);

	return;
}	/* end of ins2pcod() */



/*
 * Insert a symbol in the hashed symbol list.
 * A value which exclusively identifies the symbol is returned.
 */

hashpos
inssymb(sp, flags)
Register struct	tmpsymb	*sp;	/* pointer to structure holding new symbol */
long			flags;	/* type flags, i.e. local, picture, etc.
				   if zero, a picture reference is assumed */
{
	Register struct symbst	*symp;	/* pointer into linear list */
	Register struct	symbst	**sympp;/* pointer to last next pointer */
	Register	int	hash;	/* hash value */
	Register	int	pos;	/* position in linear list */
	Register	int	tmp;	/* temporary */
	char			*allocmem();

	hash = evalhash(&sp->ss_name[0]);
	sympp = &Hashvect[hash];
	symp = *sympp;
	pos = 0;

	/*
	 * Search for the symbol.
	 */
	while ((tmp = symbcmp(sp, symp)) > 0) {
		sympp = &symp->s_next;
		symp = *sympp;
		pos++;
	}

	if (tmp == 0) {

		/*
		 * The symbol is already in the list.
		 */
		if (flags == 0) {
			symp->s_ref++;	/* refered once more */
		}
		else if (symp->s_decl > 0) {
			errnmline("multiple defined", &symp->s_name[0]);
		}
	}
	else {

		/*
		 * Insert the symbol in the list.
		 */
		*sympp = (struct symbst *)allocmem(sizeof(struct symbst));
		(*sympp)->s_next = symp;
		symp = *sympp;
		strcopy(&symp->s_name[0], &sp->ss_name[0]);
		symp->s_ref = 0;
		symp->s_decl = 0;
		symp->s_type = 0;
		symp->s_args = -1;	/* do not know argument count yet */
	}
	if (flags == 0) {
		symp->s_ref++;
	}
	else {
		symp->s_prog = Ipcindex;
		symp->s_decl++;
	}
	symp->s_type |= flags;

	/*
	 * Free the temporary area.
	 */
	sp->ss_used--;

	return(MAKEHASH(hash, pos));
}	/* end of inssymb() */



/*
 * Install a constant (double) into the linear list holding constants.
 * A number indicating the position in the list is returned.
 */

int
insconst(cnst)
Register double cnst;		/* constant to install */
{
	Register	double	 *cnstp;	/* pointer into list */
	Register struct	constblk *cbp;		/* pointer to current block */
	Register struct	constblk *tmpp;		/* temporary */
	Register	int	 blkcnt;	/* size left in last block */
	Register	int	 index;		/* returned position */
	char			 *allocmem();

	index = 0;
	blkcnt = 0;
	cbp = NULL;
	while (index < Constcnt) {
		if (blkcnt <= 0) {

			/*
			 * Move to the next block.
			 */
			if (cbp == NULL) {
				cbp = Cblkp;
			}
			else {
				cbp = cbp->cb_next;
			}
			cnstp = &cbp->cb_const[0];
			blkcnt = CBLKSIZE;
		}
		if (*cnstp == cnst) {

			/*
			 * There is already a constant with the desired value
			 * in the list.
			 */
			return(index);
		}
		cnstp++;
		index++;
		blkcnt--;
	}

	/*
	 * Add the constant at the end of the list.
	 */
	if (Cblkleft <= 0) {
		tmpp = (struct constblk *)allocmem(sizeof(struct constblk));
		if (Cblkp == NULL) {
			Cblkp = tmpp;
		}
		else {
			cbp->cb_next = tmpp;
		}
		Cblkleft = CBLKSIZE;
		cnstp = &tmpp->cb_const[0];
	}
	Cblkleft--;
	Constcnt++;
	*cnstp = cnst;

	return(index);
}	/* end of insconst() */



/*
 * Insert one character in a string into the list holding strings.
 */

inschar(c)
int	c;	/* character to insert */
{
	Register struct	strblk	*tmpp;	/* pointer to allocated block */

	if (Sblkleft <= 0) {
		tmpp = (struct strblk *)allocmem(sizeof(struct strblk));
		if (Sblkp == NULL) {
			Sblkp = tmpp;
		}
		else {
			Slastp->sb_next = tmpp;
		}
		Slastp = tmpp;
		Sblkleft = SBLKSIZE;
	}
	Sblkleft--;
	Slastp->sb_str[Strindex++%SBLKSIZE] = c;

	return;
}	/* end of inschar() */



/*
 * Get the value of the constant indicated by the index.
 */

double
getconst(index)
int	index;		/* the index for the constant */
{
	Register	int	 cnt;		/* counter */
	Register struct	constblk *cbp;		/* pointer to constant block */

	cnt = index / CBLKSIZE;
	cbp = Cblkp;
	while (--cnt >= 0) {
		cbp = cbp->cb_next;
	}

	return(cbp->cb_const[index%CBLKSIZE]);
}	/* end of getconst() */



/*
 * Save the number of arguments for a picture or a primitive declaration or
 * reference.
 */

argsave()
{
	Register struct	symbst	*symp;
	struct		symbst	*fndsymb();

	symp = fndsymb(Lastsymb);
	if (symp->s_args < 0) {

		/*
		 * We have not have any idea of the argument count before.
		 */
		symp->s_args = Argcnt;
	}
	else if (symp->s_args != Argcnt) {
		errnmline("variable number of arguments", &symp->s_name[0]);
	}

	return;
}	/* end of argsave() */



/*
 * Save the sum of the argument count and the local variables count for the
 * picture or primitive currently being processed.
 */

locsave()
{
	struct	symbst	*fndsymb();

	fndsymb(Lastsymb)->s_locals = Argcnt;

	return;
}	/* end of locsave() */



/*
 * Given a value containing both the hash value and the position in the linear
 * list, this function returns a pointer to the structure containing data
 * about the symbol.
 */

struct symbst *
fndsymb(hashval)
hashpos	hashval;	/* value identifying the symbol */
{
	Register struct	symbst	*symp;	/* pointer into linked list */
	Register	int	i;	/* counter */

	symp = Hashvect[GHASHVAL(hashval)];
	i = GHASHPOS(hashval);
	while (--i >= 0) {
		symp = symp->s_next;
	}

	return(symp);
}	/* end of fndsymb() */



/*
 * This function computes a hash value for a symbol.
 */

int
evalhash(sp)
Register char	*sp;	/* pointer to symbol */
{
	Register int	val;	/* computed hash value */

	val = 0;
	while (*sp != '\0') {
		val = 10 * val + *sp++ - ' ';
	}
	if (val < 0) {
		val = -val;
	}

	return(val % HASHTABSIZE);
}	/* end of evalhash() */



/*
 * Compare two symbol names. The returned value is negative, zero, or positive
 * depending on if the first symbol is alphabetically (ASCII) less than, equal
 * to, or greater than the second symbol.
 * A negative value is returned if the second parameter is NULL.
 */

int
symbcmp(stp, symp)
struct	tmpsymb	*stp;		/* pointer to temporary symbol */
struct	symbst	*symp;		/* pointer to symbol in symbol list */
{
	Register char	*cp1;	/* pointer to first symbol */
	Register char	*cp2;	/* pointer to second symbol */

	if (symp == NULL) {
		return(-1);
	}
	cp1 = &stp->ss_name[0];
	cp2 = &symp->s_name[0];
	while (*cp1 != '\0' && *cp1 == *cp2) {
		cp1++;
		cp2++;
	}

	return(*cp1 - *cp2);
}	/* end of symbcmp() */



/*
 * Copy a string.
 */

strcopy(dp, sp)
Register char	*dp;	/* destination pointer */
Register char	*sp;	/* source pointer */
{
	while (*dp++ = *sp++)
		;

	return;
}	/* end of strcopy() */



/*
 * Compare two strings.
 */

int
strcomp(cp1, cp2)
Register char	*cp1;
Register char	*cp2;
{
	while (*cp1 != '\0' && *cp1 == *cp2) {
		cp1++;
		cp2++;
	}

	return(*cp1 - *cp2);
}	/* end of strcomp() */
