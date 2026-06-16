/*
 *
 *	Convert DCI font file (prom format) to DCII font file format.
 *	Written by PM 900129
 */
#include <stdio.h>
#include <malloc.h>
#include <ctype.h>
#include <sys/types.h>
#include <sys/stat.h>

#define CG_MAGIC 	((short )0xffdd)

extern int errno;

struct DWinCfont{
	unsigned short cg_magic;        /* CG_MAGIC */
	unsigned short cg_xfbs;		/* The width of the font in pixels */
	unsigned short cg_yfbs;		/* The height of the font in pixels */
	unsigned short cg_bas;		/* The bas line for the font */
	unsigned short cg_min;		/* first char with bitmap */	
	unsigned short cg_max;		/* last char with bitmap */
	unsigned short cg_descr[32/sizeof(short)]; /* info block */
};


main(argc, argv)
char **argv;
{
	register unsigned char *DCp, *DCbuf;
	register unsigned short short *DWp;
	FILE *dfile, *cfile;
	static short tmp;
	char *Progname, *fnamedc1, *fnamedw;
	struct stat stats;
	struct DWinCfont *DWinCfontp;
	int len, DWinClen, i;

	struct {	
		unsigned char ch_magic;  /* = 1 */
		unsigned char ch_count;	 /* Number of symbols */
		unsigned char ch_width;	 /* width in pixels */
		unsigned char ch_height; /* height in pixels */
		unsigned char ch_xstep;	 /* step size in width direction */
		unsigned char ch_ystep;  /* step size in hight direction */
	} DC1fonth;
	
	
	if(argc != 3){
		printf("Usage: %s <DC1file> <outputfile>\n", argv[0]);
		exit(1);
	}

	if((dfile = fopen(argv[1], "r")) == NULL){
		printf("%s: Can't open %s\n", argv[0], argv[1]);
		exit(1);
	}

	if((cfile = fopen(argv[2], "w")) == NULL){
		printf("%s: Can't open %s\n", argv[0], argv[2]);
		exit(1);
	}

	if(fread(&tmp, 1, sizeof(tmp), dfile) != sizeof(tmp)){
		printf("%s: Can't read font header, errno %d\n", argv[0], errno);
		exit(1);
	}
	if(tmp != (('C' << 8) | 'G')){
		printf("%s: %s is not a DC1 font file\n", argv[0], argv[1]);
		exit(1);
	}
		
	if(fread(&DC1fonth, 1, sizeof(DC1fonth), dfile) != sizeof(DC1fonth)){
		printf("%s: Can't read DC1 header, errno %d\n", argv[0], errno);
		exit(1);
	}
	if(DC1fonth.ch_magic != 1){
		printf("%s: Invalid DC1 magic %d\n", DC1fonth.ch_magic);
		exit(1);
	}

	len = DC1fonth.ch_count * DC1fonth.ch_height;
	DWinClen = sizeof(struct DWinCfont) + ( 2 * len);
			
	DCp = DCbuf = (unsigned char *)malloc(len);
	DWinCfontp = (struct DWinCfont *)malloc(DWinClen);

	if(DCbuf == NULL || DWinCfontp == NULL){
		printf("%s: Can't allocate memory\n", argv[0]);
		exit(1);
	}

	DWinCfontp->cg_magic = CG_MAGIC;
	DWinCfontp->cg_xfbs = DC1fonth.ch_width;
	DWinCfontp->cg_yfbs = DC1fonth.ch_height;
	DWinCfontp->cg_bas = 0;
	DWinCfontp->cg_min = 32;
	DWinCfontp->cg_max = 32 - 1 + DC1fonth.ch_count;
	DWp = DWinCfontp->cg_descr + (32 /sizeof(short));

	if(fread(DCbuf, 1, len, dfile) != len){
		printf("%s: Can't read font description, errno %d\n", argv[0], errno);
		exit(1);
	}
	
	while(len){ /* Copy font in reverse order */
		for(i = DC1fonth.ch_height - 1;i >= 0;i--){
			len--;
			*DWp++ = DCp[i];
		}
		DCp += DC1fonth.ch_height;
	}

	if(fwrite(DWinCfontp, 1, DWinClen, cfile) != DWinClen){
		printf("%s: Can't write new font file, errno %d\n", argv[0], errno);
		exit(1);
	}
}	

