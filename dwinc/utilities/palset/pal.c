/*
 *	pal.c
 * Johan Lagerros   Juli 1986
 *
 */

#include "pal.h"
#include <fcntl.h>
#include <sys/types.h>
#include <sys/stat.h>

unsigned char ptab[3*C_SIZE];
char path[100];

#define PTABSZ sizeof(ptab)

void gprintf(x,y,fmt,args)
register int x,y;
char *fmt,*args;
{
	printf("\033:%d;%dm\033:1H",x,y);
	vprintf(fmt,&args);
}

void box(x1,y1,x2,y2,c)
register int x1,y1,x2,y2,c;
{
	printf(
"\033:%d;%dm\033:%d;%d;0;%dd\033:%d;%d;0;%dd\033:%d;%d;0;%dd\033:%d;%d;0;%dd",
		x1,y1, x1,y2,c, x2,y2,c, x2,y1,c, x1,y1,c);
}
void fill(x1,y1,x2,y2,c)
register int x1,y1,x2,y2,c;
{
	printf("\033:%d;%dm\033:%d;%d;0;%df",x1,y1,x2,y2,c);
}
void line(x1,y1,x2,y2,c)
register int x1,y1,x2,y2,c;
{
	printf("\033:%d;%dm\033:%d;%d;0;%dd",x1,y1,x2,y2,c);
}
void save()
{
	char name[100];
 	int fil;
	short magic=P_MAGIC;
	extern int errno;
	extern char *sys_errlist[],path[];
	extern unsigned char ptab[];

	gprintf(300,40,"Save to file: ");
	fflush();
	gets(name);
	if(!name[0])
		return;

	fixa(name);

	if((fil=creat(name,0664))<0)
	{
		gprintf(300,40,"'%s': %s",name,sys_errlist[errno]);
		return;
	}

	write(fil,&magic,sizeof(magic));
	write(fil,ptab,PTABSZ);

	close(fil);

	strcpy(path,name);
	
}

void update()
{
	char name[100];
 	int fil;
	short magic=P_MAGIC;
	extern int errno;
	extern char *sys_errlist[],path[];
	extern unsigned char ptab[];

	if(!path[0])
	{
		gprintf(300,40,"No file name to update");
		return;
	}

	if((fil=creat(path,0664))<0)
	{
		gprintf(300,40,"'%s': %s",path,sys_errlist[errno]);
		return;
	}

	write(fil,&magic,sizeof(magic));
	write(fil,ptab,PTABSZ);

	close(fil);
}
void load()
{
	char name[100];
 	register int fil;
	short magic;
	extern int errno;
	extern char *sys_errlist[],path[];
	extern unsigned char ptab[];
	struct stat buf;

	gprintf(300,40,"Load from file: ");
	fflush(stdout);
	gets(name);
	if(!name[0])
		return;

	fixa(name);

	if((fil=open(path,O_RDONLY))<0)
	{
		gprintf(300,40,"'%s': %s",name,sys_errlist[errno]);
		return;
	}
	(void) fstat(fil,&buf);

	if(buf.st_size != sizeof(magic)+PTABSZ)
	{
		gprintf(300,40,"Bad file");
		return;
	}

	read(fil,&magic,sizeof(magic));
	if(magic!=P_MAGIC)
	{
		gprintf(300,40,"'%s': Bad magic number",name);
		return;
	}
	read(fil,ptab,PTABSZ);

	close(fil);

	strcpy(path,name);

	WINPAL(stdout,ptab);
}

int fixa(p)
register char *p;
{
	register char *q=p;
	
	while(*q)
		if(*q++ = '.')
			if(!strcmp("PAL",q))
				return;

	strcat(p,".PAL");
}
void clset(c)
register c;
{
	printf("\033:%d;%db",WHITE,c);
	fflush(stdout);
}
void restore()
{
	register int i;

	for(i=0; i<C_SIZE; i++)
		ptab[i*3]=ptab[i*3+1]=ptab[i*3+2]=0;

	ptab[BLACK*3]=ptab[BLACK*3+1]=ptab[BLACK*3+2]=0;
	ptab[WHITE*3]=ptab[WHITE*3+1]=ptab[WHITE*3+2]=255;
	ptab[RED*3]=255;
	ptab[GREN*3+2]=255;
	ptab[BLUE*3+1]=255;

	WINPAL(1,ptab);
}
