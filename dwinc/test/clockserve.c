/* clockserve.c */

/* 1986-04-06, Peter Andersson, Dataindustrier DIAB AB */

#include	<signal.h>
#include	<com_mem.h>

main(argc, argv)
int	argc;
char	**argv;
{
	char	*p;
	int	shmid;
	int	time;
	char	*shmat();

	if (argc != 2) {
		exit(1);
	}
	shmid = atoi(*(argv + 1));
	if ((int)(p = shmat(shmid, (char *)0, 0)) < 0) {
		exit(1);
	}
	time = 0;
	for ( ; ; ) {
		sleep(1);
		if (((struct com_mem *)p)->cm_flag == D_HNDRDY) {
			*((double *)(p + sizeof(struct com_mem))) = (double)time;
			((struct com_mem *)p)->cm_flag = D_PDPRDY;
			kill(getppid(), SIGDATA);
		}
		time++;
		if (time >= 60 * 60 * 12) {
			time = 0;
		}
	}
}	/* end of main() */
