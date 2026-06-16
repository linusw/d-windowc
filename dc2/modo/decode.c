#include <stdio.h>
#include <malloc.h>
main(argc, argv)
char **argv;
{
	FILE *dfile;
	static int len;
	static char cmd;
	int buflen = 512;
	unsigned char *bufptr;
	extern int errno;
	
	
	if(argc != 2){
		printf("Usage: %s <dcdumpfile>\n", argv[0]);
		exit(1);
	}
	
	if((dfile = fopen(argv[1], "r")) == NULL){
		printf("%s: Can't open %s\n", argv[0], argv[1]);
		exit(1);
	}
	bufptr = (unsigned char *)malloc(buflen);
	
	while(1){
		if(fread(&cmd, 1, 1, dfile) != 1){
			printf("%s: Can't read cmd, errno %d\n", argv[0], errno);
			exit(1);
		}
 		if(fread(&len, 1, sizeof(len), dfile) != sizeof(len)){
			printf("%s: Can't read len, errno %d\n", argv[0], errno);
			exit(1);
		}
		if(len > buflen){
			buflen = len+256;
			free(bufptr);
			if((bufptr = (unsigned char *)malloc(buflen)) == NULL){
				printf("%s: Can't Allocate memory, len %d\n", buflen);
				exit(1);
			}
		}
 		if(fread(bufptr, 1, len, dfile) != len){
			printf("%s: Can't read data, errno %d\n", argv[0], errno);
			exit(1);
		}
		bufptr[len] = 0;  /* make string */
		
		printf("Cmd %c Data %s\n", cmd, bufptr);
	
				
		
	}
}


		
