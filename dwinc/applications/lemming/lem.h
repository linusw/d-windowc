/*
 * lem.h - lone include file for lem(ming) editor
 *
 * copyright (c) by Alan W. Paeth, 1987. All rights reserved.
 */

#include	<stdio.h>
#include	<string.h>
#include	<ctype.h>

#define		VERNO		1

/*
 * Useful arithmetic functions.
 */
#define		MIN(a, b)	((a) < (b) ? (a) : (b))
#define		MAX(a,b)	((a) > (b) ? (a) : (b))
#define		ABS(a)		((a) > 0 ? (a) : (-(a)))
#define		C(a)		('a' & 0x1f)
#define		UC(c)		(islower((c)) ? toupper((c)) : (c))

typedef	struct {
	char	stat;		/* DEL, UNDEL, SEL */
	char	group;		/* group id (or zero) */
	char	type;		/* LINE, TEXT, ELLI, BOX */
	char	align;		/* ALIGNLEFT, ALIGNRGHT, ALIGNCENT */
	char	emph;		/* EMPHNONE, EMPHBOLD, EMPHITAL */
	char	size;		/* 1..10 */
	short	x0;		/* screen coordinates/bounding box */
	short	y0;		/* screen coordinates/bounding box */
	short	x1;		/* screen coordinates/bounding box */
	short	y1;		/* screen coordinates/bounding box */
	char	*text;		/* string pointer if text */
} *pel, el;

/*
 * Field access.
 */
#define	Ostat	(objs[i]->stat)
#define	Ogroup	(objs[i]->group)
#define	Otype	(objs[i]->type)
#define	Oalign	(objs[i]->align)
#define	Oemph	(objs[i]->emph)
#define	Osize	(objs[i]->size)
#define	Osizer	((Osize >= rclen) ? 1 : Osize)
#define	Otext	(objs[i]->text)
#define	Oxs	(objs[i]->x0)
#define	Oys	(objs[i]->y0)
#define	Oxe	(objs[i]->x1)
#define	Oye	(objs[i]->y1)

/*
 * More efficient versions of the above field access macros (PAn).
 */
#define	POstat	(objp->stat)
#define	POgroup	(objp->group)
#define	POtype	(objp->type)
#define	POalign	(objp->align)
#define	POemph	(objp->emph)
#define	POsize	(objp->size)
#define	POsizer	((POsize >= rclen) ? 1 : POsize)
#define	POtext	(objp->text)
#define	POxs	(objp->x0)
#define	POys	(objp->y0)
#define	POxe	(objp->x1)
#define	POye	(objp->y1)

/*
 * Derived field access.
 */
#define	Ox	((objs[i]->x0 + objs[i]->x1 + 1) / 2)
#define	Oy	((objs[i]->y0 + objs[i]->y1 + 1) / 2)
#define	Ow	(objs[i]->x1 - objs[i]->x0)
#define	Oh	(objs[i]->y1 - objs[i]->y0)
#define	Oxl	(MIN(objs[i]->x0, objs[i]->x1))
#define	Oyl	(MIN(objs[i]->y0, objs[i]->y1))
#define	Oxh	(MAX(objs[i]->x0, objs[i]->x1))
#define	Oyh	(MAX(objs[i]->y0, objs[i]->y1))

#define	Oxlt	(Oalign == ALIGNCENT ? Oxs - Oxe / 2 : (Oalign == ALIGNLEFT ? Oxs : Oxs - Oxe))
#define	Oylt	(Oys - Oye / 2)
#define	Oxht	(Oxlt + Oxe)
#define	Oyht	(Oylt + Oye)
#define	Oxcen	(Otype == TEXT ? Oxs : Ox)
#define	Oycen	(Otype == TEXT ? Oys : Oy)

#define	Osel	(objs[i]->stat == SEL)
#define	Oundel	(objs[i]->stat == UNDEL)
#define	Odel	(objs[i]->stat == DEL)
#define	Onotdel	(objs[i]->stat != DEL)

/*
 * More efficient versions of the above derived field access macros (PAn).
 */
#define	POx	 ((objp->x0 + objp->x1 + 1) / 2)
#define	POy	 ((objp->y0 + objp->y1 + 1) / 2)
#define	POw	 (objp->x1 - objp->x0)
#define	POh	 (objp->y1 - objp->y0)
#define	POxl	 (MIN(objp->x0, objp->x1))
#define	POyl	 (MIN(objp->y0, objp->y1))
#define	POxh	 (MAX(objp->x0, objp->x1))
#define	POyh	 (MAX(objp->y0, objp->y1))

#define	POxlt	 (POalign == ALIGNCENT ? POxs - POxe / 2 : (POalign == ALIGNLEFT ? POxs : POxs - POxe))
#define	POylt	 (POys - POye / 2)
#define	POxht	 (POxlt + POxe)
#define	POyht	 (POylt + POye)
#define	POxcen	 (POtype == TEXT ? POxs : POx)
#define	POycen	 (POtype == TEXT ? POys : POy)

#define	POsel	 (objp->stat == SEL)
#define	POundel	 (objp->stat == UNDEL)
#define	POdel	 (objp->stat == DEL)
#define	POnotdel (objp->stat != DEL)

/*
 * Bounds limits.
 */
#define		MAXOBJS		2000
#define		MAXCHAR		60

/*
 * .lemrc information.
 */
typedef	struct {
	int	psize;
	int	thick;
	char	*dsp;
	char	*tyr;
	char	*tyb;
	char	*tyi;
	char	*psr;
	char	*psb;
	char	*psi;
} *pfontdir, fontdir;


/*
 * file name (conventions).
 */
#define		RCNAME		".lemrc"
#define		LEMEXTN		"lem"

/*
 * Initialization defaults (for .rc file in lemrc.c).
 */
#define		RCLINE		120
#define		RCLEN		10
#define		RCWIDTH		9

#define		DEFPSIZEFT	12
#define		DEFDENSEFT	1.0
#define		DEFIKRFT	"TimesRom"
#define		DEFTYRFT	"TR"
#define		DEFTYBFT	"TB"
#define		DEFTYIFT	"TB"
#define		DEFPSRFT	"Times-Roman"
#define		DEFPSBFT	"Times-Bold"
#define		DEFPSIFT	"Times-Italic"

/*
 * System color aliases.
 */
#define		DRAWCOL		cwhite
#define		SELECTCOL	cred
#define		ERASECOL	cblack
#define		MARKONOBJCOL	cred
#define		MARKONREGCOL	cgreen
#define		HELPCOL		cgreen
#define		MARKOFFCOL	cblack
#define		TICKONCOL	cwhite
#define		TICKOFFCOL	cblack

/*
 * Event types.
 */
#define		NOEVT		0
#define		ALPHA		1
#define		CNTRL		2
#define		MOUSE		3

/*
 * Geometric tolerances.
 */
#define		ENDTOL		5	/* near endpoints of lines */
#define		MARKTOL		5	/* near a mark */
#define		DRAGTOL		5	/* dragging otherwise */
#define		FLATTOL		15	/* rectilinear lines */
#define		SELTOL		15	/* near selection points */
#define		SHRTTOL		5	/* lines may not be (entered) any shorter */
#define		LINETOL		5	/* perp distance to a line */
#define		TEXTTOL		0	/* text bounding box extra margins (usually no slop) */
#define		SPLTTOL		3	/* do not split lines <^K> if made this short */

#define		TUGPROX		2	/* when towing objects */
#define		ARROWLEN	8	/* arrowhead length */
#define		MINTICK		8	/* minimum VISIBLE tick spacing */
#define		DEFCOPYWID	16	/* default copy width when gridding is off */

/*
 * Type modes.
 */

#define		LINE		'L'
#define		TEXT		'T'
#define		ELLI		'E'
#define		BOX		'B'

/*
 * Status modes.
 */
#define		DEL		'D'
#define		UNDEL		'U'
#define		SEL		'S'

/*
 * Align modes.
 */
#define		ALIGNLEFT	'L'
#define		ALIGNRGHT	'R'
#define		ALIGNCENT	'C'

/*
 * Emphasis modes.
 */
#define		EMPHNONE	'N'
#define		EMPHBOLD	'B'
#define		EMPHITAL	'I'

/*
 * Define system font (for help text and unknown fonts).
 */
#define		SYSFONT		1

/*
 * Generic object operations.
 */
#define		SELECT		1
#define		DESELECT	2
#define		DELETE		3
#define		UNDELETE	4

/*
 * Undo flags.
 */
#define		UNDOMOVE	'M'
#define		UNDOTUG		'T'
#define		UNDOAFF		'A'
#define		UNDODEL		'D'
#define		UNDONONE	'N'

/*
 * Application specific.
 */
#define		MARKSIZE	2

/*
 * Externals (see also lemglobal.c).
 */
extern	char	*firstfile;

extern	int	screenw, screenh, cred, cgreen, cblack, cwhite;
extern	int	changes, tickflag, ticksize, tickdot, tx, ty, txoff, tyoff;
extern	int	markx, marky, markon, markobj;
extern	int	anysel;
extern	char	gtype, galign, gemph, gsize;

extern	char	undo;
extern	int	unx, uny, unxe, unye;
extern	double	un11, un12, un21, un22;

extern	int	fontsize[RCLEN];
extern	char	*picfont[RCLEN], *postfont[RCLEN], *xfont[RCLEN], *ikfont[RCLEN];

extern	pel	objs[MAXOBJS];
extern	int	lastobj;

extern	fontdir	lemfont[RCLEN];

extern	int	rclen;

extern	char	line[MAXCHAR], msgtext[MAXCHAR], prompttext[MAXCHAR];

/*
 * Forward refenreces.
 */
char	*salloc(), *prompt(), getstroke();
