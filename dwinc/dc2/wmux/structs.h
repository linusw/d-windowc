

struct cmddat {
	int	cmd;	/* Command # */
	int	wnd;	/* window descriptor */
	int	len;	/* Length of data field */
} ;

/*
** Host Alarm structure
*/
struct halrm {
	int	flg;
	int	wnd;
	int	time;
	int	len;
	byte	str[260];
} ;

