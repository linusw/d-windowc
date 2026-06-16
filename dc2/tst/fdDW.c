/*
 *
 *	Dump DWindowC font file (prom format) on the screen as an ASCII file.
 *	Written by PM 900129
 */
#include <stdio.h>
#include <ctype.h>

extern int errno;

main(argc, argv)
char **argv;
{
	int i, j, k, mask, ch;
	FILE *dfile;
	static short tmp;
	char *Progname, *fnamedc1, *fnamedw;

	struct {
		unsigned short cg_magic;        /* CG_MAGIC */
		unsigned short cg_xfbs;		/* The width of the font in pixels */
		unsigned short cg_yfbs;		/* The height of the font in pixels */
		unsigned short cg_bas;		/* The bas line for the font */
		unsigned short cg_min;		/* first char with bitmap */	
		unsigned short cg_max;		/* last char with bitmap */
		unsigned short cg_info[32/sizeof(short)];
	} DWinCfonth;

	
	if(argc != 2){
		printf("Usage: %s <DWinCfile>\n", argv[0]);
		exit(1);
	}

	if((dfile = fopen(argv[1], "r")) == NULL){
		printf("%s: Can't open %s\n", argv[0], argv[1]);
		exit(1);
	}

	if(fread(&DWinCfonth, 1, sizeof(DWinCfonth), dfile) != sizeof(DWinCfonth)){
		printf("%s: Can't read DC1 header, errno %d\n", argv[0], errno);
		exit(1);
	}

	printf("DWinC fontfile %s\n", argv[1]);
	printf("magic:  %x\n", DWinCfonth.cg_magic);
	printf("width:  %d\n", DWinCfonth.cg_xfbs);
	printf("height: %d\n", DWinCfonth.cg_yfbs);
	printf("base:   %d\n", DWinCfonth.cg_bas);
	printf("first:  %d\n", DWinCfonth.cg_min);
	printf("last:   %d\n", DWinCfonth.cg_max);
	
	for(i = DWinCfonth.cg_min;i <= DWinCfonth.cg_max;i++){
		printf("Char %d\n",i);
		for(j = DWinCfonth.cg_yfbs;j;j--){
			if(fgetc(dfile) == EOF || (ch = fgetc(dfile)) == EOF){
				fprintf(stderr, "%s: Unexpected EOF in %s\n", argv[0],argv[1]);
				exit(1);
			}
			for(k = DWinCfonth.cg_xfbs, mask = 0x01; k; k--, mask <<= 1){
				if(ch & mask){
					printf("*");
				}
				else{
					printf(".");
				}
			}
			printf("\n");
		}
		printf("\n\n");
	}
}	

