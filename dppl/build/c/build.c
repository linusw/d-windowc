/* build.c */

/*
 * This file contains functions to handle the building of pictures in the
 * drawing area for the Picture Building program.
 */

/* 1986-04-29, Peter Andersson, Dataindustrier DIAB AB */

/*
 * Functions in this file:
 *	pbuild()
 *	insubp()
 *	indot()
 *	inline()
 *	inbox()
 *	infbox()
 *	inellip()
 *	inpaint()
 *	instring()
 *	dspobject()
 *	rubline()
 *	rubbox()
 *	invbox()
 *	rubellip()
 *	isqrt()
 *	fontdata()
 */

#include	<dwinc.h>
#include	<picture.h>
#include	"../h/display.h"
#include	"../h/draw.h"
#include	"../h/icon.h"
#include	"../h/defs.h"
#include	"../h/structs.h"
#include	"../h/globals.h"

#ifdef NOREGS
#define Register /* */
#else
#define Register register
#endif NOREGS



/*
 * This function is called when a mouse report sequence may have been received.
 * If it is not a mouse report sequence, the first character which is not
 * recognized is returned. If it is a mouse report sequence, a negative value
 * is returned.
 */

int
pbuild()
{
	Register int	c;	/* character code */
	Register int	x;	/* x coordinate of mouse position */
	Register int	y;	/* y coordinate of mouse position */
	Register int	bstat;	/* status of mouse button */

	if ((c = readchar()) != ':') {
		return(c);
	}

	/*
	 * Get x coordinate of the mouse.
	 */
	x = 0;
	while ((c = readchar()) >= '0' && c <= '9') {
		x = 10 * x + c - '0';
	}
	if (c != ';') {
		return(c);
	}

	/*
	 * Get the y coordinate of the mouse.
	 */
	y = 0;
	while ((c = readchar()) >= '0' && c <= '9') {
		y = 10 * y + c - '0';
	}
	if (c != ';') {
		return(c);
	}

	/*
	 * Get the status of the mouse button.
	 */
	bstat = 0;
	while ((c = readchar()) >= '0' && c <= '9') {
		bstat = 10 * bstat + c - '0';
	}
	if (c != EP_MREP) {
		return(c);
	}

	x -= XOBUILDA;
	y -= YOBUILDA;
	if (bstat == PRESSED && x >= 0 && x < XSBUILDA && y >= 0 && y < YSBUILDA) {

		/*
		 * The mouse button is depressed and we point inside the
		 * picture building area.
		 */
		if (Pictprim >= SPICTCOD && Pictprim < SPICTCOD + SPICTCNT) {

			/*
			 * We want to draw a picture in the building area.
			 */
			insubp(x, y);
		}
		else {

			switch (Pictprim) {

			case PRIMCOD + DOTCOFFS:	/* draw a dot */
				indot(x, y);
				break;

			case PRIMCOD + LINCOFFS:	/* draw a line */
				inline(x, y);
				break;

			case PRIMCOD + BOXCOFFS:	/* draw a box */
				inbox(x, y);
				break;

			case PRIMCOD + FBXCOFFS:	/* draw a fillbox */
				infbox(x, y);
				break;

			case PRIMCOD + ELPCOFFS:	/* draw an ellipse */
				inellip(x, y);
				break;

			case PRIMCOD + PNTCOFFS:	/* paint an area */
				inpaint(x, y);
				break;

			case PRIMCOD + STRCOFFS:	/* write a string */
				instring(x, y);
				break;
			}
		}
	}

	return(-1);
}	/* end of pbuild() */



/*
 * This function is called when we want to add a new subpicture to the contents
 * of the drawing area.
 */

insubp(x1, y1)
int	x1;	/* x coordinate relative drawing area of one corner of subpicture */
int	y1;	/* y coordinate relative drawing area of one corner of subpicture */
{
	Register struct	object	*objp;	/* pointer to new object data */
	Register	char	*cp;	/* pointer into output buffer */
	int			x2;	/* x coordinate of second corner */
	int			y2;	/* y coordinate of second corner */
	Register	int	tilt;	/* the tilt of the picture (0 - 3) */
	Register	int	tmp;	/* temporary used for swapping */
	char			*m_alloc();
	char			*m_find();
	char			*dspobject();

	/*
	 * Get the opposite corner of the subpicture.
	 */
	if (rubbox(x1, y1, &x2, &y2) == OK) {

		/*
		 * Compute the desired tilt of the subpicture.
		 */
		tilt = 0;
		if (x1 < x2 && y1 < y2) {
			tilt = 1;	/* 90 degrees tilt */
		}
		else if (x1 > x2 && y1 < y2) {
			tilt = 2;	/* 180 degrees tilt */
		}
		else if (x1 > x2 && y1 > y2) {
			tilt = 3;	/* 270 degrees tilt */
		}

		/*
		 * Make x1,y1 the lower left corner and compute the width
		 * and the height.
		 */
		if (x1 > x2) {
			tmp = x1;
			x1 = x2;
			x2 = tmp;
		}
		if (y1 > y2) {
			tmp = y1;
			y1 = y2;
			y2 = tmp;
		}
		x2 -= x1 - 1;
		y2 -= y1 - 1;

		/*
		 * Find the subpicture in the symbol table.
		 */
		cp = m_find(MR_STBL, 0);
		while (((struct symbst *)cp)->s_id != Pictcho) {
			cp += sizeof(struct symbst);
		}

		/*
		 * Interprete the picture.
		 */
		if (intpict((struct symbst *)cp, x2, y2, Pictobjid, tilt) != OK) {
			return;		/* error when interpreting the picture */
		}

		if (Objcnt % OBJBLK == 0) {

			/*
			 * We have to allocate a new block of memory.
			 */
			if ((Objp = (struct object *)m_alloc((long)(OBJBLK * sizeof(struct object)),
			     MR_OBJECT, 0)) == NULL) {

				/*
				 * Failed to allocate memory. Free the data
				 * areas produced when interpreting the
				 * picture.
				 */
				rmpict(Pictobjid);
				return;
			}
		}
		Objcnt++;
		objp = Objp++;
		objp->ob_type = OB_PICT;
		objp->ob_data.ob_pict.sp_pno = Pictcho;
		objp->ob_data.ob_pict.sp_pid = Pictobjid--;
		objp->ob_data.ob_pict.sp_xo = (double)x1 / (double)XSBUILDA;
		objp->ob_data.ob_pict.sp_yo = (double)y1 / (double)YSBUILDA;
		objp->ob_data.ob_pict.sp_xs = (double)x2 / (double)XSBUILDA;
		objp->ob_data.ob_pict.sp_ys = (double)y2 / (double)YSBUILDA;
		objp->ob_data.ob_pict.sp_tilt = 0.25 * (double)tilt;

		/*
		 * If the subpicture is tilted we must adjust the coordinates
		 * so the picture will be located inside the marked area.
		 */
		switch (tilt) {

		case 0:		/* 0 degrees tilt */
			break;

		case 1:		/* 90 degrees tilt */
			objp->ob_data.ob_pict.sp_xo += objp->ob_data.ob_pict.sp_xs;
			objp->ob_data.ob_pict.sp_xs = -objp->ob_data.ob_pict.sp_xs;
			break;

		case 2:		/* 180 degrees tilt */
			objp->ob_data.ob_pict.sp_xo += objp->ob_data.ob_pict.sp_xs;
			objp->ob_data.ob_pict.sp_xs = -objp->ob_data.ob_pict.sp_xs;
			objp->ob_data.ob_pict.sp_yo += objp->ob_data.ob_pict.sp_ys;
			objp->ob_data.ob_pict.sp_ys = -objp->ob_data.ob_pict.sp_ys;
			break;

		case 3:		/* 270 degrees tilt */
			objp->ob_data.ob_pict.sp_yo += objp->ob_data.ob_pict.sp_ys;
			objp->ob_data.ob_pict.sp_ys = -objp->ob_data.ob_pict.sp_ys;
			break;
		}

		/*
		 * Display the subpicture in the drawing area.
		 */
		cp = dspobject(objp, &Cbuf[0]);
		write(STDOUT, &Cbuf[0], cp - &Cbuf[0]);
	}

	return;
}	/* end of insubp() */



/*
 * This function is called when we want to add a new dot primitive to the
 * contents of the drawing area.
 */

indot(x, y)
int	x;	/* x coordinate of dot (relative the drawing area) */
int	y;	/* y coordinate of dot (relative the drawing area) */
{
	Register struct	object	*objp;	/* pointer to new object data */
	Register	char	*cp;	/* pointer into output buffer */
	char			*m_alloc();
	char			*dspobject();

	if (Objcnt % OBJBLK == 0) {

		/*
		 * We have to allocate a new block of memory.
		 */
		if ((Objp = (struct object *)m_alloc((long)(OBJBLK * sizeof(struct object)),
		     MR_OBJECT, 0)) == NULL) {
			return;		/* failed to allocate memory */
		}
	}
	Objcnt++;
	objp = Objp++;
	objp->ob_type = OB_DOT;
	objp->ob_data.ob_dot.dd_x = (double)x / (double)XSBUILDA;
	objp->ob_data.ob_dot.dd_y = (double)y / (double)YSBUILDA;
	objp->ob_data.ob_dot.dd_col = (double)Primcol / (double)CMAPSZ;

	/*
	 * Display the dot.
	 */
	cp = dspobject(objp, &Cbuf[0]);
	write(STDOUT, &Cbuf[0], cp - &Cbuf[0]);

	return;
}	/* end of indot() */



/*
 * This function is called when we want to add a new line primitive to the
 * contents of the drawing area.
 */

inline(x1, y1)
int	x1;	/* x coordinate of starting point (relative drawing area) */
int	y1;	/* y coordinate of starting point (relative drawing area) */
{
	Register struct	object	*objp;	/* pointer to new object */
	Register	char	*cp;	/* pointer into output buffer */
	int			x2;	/* x relative coordinate of ending point */
	int			y2;	/* y relative coordinate of ending point */
	char			*m_alloc();
	char			*dspobject();

	/*
	 * Get the end of the line.
	 */
	if (rubline(x1, y1, &x2, &y2) == OK) {

		if (Objcnt % OBJBLK == 0) {

			/*
			 * We have to allocate a new block of memory.
			 */
			if ((Objp = (struct object *)m_alloc((long)(OBJBLK * sizeof(struct object)),
			     MR_OBJECT, 0)) == NULL) {
				return;		/* failed to allocate memory */
			}
		}
		Objcnt++;
		objp = Objp++;
		objp->ob_type = OB_LINE;
		objp->ob_data.ob_line.ld_x1 = (double)x1 / (double)XSBUILDA;
		objp->ob_data.ob_line.ld_y1 = (double)y1 / (double)YSBUILDA;
		objp->ob_data.ob_line.ld_x2 = (double)x2 / (double)XSBUILDA;
		objp->ob_data.ob_line.ld_y2 = (double)y2 / (double)YSBUILDA;
		objp->ob_data.ob_line.ld_col = (double)Primcol / (double)CMAPSZ;

		/*
		 * Display the line.
		 */
		cp = dspobject(objp, &Cbuf[0]);
		write(STDOUT, &Cbuf[0], cp - &Cbuf[0]);
	}

	return;
}	/* end of inline() */



/*
 * This function is called when we want to add a new box primitive to the
 * contents of the drawing area.
 */

inbox(x1, y1)
int	x1;	/* x coordinate of first corner (relative the drawing area) */
int	y1;	/* y coordinate of first corner (relative the drawing area) */
{
	Register struct	object	*objp;	/* pointer to new object data */
	Register	char	*cp;	/* pointer into output buffer */
	int			x2;	/* x coordinate of second corner */
	int			y2;	/* y coordinate of second corner */
	char			*m_alloc();
	char			*dspobject();

	/*
	 * Get the opposite corner of the box.
	 */
	if (rubbox(x1, y1, &x2, &y2) == OK) {
		if (Objcnt % OBJBLK == 0) {

			/*
			 * We have to allocate a new block of memory.
			 */
			if ((Objp = (struct object *)m_alloc((long)(OBJBLK * sizeof(struct object)),
			     MR_OBJECT, 0)) == NULL) {
				return;		/* failed to allocate memory */
			}
		}
		Objcnt++;
		objp = Objp++;
		objp->ob_type = OB_BOX;
		objp->ob_data.ob_box.bd_x1 = (double)x1 / (double)XSBUILDA;
		objp->ob_data.ob_box.bd_y1 = (double)y1 / (double)YSBUILDA;
		objp->ob_data.ob_box.bd_x2 = (double)x2 / (double)XSBUILDA;
		objp->ob_data.ob_box.bd_y2 = (double)y2 / (double)YSBUILDA;
		objp->ob_data.ob_box.bd_col = (double)Primcol / (double)CMAPSZ;

		/*
		 * Display the box.
		 */
		cp = dspobject(objp, &Cbuf[0]);
		write(STDOUT, &Cbuf[0], cp - &Cbuf[0]);
	}

	return;
}	/* end of inbox() */



/*
 * This function is called when we want to add a new fillbox primitive to the
 * contents of the drawing area.
 */

infbox(x1, y1)
int	x1;	/* x coordinate of first corner (relative the drawing area) */
int	y1;	/* y coordinate of first corner (relative the drawing area) */
{
	Register struct	object	*objp;	/* pointer to new object data */
	Register	char	*cp;	/* pointer into output buffer */
	int			x2;	/* x coordinate of second corner */
	int			y2;	/* y coordinate of second corner */
	char			*m_alloc();
	char			*dspobject();

	/*
	 * Get the opposite corner of the fillbox.
	 */
	if (rubbox(x1, y1, &x2, &y2) == OK) {
		if (Objcnt % OBJBLK == 0) {

			/*
			 * We have to allocate a new block of memory.
			 */
			if ((Objp = (struct object *)m_alloc((long)(OBJBLK * sizeof(struct object)),
			     MR_OBJECT, 0)) == NULL) {
				return;		/* failed to allocate memory */
			}
		}
		Objcnt++;
		objp = Objp++;
		objp->ob_type = OB_FBOX;
		objp->ob_data.ob_fbox.fd_x1 = (double)x1 / (double)XSBUILDA;
		objp->ob_data.ob_fbox.fd_y1 = (double)y1 / (double)YSBUILDA;
		objp->ob_data.ob_fbox.fd_x2 = (double)x2 / (double)XSBUILDA;
		objp->ob_data.ob_fbox.fd_y2 = (double)y2 / (double)YSBUILDA;
		objp->ob_data.ob_fbox.fd_col = (double)Primcol / (double)CMAPSZ;

		/*
		 * Display the fillbox.
		 */
		cp = dspobject(objp, &Cbuf[0]);
		write(STDOUT, &Cbuf[0], cp - &Cbuf[0]);
	}

	return;
}	/* end of infbox() */



/*
 * This function is called when we want to add a new ellipse primitive to the
 * contents of the drawing area.
 */

inellip(xc, yc)
int	xc;	/* x coordinate of center (relative the drawing area) */
int	yc;	/* y coordinate of center (relative the drawing area) */
{
	Register struct	object	*objp;	/* pointer to new object data */
	Register	char	*cp;	/* pointer into output buffer */
	int			xr;	/* x radius */
	int			yr;	/* y radius */
	char			*m_alloc();
	char			*dspobject();

	/*
	 * Get the radius of the ellipse.
	 */
	if (rubellip(xc, yc, &xr, &yr) == OK) {
		if (Objcnt % OBJBLK == 0) {

			/*
			 * We have to allocate a new block of memory.
			 */
			if ((Objp = (struct object *)m_alloc((long)(OBJBLK * sizeof(struct object)),
			     MR_OBJECT, 0)) == NULL) {
				return;		/* failed to allocate memory */
			}
		}
		Objcnt++;
		objp = Objp++;
		objp->ob_type = OB_ELLIP;
		objp->ob_data.ob_ellp.ed_xc = (double)xc / (double)XSBUILDA;
		objp->ob_data.ob_ellp.ed_yc = (double)yc / (double)YSBUILDA;
		objp->ob_data.ob_ellp.ed_xs = (double)xr / (double)XSBUILDA;
		objp->ob_data.ob_ellp.ed_ys = (double)yr / (double)YSBUILDA;
		objp->ob_data.ob_ellp.ed_col = (double)Primcol / (double)CMAPSZ;

		/*
		 * Display the ellipse.
		 */
		cp = dspobject(objp, &Cbuf[0]);
		write(STDOUT, &Cbuf[0], cp - &Cbuf[0]);
	}

	return;
}	/* end of inellip() */



/*
 * This function is called when we want to add a new paint primitive to the
 * contents of the drawing area.
 */

inpaint(x, y)
int	x;	/* x coordinate of start of paint (relative drawing area) */
int	y;	/* y coordinate of start of paint (relative drawing area) */
{
	Register struct	object	*objp;	/* pointer to new object data */
	Register	char	*cp;	/* pointer into output buffer */
	char			*m_alloc();
	char			*dspobject();

	if (Objcnt % OBJBLK == 0) {

		/*
		 * We have to allocate more memory.
		 */
		if ((Objp = (struct object *)m_alloc((long)(OBJBLK * sizeof(struct object)),
		     MR_OBJECT, 0)) == NULL) {
			return;		/* failed to allocate memory */
		}
	}
	Objcnt++;
	objp = Objp++;
	objp->ob_type = OB_PAINT;
	objp->ob_data.ob_pnt.pd_x = (double)x / (double)XSBUILDA;
	objp->ob_data.ob_pnt.pd_y = (double)y / (double)YSBUILDA;
	objp->ob_data.ob_pnt.pd_col = (double)Primcol / (double)CMAPSZ;

	/*
	 * Do the paint.
	 */
	cp = dspobject(objp, &Cbuf[0]);
	write(STDOUT, &Cbuf[0], cp - &Cbuf[0]);

	return;
}	/* end of inpaint() */



/*
 * This function is called when we want to add a new string primitive to the
 * contents of the drawing area.
 */

instring(x, y)
Register int	x;	/* x coordinate of start of string (relative drawing area) */
Register int	y;	/* y coordinate of start of string (relative drawing area) */
{
	Register	int	c;	/* read character */
	Register	int	len;	/* current length of entered string */
	Register	int	tmp;	/* temporary */
	Register	int	maxlen;	/* max length of string to be entered */
	Register	char	*cp;	/* pointer into output buffer */
	Register	char	*cpsav;	/* pointer into character save buffer */
	Register struct	object	*objp;	/* pointer to new object data */
	Register struct	fontdt	*fdp;	/* pointer to data for current font */
	char			strbuf[ENTBUFSZ];	/* character save buffer */
	char			*m_alloc();

	x += XOBUILDA;
	y += YOBUILDA;
	fdp = &Primfont;

	/*
	 * Check that at least one character will fit.
	 */
	if (y > YSBUILDA - fdp->f_height || (maxlen = (XSBUILDA - x) / fdp->f_width) <= 0) {
		return;		/* no character will fit */
	}
	if (maxlen > ENTBUFSZ) {
		maxlen = ENTBUFSZ;
	}

	/*
	 * Move the text cursor to the desired point and display the cursor.
	 */
	cp = &Cbuf[0];
	MVCUR(x, y, cp);
	FONTCOL(Drwbcol, Primcol, cp);
	ONCUR(cp);
	write(STDOUT, &Cbuf[0], cp - &Cbuf[0]);

	/*
	 * Now we are ready to enter the string.
	 */
	len = 0;
	cpsav = &strbuf[0];
	do {
		cp = &Cbuf[0];
		c = readchar();
		if (c >= ' ' && c <= '~' && len < maxlen) {

			/*
			 * Add a new character to the string.
			 */
			*cp++ = c;
			tmp = ++len;
			if (len >= maxlen) {
				tmp--;	/* last character that fits */
			}
			MVCUR(x + tmp * fdp->f_width, y, cp);
			*cpsav++ = c;	/* save the character */
			write(STDOUT, &Cbuf[0], cp - &Cbuf[0]);
		}
		else if ((c == '\b' || c == DEL) && len > 0) {

			/*
			 * Delete the last character.
			 */
			len--;
			cpsav--;
			tmp = x + len * fdp->f_width;
			MVCUR(tmp, y, cp);
			*cp++ = ' ';
			MVCUR(tmp, y, cp);
			write(STDOUT, &Cbuf[0], cp - &Cbuf[0]);
		}
	} while (c != '\r');

	/*
	 * Remove the character cursor.
	 */
	write(STDOUT, OFFCURSTR, OFFCURLEN);

	if (len > 0) {

		/*
		 * Allocate space for the string.
		 */
		if ((cp = m_alloc((long)(len + 1), MR_STRSAV, Strindex)) == NULL) {
			return;		/* failed to allocate memory */
		}
		cpsav = &strbuf[0];
		do {
			*cp++ = *cpsav++;
		} while (--len > 0);
		*cp = '\0';
		Strindex++;		/* one more entered string */
		if (Objcnt % OBJBLK == 0) {

			/*
			 * We have to allocate more memory.
			 */
			if ((Objp = (struct object *)m_alloc((long)(OBJBLK * sizeof(struct object)),
			     MR_OBJECT, 0)) == NULL) {
				return;		/* failed to allocate memory */
			}
		}
		Objcnt++;
		objp = Objp++;
		objp->ob_type = OB_STR;
		objp->ob_data.ob_str.sd_x = (double)(x - XOBUILDA) / (double)XSBUILDA;
		objp->ob_data.ob_str.sd_y = (double)(y - YOBUILDA) / (double)YSBUILDA;
		objp->ob_data.ob_str.sd_col = (double)Primcol / (double)CMAPSZ;
		objp->ob_data.ob_str.sd_font = (double)fdp->f_no / (double)FMAPSZ;
		objp->ob_data.ob_str.sd_index = Strindex - 1;
	}

	return;
}	/* end of instring() */



/*
 * This function computes the character sequence to send to the display to
 * draw the specified object in the drawing area.
 * A pointer beyond the last character in the output buffer is returned.
 */

#define	ROUND(x)	{ if ((x) >= 0.0) { (x) += 0.5; } else { (x) -= 0.5; } }

char *
dspobject(objp, cp)
Register struct	object	*objp;	/* pointer to object to display */
Register	char	*cp;	/* pointer into output buffer */
{
	Register double	dval;	/* value to convert to integer */
	Register int	x1;	/* x coordinate */
	Register int	y1;	/* y coordinate */
	Register int	x2;	/* x coordinate */
	Register int	y2;	/* y coordinate */
	Register int	col;	/* colour */
	Register char	*str;	/* pointer to string of a string primitive object */
	char		*m_find();
	char		*dsppict();

	switch (objp->ob_type) {

	case OB_DOT:		/* dot primitive object */
		dval = objp->ob_data.ob_dot.dd_x * (double)XSBUILDA;
		ROUND(dval);
		x1 = (int)dval;
		dval = objp->ob_data.ob_dot.dd_y * (double)YSBUILDA;
		ROUND(dval);
		y1 = (int)dval;
		dval = objp->ob_data.ob_dot.dd_col * (double)CMAPSZ;
		ROUND(dval);
		col = (int)dval;
		if (cp - &Cbuf[0] > CBUFSZ - 100) {
			write(STDOUT, &Cbuf[0], cp - &Cbuf[0]);
			cp = &Cbuf[0];
		}
		DOT(XOBUILDA + x1, YOBUILDA + y1, col, cp);
		break;

	case OB_LINE:		/* line primitive object */
		dval = objp->ob_data.ob_line.ld_x1 * (double)XSBUILDA;
		ROUND(dval);
		x1 = (int)dval;
		dval = objp->ob_data.ob_line.ld_y1 * (double)YSBUILDA;
		ROUND(dval);
		y1 = (int)dval;
		dval = objp->ob_data.ob_line.ld_x2 * (double)XSBUILDA;
		ROUND(dval);
		x2 = (int)dval;
		dval = objp->ob_data.ob_line.ld_y2 * (double)YSBUILDA;
		ROUND(dval);
		y2 = (int)dval;
		dval = objp->ob_data.ob_line.ld_col * (double)CMAPSZ;
		ROUND(dval);
		col = (int)dval;
		if (cp - &Cbuf[0] > CBUFSZ - 100) {
			write(STDOUT, &Cbuf[0], cp - &Cbuf[0]);
			cp = &Cbuf[0];
		}
		LINE(XOBUILDA + x1, YOBUILDA + y1, XOBUILDA + x2, YOBUILDA + y2, col, cp);
		break;

	case OB_BOX:		/* box primitive object */
		dval = objp->ob_data.ob_box.bd_x1 * (double)XSBUILDA;
		ROUND(dval);
		x1 = (int)dval;
		dval = objp->ob_data.ob_box.bd_y1 * (double)YSBUILDA;
		ROUND(dval);
		y1 = (int)dval;
		dval = objp->ob_data.ob_box.bd_x2 * (double)XSBUILDA;
		ROUND(dval);
		x2 = (int)dval;
		dval = objp->ob_data.ob_box.bd_y2 * (double)YSBUILDA;
		ROUND(dval);
		y2 = (int)dval;
		dval = objp->ob_data.ob_box.bd_col * (double)CMAPSZ;
		ROUND(dval);
		col = (int)dval;
		if (cp - &Cbuf[0] > CBUFSZ - 100) {
			write(STDOUT, &Cbuf[0], cp - &Cbuf[0]);
			cp = &Cbuf[0];
		}
		BOX(XOBUILDA + x1, YOBUILDA + y1, XOBUILDA + x2, YOBUILDA + y2, col, cp);
		break;

	case OB_FBOX:		/* fillbox primitive object */
		dval = objp->ob_data.ob_fbox.fd_x1 * (double)XSBUILDA;
		ROUND(dval);
		x1 = (int)dval;
		dval = objp->ob_data.ob_fbox.fd_y1 * (double)YSBUILDA;
		ROUND(dval);
		y1 = (int)dval;
		dval = objp->ob_data.ob_fbox.fd_x2 * (double)XSBUILDA;
		ROUND(dval);
		x2 = (int)dval;
		dval = objp->ob_data.ob_fbox.fd_y2 * (double)YSBUILDA;
		ROUND(dval);
		y2 = (int)dval;
		dval = objp->ob_data.ob_fbox.fd_col * (double)CMAPSZ;
		ROUND(dval);
		col = (int)dval;
		if (cp - &Cbuf[0] > CBUFSZ - 100) {
			write(STDOUT, &Cbuf[0], cp - &Cbuf[0]);
			cp = &Cbuf[0];
		}
		FRECT(XOBUILDA + x1, YOBUILDA + y1, XOBUILDA + x2, YOBUILDA + y2, col, cp);
		break;

	case OB_ELLIP:		/* ellipse primitive object */
		dval = objp->ob_data.ob_ellp.ed_xc * (double)XSBUILDA;
		ROUND(dval);
		x1 = (int)dval;
		dval = objp->ob_data.ob_ellp.ed_yc * (double)YSBUILDA;
		ROUND(dval);
		y1 = (int)dval;
		dval = objp->ob_data.ob_ellp.ed_xs * (double)XSBUILDA;
		ROUND(dval);
		x2 = (int)dval;
		dval = objp->ob_data.ob_ellp.ed_ys * (double)YSBUILDA;
		ROUND(dval);
		y2 = (int)dval;
		dval = objp->ob_data.ob_ellp.ed_col * (double)CMAPSZ;
		ROUND(dval);
		col = (int)dval;
		if (cp - &Cbuf[0] > CBUFSZ - 100) {
			write(STDOUT, &Cbuf[0], cp - &Cbuf[0]);
			cp = &Cbuf[0];
		}
		ELLIPS(XOBUILDA + x1, YOBUILDA + y1, x2, y2, col, cp);
		break;

	case OB_PAINT:		/* paint primitive object */
		dval = objp->ob_data.ob_pnt.pd_x * (double)XSBUILDA;
		ROUND(dval);
		x1 = (int)dval;
		dval = objp->ob_data.ob_pnt.pd_y * (double)YSBUILDA;
		ROUND(dval);
		y1 = (int)dval;
		dval = objp->ob_data.ob_pnt.pd_col * (double)CMAPSZ;
		ROUND(dval);
		col = (int)dval;
		if (cp - &Cbuf[0] > CBUFSZ - 100) {
			write(STDOUT, &Cbuf[0], cp - &Cbuf[0]);
			cp = &Cbuf[0];
		}
		LIMIT(XOBUILDA, YOBUILDA, XSBUILDA, YSBUILDA, cp);
		PAINT(XOBUILDA + x1, YOBUILDA + y1, col, cp);
		LIMIT(0, 0, 0, 0, cp);
		break;

	case OB_STR:		/* string primitive object */
		dval = objp->ob_data.ob_str.sd_x * (double)XSBUILDA;
		ROUND(dval);
		x1 = (int)dval;
		dval = objp->ob_data.ob_str.sd_y * (double)YSBUILDA;
		ROUND(dval);
		y1 = (int)dval;
		dval = objp->ob_data.ob_str.sd_col * (double)CMAPSZ;
		ROUND(dval);
		col = (int)dval;
		dval = objp->ob_data.ob_str.sd_font * (double)FMAPSZ;
		ROUND(dval);
		if (cp - &Cbuf[0] > CBUFSZ - ENTBUFSZ - 100) {
			write(STDOUT, &Cbuf[0], cp - &Cbuf[0]);
			cp = &Cbuf[0];
		}
		MVCUR(x1, y1, cp);
		FONTCOL(Drwbcol, col, cp);
		SELFONT((int)dval, cp);
		str = m_find(MR_STRSAV, objp->ob_data.ob_str.sd_index);
		while (*str != '\0') {
			*cp++ = *str++;
		}
		break;

	case OB_PICT:		/* subpicture object */
		dval = objp->ob_data.ob_pict.sp_xo * (double)XSBUILDA;
		ROUND(dval);
		x1 = (int)dval;
		dval = objp->ob_data.ob_pict.sp_yo * (double)YSBUILDA;
		ROUND(dval);
		y1 = (int)dval;
		dval = objp->ob_data.ob_pict.sp_xs * (double)XSBUILDA;
		ROUND(dval);
		x2 = (int)dval;
		dval = objp->ob_data.ob_pict.sp_ys * (double)YSBUILDA;
		ROUND(dval);
		y2 = (int)dval;
		cp = dsppict(XOBUILDA + x1, YOBUILDA + y1, x2, y2, objp->ob_data.ob_pict.sp_pid,
			     Spblksz, m_find(MR_STRT, 0), cp);
		break;
	}

	return(cp);
}	/* end of dspobject() */



/*
 * This function draws a rubber band from the specified starting point to
 * the current position of the mouse. When the mouse button is released, the
 * rubber band is removed and the ending point returned.
 * This function returns ERROR if the button was released outside the drawing
 * area, otherwise OK.
 */

int
rubline(xs, ys, xep, yep)
int	xs;	/* x coordinate of starting point relative drawing area */
int	ys;	/* y coordinate of starting point relative drawing area */
int	*xep;	/* pointer to where to return the x ending coordinate */
int	*yep;	/* pointer to where to return the y ending coordinate */
{
	Register int	c;	/* read character */
	Register int	xenew;	/* x coordinate of new ending point */
	Register int	yenew;	/* y coordinate of new ending point */
	Register int	xe;	/* x coordinate of last ending point */
	Register int	ye;	/* y coordinate of last ending point */
	Register int	bstat;	/* mouse button status */
	Register char	*cp;	/* pointer into output buffer */

	xs += XOBUILDA;
	ys += YOBUILDA;
	xe = xs;
	ye = ys;
	cp = &Cbuf[0];

	/*
	 * Draw a line consisting of one pixel and request a mouse report.
	 */
	INVLINE(xe, ye, xe, ye, cp);
	WMPOS(cp);
	write(STDOUT, &Cbuf[0], cp - &Cbuf[0]);

	/*
	 * Redraw the line with the new ending point until the mouse button
	 * is released.
	 */
	c = readchar();
	do {
again:
		while (c != ESC) {
			c = readchar();
		}
		if ((c = readchar()) != ':') {
			goto again;
		}

		/*
		 * Get the x coordinate.
		 */
		xenew = 0;
		while ((c = readchar()) >= '0' && c <= '9') {
			xenew = 10 * xenew + c - '0';
		}
		if (c != ';') {
			goto again;
		}

		/*
		 * Get the y coordinate.
		 */
		yenew = 0;
		while ((c = readchar()) >= '0' && c <= '9') {
			yenew = 10 * yenew + c - '0';
		}
		if (c != ';') {
			goto again;
		}

		/*
		 * Get the button status.
		 */
		bstat = 0;
		while ((c = readchar()) >= '0' && c <= '9') {
			bstat = 10 * bstat + c - '0';
		}
		if (c != EP_MREP) {
			goto again;
		}

		/*
		 * Remove the old line and, if the mouse button still is
		 * depressed, draw a new line.
		 */
		cp = &Cbuf[0];
		INVLINE(xs, ys, xe, ye, cp);
		if (bstat == PRESSED) {
			if ((xe = xenew) < XOBUILDA) {
				xe = XOBUILDA;
			}
			else if (xe >= XOBUILDA + XSBUILDA) {
				xe = XOBUILDA + XSBUILDA - 1;
			}
			if ((ye = yenew) < YOBUILDA) {
				ye = YOBUILDA;
			}
			else if (ye >= YOBUILDA + YSBUILDA) {
				ye = YOBUILDA + YSBUILDA - 1;
			}
			INVLINE(xs, ys, xe, ye, cp);
			WMPOS(cp);
		}
		write(STDOUT, &Cbuf[0], cp - &Cbuf[0]);
	} while (bstat == PRESSED);

	if ((xenew -= XOBUILDA) < 0 || xenew >= XSBUILDA || (yenew -= YOBUILDA) < 0 || yenew >= YSBUILDA) {

		/*
		 * Error because we point outside the drawing area.
		 */
		return(ERROR);
	}
	*xep = xenew;
	*yep = yenew;

	return(OK);
}	/* end of rubline() */



/*
 * This function draws a rubber box with one corner at the specified point
 * and the opposite at the current mouse position. When the mouse button is
 * released, the rubber box is removed and the coordinate of the opposite
 * corner returned (the coordinate is relative the drawing area).
 * This function returns ERROR if the button was released outside the drawing
 * area, otherwise OK.
 */

int
rubbox(xs, ys, xep, yep)
int	xs;	/* x coordinate of first corner relative the drawing area */
int	ys;	/* y coordinate of first corner relative the drawing area */
int	*xep;	/* where to return x coordinate of opposite corner */
int	*yep;	/* where to return y coordinate of opposite corner */
{
	Register int	c;	/* read character */
	Register int	xenew;	/* x coordinate of new mouse position */
	Register int	yenew;	/* y coordinate of new mouse position */
	Register int	xe;	/* x coordinate of last opposite corner */
	Register int	ye;	/* y coordinate of last opposite corner */
	Register int	bstat;	/* mouse button status */
	Register char	*cp;	/* pointer into output buffer */
	char		*invbox();

	xs += XOBUILDA;
	ys += YOBUILDA;
	xe = xs;
	ye = ys;
	cp = &Cbuf[0];

	/*
	 * Draw a box consisting of one pixel and request a mouse report.
	 */
	INVLINE(xe, ye, xe, ye, cp);
	WMPOS(cp);
	write(STDOUT, &Cbuf[0], cp - &Cbuf[0]);

	/*
	 * Redraw the box with the new opposite corner until the mouse button
	 * is released.
	 */
	c = readchar();
	do {
again:
		while (c != ESC) {
			c = readchar();
		}
		if ((c = readchar()) != ':') {
			goto again;
		}

		/*
		 * Get the x coordinate.
		 */
		xenew = 0;
		while ((c = readchar()) >= '0' && c <= '9') {
			xenew = 10 * xenew + c - '0';
		}
		if (c != ';') {
			goto again;
		}

		/*
		 * Get the y coordinate.
		 */
		yenew = 0;
		while ((c = readchar()) >= '0' && c <= '9') {
			yenew = 10 * yenew + c - '0';
		}
		if (c != ';') {
			goto again;
		}

		/*
		 * Get the button status.
		 */
		bstat = 0;
		while ((c = readchar()) >= '0' && c <= '9') {
			bstat = 10 * bstat + c - '0';
		}
		if (c != EP_MREP) {
			goto again;
		}

		/*
		 * Remove the old box and, if the mouse button is still
		 * depressed, draw a new box.
		 */
		cp = invbox(xs, ys, xe, ye, &Cbuf[0]);
		if (bstat == PRESSED) {
			if ((xe = xenew) < XOBUILDA) {
				xe = XOBUILDA;
			}
			else if (xe >= XOBUILDA + XSBUILDA) {
				xe = XOBUILDA + XSBUILDA - 1;
			}
			if ((ye = yenew) < YOBUILDA) {
				ye = YOBUILDA;
			}
			else if (ye >= YOBUILDA + YSBUILDA) {
				ye = YOBUILDA + YSBUILDA - 1;
			}
			cp = invbox(xs, ys, xe, ye, cp);
			WMPOS(cp);
		}
		write(STDOUT, &Cbuf[0], cp - &Cbuf[0]);
	} while (bstat == PRESSED);

	if ((xenew -= XOBUILDA) < 0 || xenew >= XSBUILDA || (yenew -= YOBUILDA) < 0 || yenew >= YSBUILDA) {

		/*
		 * Error because we point outside the drawing area.
		 */
		return(ERROR);
	}
	*xep = xenew;
	*yep = yenew;

	return(OK);
}	/* end of rubbox() */



/*
 * This function draws a box consisting of inverted lines. A pointer beyond
 * the last character in the output buffer is returned.
 */

char *
invbox(x1, y1, x2, y2, cp)
Register int	x1;	/* x coordinate of first corner of box */
Register int	y1;	/* y coordinate of first corner of box */
Register int	x2;	/* x coordinate of second corner of box */
Register int	y2;	/* y coordinate of second corner of box */
Register char	*cp;	/* pointer into output buffer */
{
	Register int	tmp;	/* temporary used for swapping */

	if (x1 > x2) {
		tmp = x1;
		x1 = x2;
		x2 = tmp;
	}
	if (y1 > y2) {
		tmp = y1;
		y1 = y2;
		y2 = tmp;
	}
	if (x2 - x1 > 1) {
		INVLINE(x1 + 1, y1, x2 - 1, y1, cp);
		if (y2 > y1) {
			INVLINE(x1 + 1, y2, x2 - 1, y2, cp);
		}
	}
	INVLINE(x1, y1, x1, y2, cp);
	if (x2 > x1) {
		INVLINE(x2, y1, x2, y2, cp);
	}

	return(cp);
}	/* end of invbox() */



/*
 * This function draws a rubber ellipse with the center in the specified point
 * and with x and y radiuses determined by the current mouse position. When
 * the mouse button is released, the rubber ellipse is removed and the x and y
 * radiuses returned.
 * This function returns ERROR if the button was released when the ellipse was
 * not completely inside the drawing area.
 * Assuming dx,dy are the x and y distances from the center of the ellipse to
 * the current mouse position and xr,yr are the x and y radiuses of the
 * ellipse. The relation
 *
 *	dx/dy = (xr/yr)^2
 *
 * is used to compute xr,yr from dx,dy. Using the ellipse equation
 *
 *	(dx/xr)^2 + (dy/yr)^2 = 1
 *
 * we obtain the following equations:
 *
 *	xr^2 = dx*(dx+dy)
 *	yr^2 = dy*(dy+dx)
 */

int
rubellip(xc, yc, xrp, yrp)
int	xc;	/* x coordinate of center relative the drawing area */
int	yc;	/* y coordinate of center relative the drawing area */
int	*xrp;	/* where to return the x radius */
int	*yrp;	/* where to return the y radius */
{
	Register int	c;	/* read character */
	Register int	xrnew;	/* used to compute new x radius */
	Register int	yrnew;	/* used to compute new y radius */
	Register int	xr;	/* last x radius */
	Register int	yr;	/* last y radius */
	Register int	tmp;	/* temporary */
	Register int	bstat;	/* mouse button status */
	Register char	*cp;	/* pointer into output buffer */

	xc += XOBUILDA;
	yc += YOBUILDA;
	xr = 0;
	yr = 0;
	cp = &Cbuf[0];

	/*
	 * Draw a one-pixel ellipse and request a mouse report.
	 */
	INVELLIP(xc, yc, 0, 0, cp);
	WMPOS(cp);
	write(STDOUT, &Cbuf[0], cp - &Cbuf[0]);

	/*
	 * Redraw the ellipse until the mouse button is released.
	 */
	c = readchar();
	do {
again:
		while (c != ESC) {
			c = readchar();
		}
		if ((c = readchar()) != ':') {
			goto again;
		}

		/*
		 * Get the x coordinate.
		 */
		xrnew = 0;
		while ((c = readchar()) >= '0' && c <= '9') {
			xrnew = 10 * xrnew + c - '0';
		}
		if (c != ';') {
			goto again;
		}

		/*
		 * Get the y coordinate.
		 */
		yrnew = 0;
		while ((c = readchar()) >= '0' && c <= '9') {
			yrnew = 10 * yrnew + c - '0';
		}
		if (c != ';') {
			goto again;
		}

		/*
		 * Get the button status.
		 */
		bstat = 0;
		while ((c = readchar()) >= '0' && c <= '9') {
			bstat = 10 * bstat + c - '0';
		}
		if (c != EP_MREP) {
			goto again;
		}

		/*
		 * Remove the old ellipse and, if the mouse button still is
		 * depressed, draw a new ellipse.
		 */
		cp = &Cbuf[0];
		INVELLIP(xc, yc, xr, yr, cp);
		if ((xrnew -= xc) < 0) {
			xrnew = -xrnew;
		}
		if ((yrnew -= yc) < 0) {
			yrnew = -yrnew;
		}

		/*
		 * Compute the new x and y radiuses.
		 */
		tmp = isqrt(xrnew * (xrnew + yrnew));
		yrnew = isqrt(yrnew * (yrnew + xrnew));
		xrnew = tmp;

		/*
		 * Limit the radiuses so the ellipse is inside the drawing
		 * area.
		 */
		tmp = OK;
		if (xc - xrnew < XOBUILDA) {
			xrnew = xc - XOBUILDA;
			tmp = ERROR;
		}
		else if (xc + xrnew >= XOBUILDA + XSBUILDA) {
			xrnew = XOBUILDA + XSBUILDA - 1 - xc;
			tmp = ERROR;
		}
		if (yc - yrnew < YOBUILDA) {
			yrnew = yc - YOBUILDA;
			tmp = ERROR;
		}
		else if (yc + yrnew >= YOBUILDA + YSBUILDA) {
			yrnew = YOBUILDA + YSBUILDA - 1 - yc;
			tmp = ERROR;
		}

		if (bstat == PRESSED) {
			xr = xrnew;
			yr = yrnew;
			INVELLIP(xc, yc, xr, yr, cp);
			WMPOS(cp);
		}
		write(STDOUT, &Cbuf[0], cp - &Cbuf[0]);
	} while (bstat == PRESSED);

	if (tmp != OK) {

		/*
		 * Error because the ellipse is not completely inside the
		 * drawing area.
		 */
		return(ERROR);
	}

	*xrp = xrnew;
	*yrp = yrnew;

	return(OK);
}	/* end of rubellip() */



/*
 * This function computes the best integer approximation of the square root
 * of the specified value.
 */

int
isqrt(x)
Register int	x;	/* value to compute the square root for */
{
	Register int	guess;	/* the current approximation */
	Register int	g2;	/* the power of two of 'guess' */
	Register int	delta;	/* what to add or subtract from guessed value */

	if (x <= 1) {
		return(x);
	}

	/*
	 * Find the square root using binary search.
	 */
	delta = (unsigned int)(x + 1) / 2;
	guess = (unsigned int)x / 2;
	for ( ; ; ) {
		g2 = guess * guess;
		if (g2 == x) {
			break;		/* found the exact value */
		}
		delta = (unsigned int)(delta + 1) / 2;
		if (g2 < x) {
			if ((guess + 1) * (guess + 1) >= x) {
				break;	/* found an approximate value */
			}
			guess += delta;
		}
		else {
			if ((guess - 1) * (guess - 1) <= x) {
				guess--;
				break;	/* found an approximate value */
			}
			guess -= delta;
		}
	}
	if ((guess + 1) * (guess + 1) - x > x - guess * guess) {
		return(guess);
	}

	return(guess + 1);
}	/* end of isqrt() */



/*
 * This function determines data about the current font in the main window.
 */

fontdata(fdp)
Register struct	fontdt	*fdp;	/* pointer to structure to obtain data */
{
	Register int	c;	/* read character */

	/*
	 * Request window data.
	 */
	write(STDOUT, WDATSTR, WDATLEN);

	/*
	 * Decode the report sequence.
	 */
	c = readchar();
	for ( ; ; ) {
		while (c != ESC) {
			c = readchar();
		}
		if ((c = readchar()) != ':') {
			continue;
		}

		/*
		 * Skip width of virtual screen.
		 */
		while ((c = readchar()) >= '0' && c <= '9')
			;
		if (c != ';') {
			continue;
		}

		/*
		 * Skip height of virtual screen.
		 */
		while ((c = readchar()) >= '0' && c <= '9')
			;
		if (c != ';') {
			continue;
		}

		/*
		 * Get the width of the font box.
		 */
		fdp->f_width = 0;
		while ((c = readchar()) >= '0' && c <= '9') {
			fdp->f_width = 10 * fdp->f_width + c - '0';
		}
		if (c != ';') {
			continue;
		}

		/*
		 * Get the height of the font box.
		 */
		fdp->f_height = 0;
		while ((c = readchar()) >= '0' && c <= '9') {
			fdp->f_height = 10 * fdp->f_height + c - '0';
		}
		if (c != ';') {
			continue;
		}

		/*
		 * Skip the baseline.
		 */
		while ((c = readchar()) >= '0' && c <= '9')
			;
		if (c != ';') {
			continue;
		}

		/*
		 * Get the font number.
		 */
		fdp->f_no = 0;
		while ((c = readchar()) >= '0' && c <= '9') {
			fdp->f_no = 10 * fdp->f_no + c - '0';
		}
		fdp->f_no -= 'A';
		if (c == EP_WDAT) {
			break;
		}
	}

	return;
}	/* end of fontdata() */
