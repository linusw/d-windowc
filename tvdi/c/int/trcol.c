/* trcol.c */

/*
 * Functions used to make a colour word consisting of the colour bit pattern
 * repeated several times to fill up a word.
 */

/* 1986-10-09, Peter Andersson, Dataindustrier DIAB AB */

/*
 * Functions in this file:
 *	v_trc1()
 *	v_trc2()
 *	v_trc4()
 *	v_trc8()
 *	v_trc16()
 */

#include	<tvdi.h>
#include	<h/defs.h>
#include	<h/types.h>
#include	<h/globals.h>

#ifdef NOREGS
#define	Register /* */
#else
#define	Register register
#endif NOREGS



col_t
v_trc1(color)
col_t	color;
{
	if ((color & 1) == 0) {
		return((col_t)0x0000);
	}
	return((col_t)0xffff);
}	/* end of v_trc1() */



col_t
v_trc2(color)
Register col_t	color;
{
	color &= 0x0003;
	color |= gt_hw.fg_orm;
	return((color << 14) | (color << 12) | (color << 10) | (color << 8) |
	       (color << 6) | (color << 4) | (color << 2) | color);
}	/* end of v_trc2() */



col_t
v_trc4(color)
Register col_t	color;
{
	color &= 0x000f;
	color |= gt_hw.fg_orm;
	return((color << 12) | (color << 8) | (color << 4) | color);
}	/* end of v_trc4() */



col_t
v_trc8(color)
col_t	color;
{
	color &= 0x00ff;
	color |= gt_hw.fg_orm;
	return((color << 8) | color);
}	/* end of v_trc8() */



col_t
v_trc16(color)
col_t	color;
{
	color &= 0xffff;
	color |= gt_hw.fg_orm;
	return(color & 0xffff);
}	/* end of v_trc16() */
