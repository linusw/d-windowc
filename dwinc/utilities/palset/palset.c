/*
 *
 *    palset.c
 * Johan Lagerros
 *  23 juli 1986
 *
 */

#include "pal.h"
#include <sys/types.h>
#include <sys/ioctl.h>
#include <termio.h>
#include <wdi.h>
#include <vt100w.h>
#include <vt100wmac.h>
#include <dnix/fcodes.h>

struct termio copy,new;

int vsx,vsy,fsx,fsy;
char tmp[]={ RED, GREN, BLUE };

main()
{
	register int sel=(-1),x,y;
	int xx,yy,kn;
	unsigned char clo[3],cln[3];
	extern int vsx,vsy,fsx,fsy;
	extern char tmp[];
	extern unsigned char ptab[];
	char buff[BUFSIZ],in;

	setbuf(stdout,buff);
	(void) p_start();

	for(;;)
	{
		if(sel>=0)
		{
			printf("\033:%d;%d;%d;%dT",sel,ptab[sel*3],
				ptab[sel*3+1],ptab[sel*3+2]);
			printf("\033:335;335;60;;%dc",sel);
			ram(sel,WHITE,BLACK);
			for(x=0; x<3; x++)
			{
				clo[x]=cln[x]=ptab[sel*3+x];
				if(clo[x])
					fill(2,272+x*50,clo[x]+2,298+x*50
					  ,tmp[x]);
				if(clo[x] != 255)
					fill(clo[x]+3,272+x*50,258,298+x*50
					  ,WHITE);
			}
		} else if(sel==(-2)) {
			sel=(-1);
			printf("\033:335;335;60;;%dc",WHITE);
			for(x=0; x<3; x++)
			 	fill(2,272+x*50,258,26,WHITE);
		}
		printf("\033:8M");
		fflush(stdout);
		in=getchar();
		ram(sel,BLACK,WHITE);

		/* 
		.
		.
		.
		*/
	}
}
ram(sel,c1,c2)
register int sel,c1,c2;
{
	register int x,y;

	if(sel>=0)
	{
		x=(sel & 15) << 4;
		y=(256-sel) & ~15;
		box(x,y,x+16,y+16,c1);
		box(x+1,y+1,x+15,y+15,c2);
	}
}
p_start()
{
	extern unsigned char ptab[];
	extern int vsx,vsy,fsx,fsy;
	extern struct termio copy,new;
	register int i,x,y;
	extern char tmp[];
	static char *icn[]={ "Load","Save","Update","Restore","Exit" };
	struct icondat qicon;

	printf("\033[?35h\033:%d;%dB\033:J",WHITE,BLACK);
	printf("\033:3n");
	fflush(stdout);

	ioctl(fileno(stdin),TCGETA,&copy);
	new=copy;
	new.c_iflag &= ~(ISTRIP|INLCR|ICRNL|IUCLC);
	new.c_oflag &= ~(OPOST|ONLCR|OLCUC|OCRNL);
	new.c_lflag &= ~(ECHO|ICANON);
	ioctl(fileno(stdin),TCSETA,&new);
	
	scanf("\033:%d;%d;%d;%d;%*d;%*dW",&vsx,&vsy,&fsx,&fsy);
	if(vsx<430 || vsy<430)
	{
		fprintf(stderr,"Increase sceensize\n");
		slut();
	}

	WINRMIC(fileno(stdout));

	for(i=0,y=256-16; y>=0; y-=16)
	{
		line(0,y,256,y,BLACK);
		line(y,0,y,256,BLACK);
		for(x=0; x<256; x+=16)
			fill(x+2,y+2,x+14,y+14,i++);
	}
	line(0,256,256,256,BLACK);
	line(256,0,256,256,BLACK);
	qicon.id_icon.i_area.r_o.p_x=0;
	qicon.id_icon.i_area.r_o.p_y=0;
	qicon.id_icon.i_area.r_s.s_x=256;
	qicon.id_icon.i_area.r_s.s_y=256;
	qicon.id_icon.i_seq[0]='5';
	qicon.id_icon.i_seq[1]='\0';
	qicon.id_icon.i_invmsk=0;
	qicon.id_icon.i_flags=I_RQST|I_BEGIN|I_LZERO;
	if(WINICON(fileno(stdout),&qicon) != 0)
		slut();

	box(270,270,400,400,BLACK);
	box(271,271,399,399,BLACK);

	for(i=0; i<3; i++)
	{
		box(0,270+i*50,260,300+i*50,tmp[i]);
		box(1,271+i*50,259,299+i*50,BLACK);
	}
	for(i=0; i<5; i++)
	{
		x=330-strlen(icn[i])*fsx/2;
		y=50*i+25-fsy/2;
		gprintf(x,y,icn[i]);
		box(270,50*i+15,390,50*i+35,BLACK);
		
		qicon.id_icon.i_area.r_o.p_x=269;
		qicon.id_icon.i_area.r_o.p_y=50*i+14;
		qicon.id_icon.i_area.r_s.s_x=123;
		qicon.id_icon.i_area.r_s.s_y=23;
		qicon.id_icon.i_seq[0]='0'+i;
		qicon.id_icon.i_seq[1]='\0';
		qicon.id_icon.i_invmsk=0;
		qicon.id_icon.i_flags=I_RQST|I_BEGIN|I_LZERO|I_IEXBF;
		if(WINICON(fileno(stdout),&qicon) != 0)
			slut();
	}
	fflush(stdout);
}
slut()
{
	extern struct termio copy;

	printf("\033[?35l");
	ioctl(fileno(stdin),TCSETA,&copy);
	printf("\n");
	WINRMIC(fileno(stdout));
	fflush(stdout);
	exit(0);
}
