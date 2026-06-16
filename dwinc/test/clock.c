/*
 *		CLOCK PROGRAM FOR X35 GRAPHIC SCREEN
 */
#include <sys/types.h>
#include <stdio.h>
#include <sys/timeb.h>
#include <signal.h>

extern double sin(),cos();

short	redrawflag = 0;		/* flag set if window moved */
struct timeb timeb;


main()
{
    int v[3][4];
    int x,y,xpos,ypos,i;
    int l = 0;
    long ctime;
    double PI = 3.14159265358979;

    atinterrupt();

redraw:
    redrawflag = 0;
    printf("\033c");		/* Clear screen */

    ftime(&timeb);		/* To get timezone */
    v[0][2]=50; v[0][3]=21600; v[0][4]=1;
    v[1][2]=70; v[1][3]= 1800; v[1][4]=1;
    v[2][2]=75; v[2][3]=   30; v[2][4]=1;

    x = 82 ; y = 77;
    xpos=95 ; ypos=100;

    for ( i=0; i<60; i++ ) {
	fgdot((int)(xpos+sin(i*PI/30.)*x),(int)(ypos+cos(i*PI/30.)*x));
	if(i%5 == 0) {
	    fgline((int)(xpos+sin(i*PI/30.)*y),(int)(ypos+cos(i*PI/30.)*y),1);
	}
    }
    fgpoint(1,92); printf("\033:1H9");
    fgpoint(91,0); printf("\033:1H6");
    fgpoint(181,92); printf("\033:1H3");
    fgpoint(86,185); printf("\033:1H12");

    while(!redrawflag) {
	ctime = (60*timeb.timezone + time((long *) 0)) % 43200;
	ctime = (time((long *) 0) - 60*timeb.timezone) % 43200;
	for( i=l; i<3; i++) {
	    x=v[i][2]*sin(PI*ctime/v[i][3])+xpos;
	    y=v[i][2]*cos(PI*ctime/v[i][3])+ypos;
	    if(x!=v[i][0] || y!=v[i][1]) {
		fgpoint(xpos,ypos);
		fgline(v[i][0],v[i][1],0);
		v[i][0]=x; v[i][1]=y;
		if(ctime+1 != (ctime+1)/15*15) {
		    l = 2;
		} else {
		    l = 0;
		}
	    }
	}
	for (i=0; i<3; i++) {
	    fgpoint(xpos,ypos);
	    fgline(v[i][0],v[i][1],1);
	}
	sleep(1);
    }
    goto redraw;
}

fgpoint(x,y) int x,y;
{
    printf("\033:%d;%dm",x,y);
}
fgline(x,y,col) int x,y,col;
{
    printf("\033:%d;%d;;%dd",x,y,col);
}
fgdot(x,y) int x,y;
{
    printf("\033:%d;%d;;1p",x,y);
}

atinterrupt()
{
    redrawflag++;
    signal(SIGINT,atinterrupt);
}
