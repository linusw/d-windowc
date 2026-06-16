/*
** Init process for DataColor II
** Kill this process by sending a SIGPWR (power fail) signal to it
*/

#include	<stdio.h>
#include	<fcntl.h>
#include	<signal.h>
#include	<sys/errno.h>

#define	PARTABSZ	15		/* Max number parameters */
#define	BUFSZ		150		/* Max total parameter lenght */

#define	INIT_FILE	"/etc/inittabdc2"

/*
** Fill parameter buffers
*/
get_par(fs, tab, buf)
register FILE	*fs;
register char	**tab;
register char	*buf;
{
register char	*wrk;
	 int	nice;
	 char	*get_word();

	while (1) {
		/*
		** Read until EOF or line not comment 
		*/
		if (fgets(buf, BUFSZ, fs) == NULL) {
			*tab = NULL;
			return(255);		/* Impossible nice val */
		}
		if (*buf != '#') {
			break;
		}
	}
	nice = 0;
	wrk = get_word(buf);
	if (strcmp(buf, "nice") == 0) {
		nice = atoi(wrk+1);
		wrk = get_word(wrk);
	}
	else {
		*tab = buf;
		tab++;
	}
	buf = wrk;
	while ((wrk = get_word(buf)) != buf) {
		*tab = buf;
		buf = wrk;
		tab++;
	}
	*tab = NULL;
	return(nice);
}
/*
** Get first word in string buf
*/
char *
get_word(buf)
char	*buf;
{
	while (*buf == ' ') {
		buf++;
	}
	while (*buf != ' ') {
		if (*buf == NULL) {
			return(buf);
		}
		if (*buf == '\n') {
			break;
		}
		buf++;
	}
	*buf++ = NULL;
	return(buf);
}

main()
{
	FILE	*fs;			/* Parameter file */
	int	fd0, fd1;		/* Process id */
	int	fd2, fd3;
	char	*partab0[PARTABSZ];	/* Pointers to parameters */
	char	*partab1[PARTABSZ];
	char	*partab2[PARTABSZ];
	char	*partab3[PARTABSZ];
	char	buf0[BUFSZ];		/* Parameter buffers */
	char	buf1[BUFSZ];
	char	buf2[BUFSZ];
	char	buf3[BUFSZ];
	int	nice0, nice1;		/* Process priority */
	int	nice2, nice3;

extern	int	errno;

	signal(SIGHUP, SIG_IGN);
	signal(SIGINT, SIG_IGN);
	signal(SIGQUIT, SIG_IGN);
	signal(SIGTRAP, SIG_IGN);
	signal(SIGEMT, SIG_IGN);
	signal(SIGIOT, SIG_IGN);
	signal(SIGALRM, SIG_IGN);
	signal(SIGTERM, SIG_IGN);
	signal(SIGUSR1, SIG_IGN);
	signal(SIGUSR2, SIG_IGN);
	/*
	** Get external parameter file
	*/
	printf("Init started \n");
	if ((fs = fopen(INIT_FILE, "r")) == NULL) {
		error("Can't open inittabdc2");
	}
	/*
	** Fill parameter buffers
	*/
	nice0 = get_par(fs, partab0, buf0);  /* DWindowDC 1 */
	nice1 = get_par(fs, partab1, buf1);  /* wmux 1 */
	nice2 = get_par(fs, partab2, buf2);  /* DWindowDC 2 */
	nice3 = get_par(fs, partab3, buf3);  /* wmux 2 */
	/*
	** Start new processes
	*/
	if ((fd0 = start(nice0, &partab0[0])) >= 0) {
		if ((fd1 = start(nice1, &partab1[0])) < 0) {
			kill(fd0, SIGTERM);
			error("Can't start first wmux");
		}
	}
	else{
		error("Can't start first DWindowDC");
	}
	
	if (nice2 < 20 && nice3 < 20) {
		/*
		**  OK to start second DCII
		*/
		if ((fd2 = start(nice2, partab2)) >= 0) {
			if ((fd3 = start(nice3, partab3)) < 0) {
				kill(SIGTERM, fd2);
				printf("Can't start second wmux\n");
			}
		}
		else{
			printf("Can't start second DWindowDC\n");
		}
	
	}
	for ( ; ;) {
		/*
		** If this process dies system will go down
		*/
		if (wait((int *)(0)) < 0 && errno == EINTR) {
			/*
			** POWERFAIL SIGNAL
			*/
			kill(fd1, SIGTERM);
			kill(fd0, SIGTERM);
			if (nice2 < 20 && nice3 < 20) {
				kill(fd3, SIGTERM);
				kill(fd2, SIGTERM);
			}
			sleep(1);
			exit(0);
		}
	}
}

/*
** Start new process, return pid or error (pid < 0)
** sleep 5 sec to give time for new process to get loaded
*/
start(niceval, par)
int	niceval;	/* priority for new process */
char	**par;		/* program name with parameters */
{
	int	fd;

	if ((fd = fork()) == 0) {
		nice(niceval);
		execv(*par, par);
		exit(0);
	}
	else if (fd > 0) {
		sleep(5);
	}
	return(fd);
}

error(err)
char *err;
{
	printf("Init: Error: %s\n", err);
	exit(0);
}

