/* tankserve.c */

/* 1986-04-06, Peter Andersson, Dataindustrier DIAB AB */

#include	<signal.h>
#include	<com_mem.h>

double	tankdata[] = {
	0.5,
	0.25,
	0.75,
	0.6,
	0.5,
	0.4,
	0.3,
	0.2,
	0.1,
	0.0,
	0.1,
	0.2,
	0.3,
	0.4,
	0.5,
	0.6,
	0.7,
	0.8,
	0.9,
	1.0,
	0.05,
	0.06,
	0.07,
	0.08,
	0.09,
	0.1,
	0.09,
	0.08,
	0.07,
	0.06,
	0.05,
	0.04,
	0.03,
	0.02,
	0.01,
	0.00,
	0.2,
	0.4,
	0.6,
	0.8,
	1.0,
	0.5,
	-1.0
};

main(argc, argv)
int	argc;
char	**argv;
{
	char	*p;
	int	shmid;
	int	i;
	char	*shmat();

	if (argc != 2) {
		exit(1);
	}
	shmid = atoi(*(argv + 1));
	if ((int)(p = shmat(shmid, (char *)0, 0)) < 0) {
		exit(1);
	}
	i = 0;
	for ( ; ; ) {
		sleep(2);
		if (((struct com_mem *)p)->cm_flag == D_HNDRDY) {
			*((double *)(p + sizeof(struct com_mem))) = tankdata[i];
			((struct com_mem *)p)->cm_flag = D_PDPRDY;
			kill(getppid(), SIGDATA);
		}
		if (tankdata[++i] < 0.0) {
			i = 0;
		}
	}
}	/* end of main() */
