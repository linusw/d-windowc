#include <stdio.h>
#include <malloc.h>
#include <ctype.h>
#include <sys/types.h>
#include <sys/stat.h>
#include "dc2gcod.h" 
#define DC_GENDEF	0302		/* Data color GENDEF function */
extern int errno;
/*
 *
 *	Convert DCI symbol file (prom format) to DC1 GENDEF cmd string.
 *	Written by PM 891108.
 */
main(argc, argv)
char **argv;
{
	register int symb, parcnt;
	int len;
	int gen = 16;		/* default symbol generator number */
	register unsigned char *DCp, *DCbuf, *symp, *tab, ch;
	FILE *dfile, *cfile;
	static short tmp;
	char *Progname, *fnamedc1, *fnamedw;
	struct stat stats;

	struct {	
		unsigned char cg_magic;  /* = 2 */
		unsigned char cg_count;	 /* Number of symbols */
		unsigned char cg_width;	 /* width in pixels */
		unsigned char cg_height; /* height in pixels */
		unsigned char cg_xstep;	 /* step size in width direction */
		unsigned char cg_ystep;  /* step size in hight direction */
	} DC1fonth;
	
	struct {
		unsigned char fcode;
		unsigned char gen;
		unsigned char code;
		unsigned char len;
		unsigned char str[512];
	} gendef;
	
	if(argc != 3 && argc != 4){
		printf("Usage: %s <DC1file> <outputfile> [<generator>]\n", argv[0]);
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
	if(argc == 4){
		if((gen = atoi(argv[3])) < 16 || gen > 19){
			printf("%s: Invalid generator %d, must be 16 - 19\n", argv[0], gen);
			exit(1);
		}
	}

	if(fread(&tmp, 1, sizeof(tmp), dfile) != sizeof(tmp)){
		printf("%s: Can't read font header, errno %d\n", argv[0], errno);
		exit(1);
	}
	if(tmp != (('S' << 8) | 'G')){
		printf("%s: %s is not a DC1 symbol file\n", argv[0], argv[1]);
		exit(1);
	}
		
	if(fread(&DC1fonth, 1, sizeof(DC1fonth), dfile) != sizeof(DC1fonth)){
		printf("%s: Can't read DC1 header, errno %d\n", argv[0], errno);
		exit(1);
	}
	if(DC1fonth.cg_magic != 2){
		printf("%s: Invalid DC1 magic %d\n", DC1fonth.cg_magic);
		exit(1);
	}

	stat(argv[1], &stats);
	
	len = stats.st_size - sizeof(DC1fonth) - 2;
			
	DCbuf = (unsigned char *)malloc(len);
	
	if(fread(DCbuf, 1, len, dfile) != len){
		printf("%s: Can't read symbol description, errno %d\n", argv[0], errno);
		exit(1);
	}
	gendef.fcode = DC_GENDEF;
	gendef.gen = gen + 0x20;
	tab = DCbuf;
	for(symb = 0; symb < DC1fonth.cg_count ;symb++){
		symp = gendef.str;
		DCp = DCbuf + (tab[0] | (tab[1] << 8));	/* point to symbol */
		tab += 2;	/* point to next table */
		if(DCp == DCbuf){	/* null entry in table */
			continue;
		}
		parcnt = 0;			
		while((ch = *DCp++) != 0xff || parcnt){
			if(parcnt){
				parcnt--;
			}
			else switch(ch){
				case FCOL:
				case BCOL:
				case PCOL:
				case DIRBIAS0:
				case DIRBIAS1:
				case DIRBIAS2:
				case DIRBIAS3:
				case COLOR0:
				case COLOR1:
				case COLOR2:
				case COLOR3:
				case COLOR4:
				case COLOR5:
				case COLOR6:
				case COLOR7:
				case COLOR8:
				case COLOR9:
				case COLOR10:
				case COLOR11:
				case COLOR12:
				case COLOR13:
				case COLOR14:
				case COLOR15:
				case SYMPAINT:
				case EOS:
					break;		/* no parameter values */
		
				case MOVE_UP:
				case MOVE_RIGHT:
				case MOVE_DOWN:
				case MOVE_LEFT:
				case DOT_UP:
				case DOT_RIGHT:
				case DOT_DOWN:
				case DOT_LEFT:
				case SYMSCALE:
				case CALL:
					parcnt = 1;	/* one parameter byte */
					break;
		
				case MOVE:
				case SYMLINE:
				case SYMRECT:
				case SYMFRAME:
				case SYMPOS:
					parcnt = 2;	/* two parameter bytes */
					break;
		
				case SYMCIRCLE:
					parcnt = 3;	/* three parameter bytes */
					break;
		
				case SYMARC:
					parcnt = 5;	/* five parameter bytes */
					break;
					
				case XCALL:
					parcnt = 2 + DCp[1];	/* variable number of parameter bytes */
					break;
				default:
					DCp--;
					printf("%s: Invalid symbol %d code %x at fpos %d\n", argv[0], symb, *DCp, ((unsigned int)DCp) - ((unsigned int)(&gendef)) + 2 + sizeof(DC1fonth));
					exit(1);
					break;
			}
			*symp++ = (ch >> 4) + 0x20;
			*symp++ = (ch & 0x0f) + 0x20;
		}
		*symp++ = 0x2f;
		*symp++ = 0x2f;
		gendef.code = symb + 0x20;
		gendef.len = (((unsigned int)symp - (unsigned int)gendef.str) / 2 )+ 0x20;
		len = ((unsigned int)symp - (unsigned int)&gendef);
		if(fwrite(&gendef, 1, len, cfile) != len){
			printf("%s: Can't write gendef command %d, errno %d\n", argv[0], symb, errno);
			exit(1);
		}
	} /* for( symb ) */
}	

