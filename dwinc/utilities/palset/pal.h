/*
 *	pal.h
 * Johan Lagerros   Juli 1986
 *
 */

#include <stdio.h>
/*
#include <vt100wmac.h>
*/

#define BLACK	0
#define WHITE	1
#define RED	2
#define GREN	3
#define BLUE	5

#define C_SIZE	256

#define P_MAGIC	0x0101		/* Version 1   Type 1 */

#ifndef WINPAL
#define WINPAL(y,x)	{ int t; for(t=0; t<C_SIZE; t++) printf("\033:%d;%d;%d;%dT",t,x[t*3],x[t*3+1],x[t*3+2]); fflush(stdout);}
#endif
