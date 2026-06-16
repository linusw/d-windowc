/*
 *
 *	Dump DCI font file (prom format) on the screen as an ASCII file.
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
		unsigned char ch_magic;  /* = 1 */
		unsigned char ch_count;	 /* Number of symbols */
		unsigned char ch_width;	 /* width in pixels */
		unsigned char ch_height; /* height in pixels */
		unsigned char ch_xstep;	 /* step size in width direction */
		unsigned char ch_ystep;  /* step size in hight direction */
	} DC1fonth;
	
	
	if(argc != 2){
		printf("Usage: %s <DC1file>\n", argv[0]);
		exit(1);
	}

	if((dfile = fopen(argv[1], "r")) == NULL){
		printf("%s: Can't open %s\n", argv[0], argv[1]);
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

	printf("DC1 fontfile %s\n", argv[1]);
	printf("magic:  %d\n", DC1fonth.ch_magic);
	printf("count:  %d\n", DC1fonth.ch_count);
	printf("width:  %d\n", DC1fonth.ch_width);
	printf("height: %d\n", DC1fonth.ch_height);
	printf("xstep:  %d\n", DC1fonth.ch_xstep);
	printf("ystep:  %d\n\n", DC1fonth.ch_ystep);
	
	for(i = 0; i < DC1fonth.ch_count;i++){
		printf("Char %d\n",i);
		for(j = DC1fonth.ch_height;j;j--){
			if((ch = fgetc(dfile)) == EOF){
				fprintf(stderr, "%s: Unexpected EOF in %s\n", argv[0],argv[1]);
				exit(1);
			}
			for(k = DC1fonth.ch_width, mask = 0x01; k; k--, mask <<= 1){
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

