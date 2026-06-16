/* draw.c */

/*
 * This file contains functions to draw graphics on the display for the
 * Picture Building program.
 */

/* 1986-04-23, Peter Andersson, Dataindustrier DIAB AB */

/*
 * Functions in this file:
 *	mlayout()
 *	scrpict()
 *	markicon()
 *	dsppmenu()
 *	cwingrph()
 *	waitcol()
 *	eitoa()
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
 * Draw the layout for the main window.
 */

/*
 * Some constants regarding the layout of the Primitive Icons.
 */
#define		PRIMLEFT	(XOPRMENU + XSPRMBRD)
#define		DOTPOS		(YOPRMENU + YSPRMENU - 1 - YSPRMBRD - YPRIMSZ)
#define		LINEPOS		(DOTPOS - YPRIMSZ - YSPRMBRD)
#define		BOXPOS		(LINEPOS - YPRIMSZ - YSPRMBRD)
#define		FBOXPOS		(BOXPOS - YPRIMSZ - YSPRMBRD)
#define		ELLPPOS		(FBOXPOS - YPRIMSZ - YSPRMBRD)
#define		PAINTPOS	(ELLPPOS - YPRIMSZ - YSPRMBRD)
#define		STRPOS		(PAINTPOS - YPRIMSZ - YSPRMBRD)
#define		COLPOS		(STRPOS - YPRIMSZ - YSPRMBRD)

mlayout()
{
	Register char	*cp;		/* pointer into ouput buffer */
	Register int	i;		/* loop index */
	static	 pix_d	slb[] = {	/* scroll long box */
		3, 7,
		7, 12,
		7, 9,
		35, 9,
		35, 5,
		7, 5,
		7, 2,
		3, 7
	};
	static	 pix_d	ssb[] = {	/* scroll short box */
		3, 7,
		7, 12,
		7, 9,
		19, 9,
		19, 5,
		7, 5,
		7, 2,
		3, 7
	};

	cp = &Cbuf[0];
	SCRINIT(cp);

	/*
	 * Draw the Picture Menu.
	 */
	RASTRECT(XOPMENU, YOPMENU, XOPMENU + XSPMENU - 1, YOPMENU + YSPMENU - 1, Fcol, cp);

	/*
	 * Draw the Picture Menu Scroll Bar.
	 */
	BOX(XOPMSB + 1, YOPMSB + 1, XOPMSB + XSPMSB - 1 - 1, YOPMSB + YSPMSB - 1 - 1, Fcol, cp);
	BOX(XOPMSB + XOSLLB, YOPMSB + YOSLLB, XOPMSB + XOSLLB + 40 - 1, YOPMSB + YOSLLB + 16 - 1, Fcol, cp);
	BOX(XOPMSB + XOSSLB, YOPMSB + YOSSLB, XOPMSB + XOSSLB + 24 - 1, YOPMSB + YOSSLB + 16 - 1, Fcol, cp);
	BOX(XOPMSB + XOSLRB, YOPMSB + YOSLRB, XOPMSB + XOSLRB + 40 - 1, YOPMSB + YOSLRB + 16 - 1, Fcol, cp);
	BOX(XOPMSB + XOSSRB, YOPMSB + YOSSRB, XOPMSB + XOSSRB + 24 - 1, YOPMSB + YOSSRB + 16 - 1, Fcol, cp);
	for (i = 0 ; i < 14 ; i += 2) {
		LINE(XOPMSB + XOSLLB + slb[i], YOPMSB + YOSLLB + slb[i+1],
		     XOPMSB + XOSLLB + slb[i+2], YOPMSB + YOSLLB + slb[i+3], Fcol, cp);
		LINE(XOPMSB + XOSSLB + ssb[i], YOPMSB + YOSSLB + ssb[i+1],
		     XOPMSB + XOSSLB + ssb[i+2], YOPMSB + YOSSLB + ssb[i+3], Fcol, cp);
		LINE(XOPMSB + XOSLRB + 40 - 1 - slb[i], YOPMSB + YOSLRB + slb[i+1],
		     XOPMSB + XOSLRB + 40 - 1 - slb[i+2], YOPMSB + YOSLRB + slb[i+3], Fcol, cp);
		LINE(XOPMSB + XOSSRB + 24 - 1 - ssb[i], YOPMSB + YOSSRB + ssb[i+1],
		     XOPMSB + XOSSRB + 24 - 1 - ssb[i+2], YOPMSB + YOSSRB + ssb[i+3], Fcol, cp);
	}

	/*
	 * Draw the Text Area.
	 */
	BOX(XOTXTA + 1, YOTXTA + 1, XOTXTA + XSTXTA - 1 - 1, YOTXTA + YSTXTA - 1 - 1, Fcol, cp);

	/*
	 * Draw the Command Menu.
	 */
	RASTRECT(XOCMENU, YOCMENU, XOCMENU + XSCMENU - 1, YOCMENU + YSCMENU - 1, Fcol, cp);

	/*
	 * Draw the Primitive Menu.
	 */
	RASTRECT(XOPRMENU, YOPRMENU, XOPRMENU + XSPRMENU - 1, YOPRMENU + YSPRMENU - 1, Fcol, cp);
	for (i = DOTPOS ; i > 0 ; i -= YPRIMSZ + YSPRMBRD) {
		FRECT(PRIMLEFT, i, PRIMLEFT + XPRIMSZ - 1, i + YPRIMSZ - 1, Bcol, cp);
	}

	/*
	 * Draw the DOT icon layout.
	 */
	DOT(PRIMLEFT + XPRIMSZ / 4, DOTPOS + YPRIMSZ / 2, Fcol, cp);
	DOT(PRIMLEFT + XPRIMSZ / 2 + XPRIMSZ / 4, DOTPOS + YPRIMSZ / 2 + YPRIMSZ / 8, Fcol, cp);
	DOT(PRIMLEFT + XPRIMSZ / 2, DOTPOS + YPRIMSZ / 3, Fcol, cp);
	DOT(PRIMLEFT + XPRIMSZ / 3, DOTPOS + YPRIMSZ / 3 + YPRIMSZ / 3, Fcol, cp);

	/*
	 * Draw the LINE icon layout.
	 */
	LINE(PRIMLEFT + XPRIMSZ / 8, LINEPOS + YPRIMSZ / 8, PRIMLEFT + XPRIMSZ - XPRIMSZ / 8,
	     LINEPOS + YPRIMSZ - YPRIMSZ / 8, Fcol, cp);

	/*
	 * Draw the BOX icon layout.
	 */
	BOX(PRIMLEFT + XPRIMSZ / 8, BOXPOS + YPRIMSZ / 8, PRIMLEFT + XPRIMSZ - XPRIMSZ / 8,
	    BOXPOS + YPRIMSZ - YPRIMSZ / 8, Fcol, cp);

	/*
	 * Draw the FILLBOX icon layout.
	 */
	FRECT(PRIMLEFT + XPRIMSZ / 8, FBOXPOS + YPRIMSZ / 8, PRIMLEFT + XPRIMSZ - XPRIMSZ / 8,
	     FBOXPOS + YPRIMSZ - YPRIMSZ / 8, Fcol, cp);

	/*
	 * Draw the ELLIPSE icon layout.
	 */
	ELLIPS(PRIMLEFT + XPRIMSZ / 2, ELLPPOS + YPRIMSZ / 2, XPRIMSZ / 3, YPRIMSZ / 3, Fcol, cp);

	/*
	 * Draw the PAINT icon layout.
	 */
	LINE(PRIMLEFT + XPRIMSZ / 11, PAINTPOS + YPRIMSZ / 7, PRIMLEFT + XPRIMSZ / 5,
	     PAINTPOS + YPRIMSZ / 2 + YPRIMSZ / 4, Fcol, cp);
	LINE(PRIMLEFT + XPRIMSZ / 5, PAINTPOS + YPRIMSZ / 2 + YPRIMSZ / 4,
	     PRIMLEFT + XPRIMSZ / 2, PAINTPOS + YPRIMSZ / 2, Fcol, cp);
	LINE(PRIMLEFT + XPRIMSZ / 2, PAINTPOS + YPRIMSZ / 2, PRIMLEFT + XPRIMSZ / 2,
	     PAINTPOS + YPRIMSZ / 2 + YPRIMSZ / 4 + YPRIMSZ / 8, Fcol, cp);
	LINE(PRIMLEFT + XPRIMSZ / 2, PAINTPOS + YPRIMSZ / 2 + YPRIMSZ / 4 + YPRIMSZ / 8,
	     PRIMLEFT + XPRIMSZ / 2 + XPRIMSZ / 3 + XPRIMSZ / 8, PAINTPOS + YPRIMSZ / 3, Fcol, cp);
	LINE(PRIMLEFT + XPRIMSZ / 2 + XPRIMSZ / 3 + XPRIMSZ / 8, PAINTPOS + YPRIMSZ / 3,
	     PRIMLEFT + XPRIMSZ / 11, PAINTPOS + YPRIMSZ / 7, Fcol, cp);
	PAINT(PRIMLEFT + XPRIMSZ / 4, PAINTPOS + YPRIMSZ / 3, Fcol, cp);

	/*
	 * Draw the STRING icon layout.
	 */
	FONTCOL(Bcol, Fcol, cp);
	SELFONT(Primfont.f_no, cp);
	MVCUR(PRIMLEFT + XPRIMSZ / 2 - 2 * Primfont.f_width,
	      STRPOS + YPRIMSZ / 2 - Primfont.f_height / 2, cp);
	*cp = 'D';
	*(cp + 1) = 'I';
	*(cp + 2) = 'A';
	*(cp + 3) = 'B';
	cp += 4;

	/*
	 * Draw the COLOUR icon layout.
	 */
	FRECT(PRIMLEFT + 1, COLPOS + 1, PRIMLEFT + XPRIMSZ - 1 - 1, COLPOS + YPRIMSZ - 1 - 1, Fcol, cp);

	/*
	 * Draw the border between the Command and Primitives Menu.
	 */
	FRECT(XOCMENU - CPMBRDW + CPMBRDW / 4, YOCMENU, XOCMENU - CPMBRDW / 4 - 1,
	      YOCMENU + YSCMENU - 1, Fcol, cp);

	/*
	 * Draw a border around the picture building area.
	 */
	FRECT(XOBUILDA - PBBORDW + PBBORDW / 4, YOBUILDA - PBBORDW + PBBORDW / 4,
	      XOBUILDA + XSBUILDA - 1 + PBBORDW - PBBORDW / 4,
	      YOBUILDA - PBBORDW / 4 - 1, Fcol, cp);
	FRECT(XOBUILDA - PBBORDW + PBBORDW / 4, YOBUILDA - PBBORDW / 4,
	      XOBUILDA - PBBORDW / 4 - 1, YOBUILDA + YSBUILDA + PBBORDW - PBBORDW / 4 - 1, Fcol, cp);
	FRECT(XOBUILDA - PBBORDW / 4, YOBUILDA + YSBUILDA + PBBORDW / 4,
	      XOBUILDA + XSBUILDA - 1 + PBBORDW - PBBORDW / 4,
	      YOBUILDA + YSBUILDA - 1 + PBBORDW - PBBORDW / 4, Fcol, cp);
	FRECT(XOBUILDA + XSBUILDA + PBBORDW / 4, YOBUILDA - PBBORDW / 4,
	      XOBUILDA + XSBUILDA - 1 + PBBORDW - PBBORDW / 4,
	      YOBUILDA + YSBUILDA + PBBORDW / 4 - 1, Fcol, cp);

	/*
	 * Write everything to the main window.
	 */
	write(STDOUT, &Cbuf[0], cp - &Cbuf[0]);

	return;
}	/* end of mlayout() */



/*
 * This function scrolls the Picture Menu area. The amount to scroll depends
 * on the supplied icon code.
 */

scrpict(c)
int	c;	/* icon code */
{
	Register int	newpos;		/* new subpicture number of leftmost subpicture */
	Register int	pos;		/* position of marked subpicture */

	if (Pictcnt > SPICTCNT) {

		/*
		 * All pictures are not visible in the Picture Menu.
		 */
		newpos = Pictpos;
		switch (c) {

		case PMSBCOD + SLLCOFFS:	/* scroll long left */
			newpos += SPICTCNT - 1;
			break;

		case PMSBCOD + SSLCOFFS:	/* scroll short left */
			newpos++;
			break;

		case PMSBCOD + SLRCOFFS:	/* scroll long right */
			newpos -= SPICTCNT - 1;
			break;

		case PMSBCOD + SSRCOFFS:	/* scroll short right */
			newpos--;
			break;
		}
		if (newpos < 0) {
			newpos += Pictcnt;
		}
		else if (newpos >= Pictcnt) {
			newpos -= Pictcnt;
		}

		/*
		 * If a subpicture is chosen, adjust the icon mark.
		 */
		if (Pictprim >= SPICTCOD && Pictprim < SPICTCOD + SPICTCNT) {
			if ((pos = Pictcho - newpos) < 0) {
				pos += Pictcnt;
			}
			if (pos >= SPICTCNT) {

				/*
				 * We have to remove the icon mark because the
				 * chosen subpicture is not visible any longer.
				 */
				markicon(0, 0, 0, 0);
			}
			else {
				markicon(XCPICT + pos * XDPICT, YCPICT, XSUBPSZ, YSUBPSZ);
			}
		}

		/*
		 * Save new leftmost subpicture and redisplay the Picture Menu.
		 */
		Pictpos = newpos;
		dsppmenu();
	}

	return;
}	/* end of scrpict() */



/*
 * Function to mark and remove the mark for an icon chosen with the mouse.
 */

markicon(x, y, xs, ys)
int	x;		/* x coordinate of icon to mark */
int	y;		/* y coordinate of icon to mark */
int	xs;		/* width of icon to mark (or zero) */
int	ys;		/* height of icon to mark */
{
	Register char	*cp;	/* pointer into character output buffer */
	static	 int	mx;	/* x coordinate of last marked icon */
	static	 int	my;	/* y coordinate of last marked icon */
	static	 int	mxs = 0;/* width of last marked icon, if zero no marked icon */
	static	 int	mys;	/* height of last marked icon */

	cp = &Cbuf[0];
	if (mxs != 0) {

		/*
		 * Remove the mark for the old icon.
		 */
		BOX(mx - 2, my - 2, mx + mxs - 1 + 2, my + mys - 1 + 2, Bcol, cp);
		BOX(mx - 1, my - 1, mx + mxs - 1 + 1, my + mys - 1 + 1, Bcol, cp);
		RASTRECT(mx - 3, my - 3, mx + mxs - 1 + 3, my - 1, Fcol, cp);
		RASTRECT(mx - 3, my, mx - 1, my + mys - 1 + 3, Fcol, cp);
		RASTRECT(mx, my + mys, mx + mxs - 1 + 3, my + mys - 1 + 3, Fcol, cp);
		RASTRECT(mx + mxs, my, mx + mxs - 1 + 3, my + mys - 1, Fcol, cp);
	}

	/*
	 * Save the location of the last marked icon.
	 */
	mx = x;
	my = y;
	mxs = xs;
	mys = ys;

	if (xs != 0) {

		/*
		 * Mark the new icon.
		 */
		BOX(x - 1, y - 1, x + xs - 1 + 1, y + ys - 1 + 1, Fcol, cp);
		BOX(x - 2, y - 2, x + xs - 1 + 2, y + ys - 1 + 2, Fcol, cp);
		BOX(x - 3, y - 3, x + xs - 1 + 3, y + ys - 1 + 3, Bcol, cp);
	}

	if (cp > &Cbuf[0]) {
		write(STDOUT, &Cbuf[0], cp - &Cbuf[0]);
	}

	return;
}	/* end of markicon() */



/*
 * This function displays the subpictures in the Picture Menu.
 */

dsppmenu()
{
	Register	char	*cp;		/* pointer into output buffer */
	Register	int	x;		/* left side of subpicture */
	Register struct	symbst	*symp;		/* pointer into symbol table */
	Register struct	symbst	*sympsav;	/* save of start of symbol table */
	Register	int	i;		/* counter */
	Register	int	cnt;		/* counter */
	char			*m_find();
	char			*dsppict();

	sympsav = symp = (struct symbst *)m_find(MR_STBL, 0);

	/*
	 * Skip until we have found the leftmost subpicture to be displayed.
	 */
	cnt = Stblsz;
	i = Pictpos;
	while (i > 0) {
		if (symp->s_id >= 0) {
			i--;
		}
		cnt--;
		symp++;
	}

	/*
	 * Now display the subpictures.
	 */
	cp = &Cbuf[0];
	i = Pictcnt;
	if (i > SPICTCNT) {
		i = SPICTCNT;
	}
	x = XOPMENU + XSPMBORD;
	while (i > 0) {
		if (symp->s_id >= 0) {
			i--;

			/*
			 * Display this subpicture in the menu.
			 */
			if (cp - &Cbuf[0] > CBUFSZ - 100) {
				write(STDOUT, &Cbuf[0], cp - &Cbuf[0]);
				cp = &Cbuf[0];
			}
			FRECT(x, YOPMENU + YSPMBORD, x + XSUBPSZ - 1,
			      YOPMENU + YSPMBORD + YSUBPSZ - 1, Drwbcol, cp);
			cp = dsppict(x, YOPMENU + YSPMBORD, XSUBPSZ, YSUBPSZ,
				symp->s_id, Spblksz, m_find(MR_STRT, 0), cp);
			x += XSUBPSZ + XSPMBORD;
		}
		symp++;
		if (--cnt == 0) {

			/*
			 * Start over from the beginning of the symbol table.
			 */
			symp = sympsav;
			cnt = Stblsz;
		}
	}
	if (cp > &Cbuf[0]) {
		write(STDOUT, &Cbuf[0], cp - &Cbuf[0]);
	}

	return;
}	/* end of dsppmenu() */



/*
 * Draw the graphics in the Colour Menu window.
 */

cwingrph(fd)
int	fd;	/* file descriptor for the colour menu window */
{
	Register char	*cp;	/* pointer into output buffer */
	Register int	x;	/* x coordinate of colour box */
	Register int	y;	/* y coordinate of colour box */
	Register int	i;	/* counter */
	Register int	j;	/* counter */
	Register int	col;	/* colour */

	cp = &Cbuf[0];
	col = 0;
	y = YSCOLBRD + (YCOLSZ + YSCOLBRD) * (COLSPCOL - 1);
	i = COLSPCOL;
	do {
		x = XSCOLBRD;
		j = COLSPROW;
		do {
			if (cp - &Cbuf[0] > CBUFSZ - 100) {
				write(fd, &Cbuf[0], cp - &Cbuf[0]);
				cp = &Cbuf[0];
			}
			BOX(x - 1, y - 1, x + XCOLSZ, y + YCOLSZ, Fcol, cp);
			FRECT(x, y, x + XCOLSZ - 1, y + YCOLSZ - 1, col, cp);
			col++;
			x += XCOLSZ + XSCOLBRD;
		} while (--j > 0);
		y -= YCOLSZ + YSCOLBRD;
	} while (--i > 0);

	write(fd, &Cbuf[0], cp - &Cbuf[0]);

	return;
}	/* end of cwingrph() */



/*
 * This function waits for a legal input from the Colour Menu and takes
 * appropriate action when a legal input has been received.
 */

waitcol(fd)
Register int	fd;	/* file descriptor for the Colour Menu window */
{
	Register int	c;	/* read character */
	Register char	*cp;	/* pointer into output buffer */
	Register int	x;	/* x coordinate of pointed to position */
	Register int	y;	/* y coordinate of pointed to position */
	Register int	x1;	/* used when computing colour */
	Register int	y1;	/* used when computing colour */
	Register int	x2;	/* used when computing colour */
	Register int	y2;	/* used when computing colour */

	for ( ; ; ) {
		c = read1char(fd);
		if (c == CWLVCOD) {
			break;		/* just remove the Colour Menu */
		}
		if (c == CWINCOD) {

			/*
			 * Find out where we point.
			 */
			write(fd, AMPOSSTR, AMPOSLEN);
			c = read1char(fd);
			for ( ; ; ) {
				while (c != ESC) {
					c = read1char(fd);
				}
				if ((c = read1char(fd)) != ':') {
					continue;
				}

				/*
				 * Get the x coordinate.
				 */
				x = 0;
				while ((c = read1char(fd)) >= '0' && c <= '9') {
					x = 10 * x + c - '0';
				}
				if (c != ';') {
					continue;
				}

				/*
				 * Get the y coordinate.
				 */
				y = 0;
				while ((c = read1char(fd)) >= '0' && c <= '9') {
					y = 10 * y + c - '0';
				}
				if (c != ';') {
					continue;
				}
				while ((c = read1char(fd)) >= '0' && c <= '9')
					;
				if (c == EP_MREP) {
					break;
				}
			}

			/*
			 * Compute which colour box we are pointing into.
			 */
			y = CVIRYSZ - 1 - y;
			if ((x -= XSCOLBRD) >= 0 && (y -= YSCOLBRD) >= 0) {
				x1 = x / (XCOLSZ + XSCOLBRD);
				y1 = y / (YCOLSZ + YSCOLBRD);
				x2 = x1 * (XCOLSZ + XSCOLBRD);
				y2 = y1 * (YCOLSZ + YSCOLBRD);
				if (x - x2 < XCOLSZ && y - y2 < YCOLSZ) {

					/*
					 * We point into a colour box.
					 */
					Primcol = x1 + y1 * COLSPROW;

					/*
					 * Draw a box with the new colour in
					 * the Primitive Colour icon.
					 */
					cp = &Cbuf[0];
					FRECT(PRIMLEFT + 1, COLPOS + 1, PRIMLEFT + XPRIMSZ - 1 - 1,
					      COLPOS + YPRIMSZ - 1 - 1, Primcol, cp);
					close(fd);
					write(STDOUT, &Cbuf[0], cp - &Cbuf[0]);
					return;
				}
			}
		}
	}
	close(fd);	/* remove the Colour Menu window */

	return;
}	/* end of waitcol() */



/*
 * This function converts a positive integer to an ASCII string. If the integer
 * is 0, an empty string is produced.
 * A pointer beyond the ASCII string is returned.
 */

char *
eitoa(val, cp)
Register int	val;	/* integer to convert */
Register char	*cp;	/* where to put the string */
{
	Register char	*tmpcp;		/* temporary pointer */
	char		tmpbuf[16];	/* conversion buffer */

	if (val > 0) {
		tmpcp = &tmpbuf[16];
		do {
			*--tmpcp = val % 10 + '0';
		} while ((val /= 10) > 0);

		/*
		 * Copy the result to the desired destination.
		 */
		do {
			*cp++ = *tmpcp++;
		} while (tmpcp < &tmpbuf[16]);
	}

	return(cp);
}	/* end of eitoa() */
