/* wmux.c */

#ifdef NOREGS
#define	Register
#else
#define	Register	register
#endif
/* SCA or MODO must be set for poper action. */
#ifdef SCA
#define		VERSION		"Window multiplexor 1.1 (SCA)"
#endif
#ifdef MODO
#define		VERSION		"Window multiplexor 1.2 (MODO)"
#endif
#include	<dwinc.h>
#include	<sys/ioctl.h>
#include	<sys/termio.h>
#include	<fcntl.h>
#ifndef F_SETCT
#define		F_SETCT		97		/* DIAB private */
#endif  F_SETCT
#include	<stdio.h>
#include	<signal.h>
#include	<dnix/types.h>
#include	<dnix/itrq.h>
#include	<dnix/fcodes.h>
#include	<dnix/bootrec.h>
#include	"defs.h"
#include	"structs.h"
#include	"globals.h"

#ifndef PKEYSIG
#define		PKEYSIG		(('p' << 8) | 9)
#endif  PKEYSIG

/*#define LOGDATA /* Log host communication to /tmp/wmux.log pm 890914 */

#ifdef DBG
FILE *dbgfile = stderr;
#endif
#ifdef LOGDATA
char		logbuf[256];	/* for string handling at log */
int		logfd;		/* file descriptor for log file */
int		loglen;		
#endif /* LOGDATA */

#define SETUPCLOSE '\200'
/*
** Open Setup Window,
** returns 1 if wmux emulator has been changed else  0.
*/
set_up(par)
int	par;
/*
** par bitfield usage:  bit
**			0 - 1	MODE		(VT100, TEKTRONIX, DCI, DCII)
**			2 - 3	BAUD RATE	(4800, 9600, 18200, 38400)
**			4 - 5	PARITY		(NONE, ODD, EVEN)
**			6	CHAR SIZE	(8 bit, 7 bit)
**			7	INPUT CONTROL	(XOFF, NONE)
*/
{
	int	fd;
	int	i;
	int	old;
	char	ch;
struct  termio	tty;
static struct windat	wnd = WND_SETUP;	/* Window structure */
static struct headata	hdt = HDT_DATA;		/* Header text structure */
	char	s_getchar();
	
	if ((fd = open(Mntfile, 2)) < 0 || wincreat(fd, &wnd) < 0) {
		return(-1);
	}
	winhead(fd, &hdt);
	tty.c_iflag = 0;
	tty.c_cflag = (CS8 | B9600 | CREAD);
	tty.c_lflag = 0;
	tty.c_oflag = 0;
	ioctl(fd, TCSETA, &tty);
	def_fnkey(fd);

	
	prnt_setup(fd, par);
	old = 0201;
	i = 0;
	for ( ; ;) {
		ch = s_getchar(fd);
		if (old == ch) {
			i++;
		}
		else if (ch > 0) {
			old = ch;
			i = 0;
		}
		switch (ch) {
		case 'M':
		case 'm':	/* WMUX MODE */
			i %= 4;
			toggle(fd, P_EMUL, i);
			set_par(P_EMUL, i, &par);
			clr_mess(fd);
			break;
		case 'B':
		case 'b':	/* BAUD RATE */
			i %= 4;
			toggle(fd, P_BAUD, i);
			set_par(P_BAUD, i, &par);
			clr_mess(fd);
			break;
		case 'P':
		case 'p':	/* PARITY */
			i %= 3;
			toggle(fd, P_PARITY, i);
			set_par(P_PARITY, i, &par);
			clr_mess(fd);
			break;
		case 'C':
		case 'c':	/* NUMBER BITS */
			i %= 2;
			toggle(fd, P_NBITS, i);
			set_par(P_NBITS, i, &par);
			clr_mess(fd);
			break;
		case 'I':	/* INPUT CONTROL */
		case 'i':
			i %= 2;
			toggle(fd, P_XOFF, i);
			set_par(P_XOFF, i, &par);
			clr_mess(fd);
			break;
		case 'S':
		case 's':	/* Save in nvram */
			set_nvram(par);
			write(fd, "\033[14;5HSAVED IN NVRAM", 21);
			break;
		case 'E':
		case 'e':
			close(fd);
			if ((par ^ Config) & ~MASK_EMUL) {
				set_tty(Tty, par);
			}
			i = Config;
			Config = par;
			return((i - par) & MASK_EMUL);
			break;
		case SETUPCLOSE:
		case 'Q':
		case 'q':
			close(fd);
			return(0);
			break;
		}
	}
}

clr_mess(fd)
int	fd;
{
	write(fd, "\033[14;5H\033[0K", 11);
	return;
}

toggle(fd, typ, val)
Register int	fd;
Register int	typ;	/* Parameter type (Ex. Mode, BAUD RATE ...) */
Register int	val;	/* Value (Ex. 4800, 9600 ...baud) */
{
static char	clr[] = "\033[yy;20H\033[0K"; /* set position and clear rest of line */
Register char	*p;
Register int	i;

	i = typ + SETUP_YORG - '0' + 1;
	clr[3] = i % 10 + '0';
	clr[2] = (i / 10) % 10 + '0';
	write(fd, clr, strlen(clr));
	p = param[typ];
	for (i = val; i >= 0; i--) {
		while (*p++ != NULL) {
			;
		}
	}
	write(fd, p, strlen(p));
}


/*
** Get input and check against setup sequence
*/
char
s_getchar(fd)
int	fd;
{
static  char	*p = SETUP_SEQ;
static  int	pos = 0;
	char	ch;

	if (read(fd, &ch, 1) <= 0) {
		return(-1);
	}
	if (*(p + pos) == ch) {
		if (++pos == strlen(SETUP_SEQ)) {
			pos = 0;
			return(SETUPCLOSE);
		}
	}
	else {
		pos = 0;
	}
	return(ch);
}

/*
** Print current Setup
** Initiate icons
*/
prnt_setup(fd, par)
Register int	fd;
Register int	par;
{
Register int	i;
Register char	*p;
static	 char	s[] = { '\033', '[', SETUP_YORG, 'E', '\0'};
struct icondat	ic;

	write(fd, s, strlen(s));
	ic.id_xorg = 0;
	ic.id_yorg = SETUP_YORG - '0' - 1;
	ic.id_seq[1] = NULL;
	ic.id_imsk  = 0x3;
	ic.id_flags = 0x0121;
	ic.id_ysz  = 1;

	for (i = 0; i < PARNUM; i++) {
		p = param[i];			/* write alternative */
		write(fd, p, strlen(p));
		write(fd, "\033[1E", 4);
		ic.id_yorg += 1;		/* set icon */
		ic.id_xsz  = strlen(p);
		ic.id_seq[0] = *p;		/* First letter to icon str */
		winicon(fd, &ic);
		if (i == PARNUM - 4) {
			write(fd, "\033[1E", 4);
			ic.id_yorg += 1;
		}
	}

	toggle(fd, P_EMUL, par & MASK_EMUL);
	toggle(fd, P_BAUD, ((par & MASK_BAUD) >>2) & 0x03);
	toggle(fd, P_PARITY, ((par & MASK_PARITY) >>4) & 0x03);
	toggle(fd, P_NBITS, ((par & MASK_NBITS) >>5) & 0x01);
	toggle(fd, P_XOFF, ((par & MASK_XOFF) >>6) & 0x01);

	return;
}


set_par(typ, val, par)
int	typ;		/* Parameter type (baud rate, parity etc) */
int	val;		/* value */
int	*par;
{
	switch (typ) {
	case P_EMUL:
		*par &= ~MASK_EMUL;
		*par |= val;
		break;
	case P_BAUD:
		*par &= ~MASK_BAUD;
		*par |= val <<2;
		break;
	case P_PARITY:
		*par &= ~MASK_PARITY;
		*par |= val <<4;
		break;
	case P_NBITS:
		*par &= ~MASK_NBITS;
		*par |= val <<6;
		break;
	case P_XOFF:
		*par &= ~MASK_XOFF;
		*par |= val <<7;
		break;
	default:
		break;
	}
	return;
}

int
get_nvram()
{
	int	fd;
	int	i;

	if (((fd = open(NVRAM, O_RDONLY)) < 0)
	  || (read(fd, (char *)(&Nvram), sizeof(struct bootrec)) != sizeof(struct bootrec))) {
	  	close(fd);
		error("ERR GET NVRAM\n", " ");
	}
	close(fd);
	return(Nvram.bo_free);
}

/*
**  Save parameters in nvram.
*/
set_nvram(data)
int	data;
{
int	fd;
char	chksum();

	if ((fd = open(NVRAM, O_WRONLY)) < 0) {
		error("ERR SET NVRAM", " ");
	}
	Nvram.bo_free = data;
	Nvram.bo_chsum = -chksum((char *)(&Nvram), sizeof(struct bootrec));
	write(fd, (char *)(&Nvram), sizeof(struct bootrec));
	close(fd);
	return;
}

char
chksum(cp, i)
Register char	*cp;	/* chksum string */
Register int	i;	/* No bytes to do chksum on */
{
Register unsigned	c;

	c = 0;
	while (--i) {
		c += (c > 255) ? ((*cp++ & 0377) - 255) : (*cp++ & 0377);
	}
	if (c > 255) {
		c -= 255;
	}
	return((char)(c));
}

set_tty(fd, par)
int	fd;		/* tty port file descriptor */
int	par;		/* Config parameter */
{
Register struct termio	tty;
Register int	tmp;

	/*
	** LINE FLAGS
	*/
	tty.c_lflag = 0;
	/*
	** CONTROL FLAGS
	*/
	tty.c_cflag = 0;
	/* 
	** Set speed, (this is a dangerous but fast way)
	*/
	if ((tmp = ((par & MASK_BAUD) >>2)) == 0) {
		tty.c_cflag = B4800;
	}
	else if (tmp == 1) {
		tty.c_cflag = B9600;
	}
	else if (tmp == 2) {
		tty.c_cflag = B19200;
	}
	else {
		tty.c_cflag = B38400;
	}
	/*
	** PARITY
	*/
	switch ((par & MASK_PARITY) >>4) {
	case 0:				/* No parity */
		break;
	case 1:				/* ODD parity */
		tty.c_cflag |= PARENB | PARODD;
		break;
	case 2:				/* EVEN parity */
		tty.c_cflag &= ~PARODD;
		tty.c_cflag |= PARENB;
		break;
	}
	if (par & MASK_NBITS) {
		tty.c_cflag |= CS7;
	}
	else {
		tty.c_cflag |= CS8;
	}
	tty.c_cflag |= CREAD | CLOCAL;
	/*
	** OUTPUT FLAGS
	*/
	tty.c_oflag = 0;
	/*
	** INPUT FLAGS
	*/
	tty.c_iflag = 0;
	if (par & MASK_XOFF) {
		tty.c_iflag &= ~IXOFF;
	}
	else {
		tty.c_iflag |= IXOFF;
	}
	tty.c_cc[4] = W_VMIN;
	tty.c_cc[5] = W_VTIME;
	ioctl(fd, TCSETA, &tty);
	fcntl(fd, F_SETFD, O_RDWR);
	return;
}

/*
**  Initiates tty - port, returns a filedescriptor
*/
int
tty_init(dev)
byte	*dev;		/* NULL terminated string */
{
	static	struct	termio	tty;
	int fd;

	signal(SIGHUP, SIG_IGN);
	setpgrp();
	if ((fd = open((char *)dev, O_RDWR | O_NDELAY)) >= 0) {
		if (fcntl(fd, F_SETCT, 0) < 0) {
			return(-1);
		}
		set_tty(fd, Config);
	}
	return(fd);
}


/*	Converts ASCII sign's into shorts (2-byte).
**	Returns # byte's left in packet or ERROR.
*/
int
fill_shorts(sp, i, str, len)
Register short		*sp;		/* String of shorts to fill */
Register int		i;		/* # elements in string sp */
Register byte		*str;		/* Input string */
Register int		len;		/* # byte's in input string */
{
	Register int	sgn;

	for ( ; i > 0; i--) {
		if (*str == '-') {
			sgn = TRUE;
			str++;
			len--;
		} else
			sgn = FALSE;
		*sp = 0;
		while ( *str >= '0' && *str <= '9') {
			*sp = 10 * *sp + *str++ - '0';
			if (--len < 0)
				return(ERROR);
		}
		str++;
		if (--len < 0)
			return(ERROR);
		if (sgn)
			*sp = -*sp;
		sp++;
	}	
	return(len);
}

/*
**	Write data to tty - port.
*/
tty_write(cmd, wnd, len, str)
int		cmd;			/* command # */
int		wnd;			/* window # */
int		len;			/* lenght of str */
byte		*str;			/* string to output */
{
	byte		header[10];	/* contains header string */
	Register byte	*p, *h;		/* temp pointers */
	Register int	i, x;		/* temp integers */

	if (cmd < 0 || len < 0)
		return;
	p = header;
	h = (byte *)Commands[cmd];	/* point to global command string */
	for (i = 4; i > 0; i--)
		*p++ = *h++;

	p = &header[9];
	for (i = 4, x = len; i > 0; i--, x /= 10)   /* string 'str' lenght */
		*p-- = x % 10 + '0';

	if (wnd < 0) {
		*p-- = '-';				/* Error, wnd number */
		*p   = '-';
	} else {
		*p-- = wnd % 10 + '0';			/* window # */
		*p   = (wnd / 10) % 10 + '0';
	}

#ifdef LOGDATA
	loglen = 10 + (len > 0 ? len : 0); /* total data data len to HOST */
	write(logfd, "W", 1);
	write(logfd, &loglen, sizeof(loglen));
	write(logfd, header, 10);
	if(len > 0){
		write(logfd, str, len);
	}
	dnix(F_IOCR, logfd, 0, 0, SF_FLUS, 0, 0, 0);
#endif

	write(Tty, header, 10);			/* output header */
	if (len > 0)
		write(Tty, str, len);		/* output data */
	return;
}

/*
**	Open and Create window. Return window # or Error code to host computer.
**	If datacolor window initiate NOWAIT read handling.
*/
wnd_open(cmd, str)
struct cmddat	*cmd;
byte		*str;
{
	struct windat	wnd;		/* window create structure */
	Register int	wd;		/* window descriptor */
	int		fill_shorts();
	static struct termio	tty;

	if (fill_shorts(&wnd, WINDAT, str, cmd->len) < 0) {
		wd = ERROR;
	}
	else if ((wd = open(Mntfile, 2)) >= 0) {
		if (wnd.wd_ttyp == T_DCII) {
			wnd.wd_tflgs = Hrd_cpy;	/* set Hard Copy device */
		}
		if (wincreat(wd, &wnd) < 0) {
			close(wd);
			wd = ERROR;
		}
		else {
			set_comm(wd);
		}
	}
	tty_write(WNOPEN, wd, 0, NULL);
	return;
}

/*
**	Alter window position and size.
*/
wnd_alter(cmd, str)
struct cmddat	*cmd;
byte		*str;
{
	struct waltdat	wld;		/* Window alter structure */
	int		fill_shorts();

	if (fill_shorts(&wld, WALTDAT, str, cmd->len) >= 0)
		winalter(cmd->wnd, &wld);
	return;
}

/*
**	Insert header text in window boarder.
*/
wnd_head(cmd, str)
struct cmddat	*cmd;
byte		*str;
{
	struct headata	hd;		/* structure used to insert header */
	Register int	i;		/* temp int */
	int		fill_shorts();

	i = 0;
	while (*str != ' ') {
		if (i < HDRSIZE - 1)
			hd.hd_str[i++] = *str++;
		else
			str++;
	}
	str++;
	hd.hd_str[i] = '\0';
	if (fill_shorts(&hd.hd_sgn, 2, str, cmd->len - i) >= 0) {
		winhead(cmd->wnd, &hd);
	}
	return;
}
/*
**	Alter window flags.
*/
wnd_flags(cmd, str)
struct cmddat	*cmd;
byte		*str;
{
	struct flgdata	fld;
	int		fill_shorts();

	if (fill_shorts(&fld.fl_flags, 1, str, cmd->len) >= 0)
		winflgs(cmd->wnd, &fld);
	return;
}

wnd_ioctl(cmd, str)
struct cmddat	*cmd;
byte		*str;
{
	int		tmp;		/* temp variable */
	struct termio	tty;

	ioctl(cmd->wnd, TCGETA, &tty);
	if (( tmp = fill_shorts(&tty, 4, str, cmd->len)) >= 0) {	/* c_iflag, c_oflag, c_oflag, c_lflag */
		str += tmp;
		ioctl(cmd->wnd, TCSETA, &tty);
	}
	return;
}

/*
**  Map colors for one window.
*/
wnd_mapcolor(cmd, str)
struct cmddat	*cmd;
byte		*str;
{
	 int		fill_shorts();
	 struct colmap	bp;		/* color map table, 255 elements */
Register short		*sbp;
Register int		i;

	if (fill_shorts(&bp, COLMAP, str, cmd->len) >= 0)
		winccmt(cmd->wnd, &bp);
	else if (fill_shorts(&bp, 32, str, cmd->len) >= 0) {
		/*
		** Try with only 32 colours
		*/
		sbp = (short *)(&bp);
		sbp += 32;
		for (i = 32; i < 256; i++)
			*sbp++ = i;
		winccmt(cmd->wnd, &bp);
	}
	return;
}

/*
**  Icon support, set up new icon.
*/
wnd_icon(cmd, str)
struct cmddat	*cmd;
byte		*str;
{
	int		fill_shorts();
	int		x, i;			/* temp var */
	byte		retid[WX_RETSZ];	/* return id, refernce to icon */
	struct icondat	bp;			/* structure to set up one icon */

	if ((i = fill_shorts(&bp, 4, str, cmd->len)) > 0) {
		str += cmd->len - i;
		x = 0;
		while (*str != WX_EOT) {
			if (x < ISEQLEN - 1) {
				bp.id_seq[x++] = *str++;
			}
			else {
				str++;
			}
		}
		str++;
		bp.id_seq[x] = '\0';
		if ((i -= x) > 0) {
			if ( fill_shorts(&bp.id_imsk, 2, str, i) >= 0) {
				if (winicon(cmd->wnd, &bp) > 0) {
					i = WX_RETSZ;
					do {
						retid[--i] = bp.id_id % 10 + '0';
					} while (i > 0 && (bp.id_id /= 10) > 0);
				}
				else {
					retid[WX_RET - 1] = '-';
					i = WX_RET - 1;
				}
				tty_write(WNICON, cmd->wnd, WX_RET - i, &retid[i]);
			}
		}
	}
	return;
}

/*
**  Remove one icon from window.
*/
wnd_rm1ic(cmd, str)
struct cmddat	*cmd;
byte		*str;
{
Register	int	i;
Register	int	id;	/* Icon id number */

	id = 0;
	for (i = cmd->len; i > 0; i--)
		id = 10 * id + *str++ - '0';
	winrm1ic(cmd->wnd, id);
	return;
}

/*
**  Translates cmd-string into integers in cmd_struct.
*/
cmd_translate(cmds, cmd_struct)
Register byte		*cmds;		/* 11 byte command string: "cmd, wnd, len" */
Register struct cmddat	*cmd_struct;
{
	Register int		i;

	for (i = 0; i < NRCMDS; i++) {
		if (strcmp(Commands[i], cmds) == 0)
			break;
	}
	cmd_struct->cmd = i;

	cmds += 5;
	cmd_struct->wnd = (*cmds - '0') * 10 + *(cmds + 1) - '0';
	cmds += 2;
	cmd_struct->len = 0;
	for (i = 4; i > 0; i--)
		cmd_struct->len = 10 * cmd_struct->len + *cmds++ - '0';
	return;
}

/*
**	Interprets host computer commands.
*/
cmd_intp(cmd, str)
struct cmddat	*cmd;
byte		*str;
{
	if (cmd->cmd != WNOPEN && cmd->cmd != WNRMWN && cmd->wnd <= Dmy) {
		return;		/* Not Valid Window */
	}
	switch (cmd->cmd) {
	case WNOPEN:
		wnd_open(cmd, str);
		break;
	case WNCLOS:
		/*
		** Close a window not anything else !!!
		*/
		if (Dc_req[cmd->wnd] > 0) {
			dnix(F_CANCEL, Dc_req[cmd->wnd], 0, 0);	/* Cancel NOWAIT read request */
			Dc_req[cmd->wnd] = -1;
		}
		close(cmd->wnd);
		break;
	case WNIOCT:
		wnd_ioctl(cmd, str);
		break;
	case WNHEAD:
		wnd_head(cmd, str);
		break;
	case WNALTR:
		wnd_alter(cmd, str);
		break;
	case WNLEVZ:
		winlevel(cmd->wnd);
		break;
	case WNRMWN:
		cancel_all();
		break;
	case WNCCMT:
		wnd_mapcolor(cmd, str);
		break;
	case WNICON:
		wnd_icon(cmd, str);
		break;
	case WNRMIC:
		winrmic(cmd->wnd);
		break;
	case WNRMOI:
		wnd_rm1ic(cmd, str);
		break;
	}
	return;
}

/*
** Sort out command string and parameters.
*/
fix_cmd(str, nbyte)
Register byte	*str;
Register int		nbyte;			/* number of byte's in str */
{
	static int	cmd_nbyte = 4;	/* # of byte's to read into cmd_buf */
	static byte	cmd_buf[11];	/* 4-byte CMD, '\0', 2-byte WND, 4-byte LEN */
	static byte	mode = READ_CMD;
	static byte	*p = cmd_buf;
	static byte	*oldbuf;	/* save buffer pointer */
	static int	nbuf = 0;	/* # byte's in oldbuf */

	while (nbyte > 0) {
		switch (mode) {
		case READ_CMD:		/* Read 4-byte command string */
			while (nbyte > 0 && cmd_nbyte > 0) {
				nbyte--;
				if (*str < 'A' || *str > 'Z' ) {
					p = cmd_buf;
					cmd_nbyte = 4;
					str++;
					continue;
				}
				cmd_nbyte--;
				*p++ = *str++;
			}
			if (cmd_nbyte == 0) {
				mode = READ_WND;
				cmd_nbyte = 2;
				*p++ = NULL;
			}
			if (nbyte == 0)
				return;
		case READ_WND:		/* Read 2-byte Window # */
			while (nbyte > 0 && cmd_nbyte > 0) {
				cmd_nbyte--;
				if (*str >= '0' && *str <= '9') {
					*p++ = *str++;
					nbyte--;
				} else {
					cmd_nbyte = -1;	/* ERROR */
					str++;
				}
			}
			if (cmd_nbyte < 0) {
				mode = READ_CMD;	/* Restart reading */
				p = cmd_buf;
				cmd_nbyte = 4;
				break;			/* break switch */
			}
			if (cmd_nbyte == 0) {
				mode = READ_LEN;
				cmd_nbyte = 4;
			}
			if (nbyte == 0)
				return;
		case READ_LEN:		/* Read 4-byte data-length */
			while (nbyte > 0 && cmd_nbyte > 0) {
				nbyte--;
				if (*str >= '0' && *str <= '9') {
					*p++ = *str++;
					cmd_nbyte--;
				}
				else {
					cmd_nbyte = -1;		/* ERROR */
					str++;
				}
			}
			if (cmd_nbyte < 0) {
				mode = READ_CMD;	/* Restart reading */
				p = cmd_buf;
				cmd_nbyte = 4;
				break;			/* break switch */
			}
			if (cmd_nbyte == 0) {
				cmd_translate(cmd_buf, &cmd_struct);
				mode = INTP_CMD;
			}
			else
				return;
		case INTP_CMD:
			if (cmd_struct.cmd == WNWRIT) {
				/*
				**	WRIT - write command, transfer data to window
				*/
				if (cmd_struct.len <= nbyte) {
#ifdef LOGDATA
					loglen = cmd_struct.len;
					write(logfd, "H", 1);
					write(logfd, &loglen, sizeof(loglen));
					write(logfd, str, loglen);
					dnix(F_IOCR, logfd, 0, 0, SF_FLUS, 0, 0, 0);
#endif /* LOGDATA */
					if(write(cmd_struct.wnd, str, cmd_struct.len) != cmd_struct.len){
						error("Can't write to Window handler","");
					}
					nbyte -= cmd_struct.len;
					str   += cmd_struct.len;
					mode = READ_CMD;
					p = cmd_buf;
					cmd_nbyte = 4;
				}
				else if (nbyte > 0) {
#ifdef LOGDATA
					loglen = nbyte;
					write(logfd, "H", 1);
					write(logfd, &loglen, sizeof(loglen));
					write(logfd, str, loglen);
					dnix(F_IOCR, logfd, 0, 0, SF_FLUS, 0, 0, 0);
#endif /* LOGDATA */
					if(write(cmd_struct.wnd, str, nbyte) != nbyte){
						error("Can't write to Window handler","");
					}
					cmd_struct.len -= nbyte;
					nbyte = 0;
				}
			}
			/*
			** Window Handler command
			*/
			else {
				if (nbuf != 0) { /* First byte's left since last time */
					p = oldbuf + nbuf;
					while (nbyte > 0 && nbuf < cmd_struct.len) {
						nbyte--;
						nbuf++;
						*p++ = *str++;
					}
					if (nbuf == cmd_struct.len) {
						cmd_intp(&cmd_struct, oldbuf);
						free(oldbuf);
						nbuf = 0;
						mode = READ_CMD;
						p = cmd_buf;
						cmd_nbyte = 4;
					}
					else 
						return;
				}
				else if (nbyte >= cmd_struct.len) {
					cmd_intp(&cmd_struct, str);
					str += cmd_struct.len;
					nbyte -= cmd_struct.len;
					mode = READ_CMD;
					p = cmd_buf;
					cmd_nbyte = 4;
				}
				else {
					if ((p = (byte *)malloc(cmd_struct.len)) != NULL) {
						oldbuf = p;
						nbuf = nbyte;
						for (; nbyte > 0; nbyte--) {
							*p++ = *str++;
						}
					}
					else {
						mode = READ_WND;
						p = cmd_buf;
						cmd_nbyte = 4;
					}
				}
			}
		}  /* switch (mode) */
	}  /* while (nbyte > 0) */
	return;
}

/*
**	Search string for Setup sequence, returns 1 if found, otherwise 0.
*/
chk_setup(str, len)
Register byte	*str;
Register int	len;
{
Register int	i;			/* Position counter */
Register char	*p;

	p = SETUP_SEQ;		/* Compare string */
	i = 0;
	while (--len >= 0) {
		if (*str++ == *(p + i)) {
			if (++i == strlen(SETUP_SEQ)) {
				return(1);
			}
		}
		else {
			i = 0;
		}
	}
	return(0);		/* NOT Found */
}
/*
**	Search string for Alarm sequence, returns 1 if found, otherwise 0.
**	- change char costant by 1989-06-22 / pm
*/
int
chk_alrm(id, str, len)
Register int	id;	/* Window number */
Register byte	*str;
Register int	len;
{
Register int	i;
Register byte	*p;

	p = (byte *)ALARM_SEQ;		/* Alarm string header */
	i = 0;
	while (--len >= 0) {
		if (*str++ == *(p+i)) {
			if (++i == strlen(ALARM_SEQ)) {
				if (--len > 0 && *str++ == 0372) {	
					set_alarm(id, str, len);
					return(1);
				}
			}
		}
		else {
			i = 0;
		}
	}
	return(0);
}
/*
** Catch DCII user defined Alarm
*/
catch_t dc2sig()
{
Register int	wn;

	if (Dc_alrm.flg == YES) {
		Dc_alrm.flg = NO;
		signal(SIGALRM, dc2sig);
		alarm(Dc_alrm.time);
	}
	else if ((Config & MASK_EMUL) == WT_DCII) {
		cancel_all();
		if ((wn = vt100_open()) > 0) {
			write(wn, Dc_alrm.str, Dc_alrm.len);
		}
	}
	else {
		for (wn = 50; wn > 0; wn--) {
			/*
			** Write NULL signs to sync DC commands
			*/
			write(Dc_alrm.wnd, "\000\000\000\000\000\000\000\000\000\000", 10);
		}
		write(Dc_alrm.wnd, Dc_alrm.str, Dc_alrm.len);
	}
}

/*
**  Set host alarm
*/
set_alarm(wnd, str, len)
Register int	wnd;		/* Window number */
Register byte	*str;		/* Alarm command string */
Register int	len;
{
Register int	i;
Register byte	*p;

	if (*str == '\040' && len > 4) {
		/*
		** Set User Defined Alarm
		*/
		Dc_alrm.flg = YES;
		Dc_alrm.wnd = wnd;
		Dc_alrm.time = (*(str+1) - 040 ) / 2;
		p = Dc_alrm.str;
		str += 2;
		/*
		** Copy Alarm Text String
		*/
		i = 0;
		len -= 2;
		while (*str != NULL) {
			if (i >= len) {
				break;
			}
			*p++ = *str++;
			i++;
		}
		Dc_alrm.len = i;
		signal(SIGALRM, dc2sig);
		alarm(Dc_alrm.time);
	}
	else if (*str == '\041') {
		/*
		** Cancel Alarm Request
		*/
		alarm(0);
		Dc_alrm.time = 0;
	}
}
#if 0
ttysig()
{
static	int	sig = SIGTTY;

#ifdef LOGDATA
	write(logfd, "Q", 1);
	sprintf(logbuf, "Got ttysig");
	loglen = strlen(logbuf);
	write(logfd, &loglen, sizeof(loglen));
	write(logfd, logbuf, loglen);
#endif
	Input_tty = TRUE;
	signal(SIGTTY, ttysig);
	ioctl(Tty, PKEYSIG, &sig);
	return;
}
#endif
/*
**  Terminate program
*/
catch_t terminate(sig)
{
#ifdef LOGDATA
	sprintf(logbuf," Terminating sig %d\n", sig);
	write(logfd, "M", 1);	/* message */
	loglen = strlen(logbuf);
	write(logfd, &loglen, sizeof(loglen));
	write(logfd, logbuf, loglen);
	dnix(F_IOCR, logfd, 0, 0, SF_FLUS, 0, 0, 0);
#endif
	cancel_all();
	close(Dmy);
	winoff(Mnt);
	close(Mnt);
	close(Tty);
	close(Tq_fd);
	exit(0);
}

/*
** Start window muliplexing
*/
wmux(type, wn)
Register int	type;	/* VT100, TEK4105, DCI, DCII */
Register int	wn;	/* Window number if type NOT WT_DCII */
{
	int		i;
	Register int	id;
	Register int	len;
	Register byte	*str;
	Register byte	*in_buf;
	int		naprn;		/* request no. for nowait nap request */

	/*
	**  Set up tty-port signal
	*/
#if 0
	Input_tty = FALSE;
	i = SIGTTY;
	signal(SIGTTY, ttysig);
	ioctl(Tty, PKEYSIG, &i);
#endif

	write(Tty, "\021\021\021", 3);	/* Send Control Q */
#ifdef MODO
	write(Tty, " E\015", 3);	/* Special request from MODO */
#else
	ioctl(Tty, TCSBRK, 0);		/* Send break */
#endif
	if (Signflg) {
		write(Tty, Signstr, strlen(Signstr));
	}


	/*
	 * Alays have a nowait nap request pending in order to guarantee
	 * that we not will block on the trap queue read.
	 */
	naprn = dnix(F_NAP | F_NOWAIT, 100, 0, 0, 0, 0, Tq_fd, 0);

	in_buf = &In_buf[0];
	for( ; ; ) {
		/*
		** Take care of host output
		*/
		while (ioctl(Tty, FIORDCHK, 0) > 0) {
			if ((len = read(Tty, in_buf, INBFSZ)) > 0) {
#ifdef LOGDATA
				loglen = len; /* must be a static */
				write(logfd, "R", 1);
				write(logfd, &loglen, sizeof(len));
				write(logfd, in_buf, len);
				dnix(F_IOCR, logfd, 0, 0, SF_FLUS, 0, 0, 0);
#endif /* LOGDATA */
				if (type == WT_DCII) {
					fix_cmd(in_buf, len);
				}
				else {
					write(wn, in_buf, len);
				}
			}
			Dc_alrm.flg = YES;
		}
		/*
		** NOWAIT read on windows
		*/
		if (read(Tq_fd, &Tq_par, sizeof(struct itrq)) != sizeof(struct itrq)) {
			/* TTY signal or ERROR
			** take care of it in "while (ioctl(Tty, ....
			*/
		}
		else if (naprn == Tq_par.it_rn) {
			naprn = dnix(F_NAP | F_NOWAIT, 100, 0, 0, 0, 0, Tq_fd, 0);
		}
		else {
			if ((len = Tq_par.it_rpar) < 0 || (id = Tq_par.it_oid) < 0) {
			    	continue;
			}
			str = Dc_buf[id];
			if (chk_setup(str, len) > 0) {
				/*
				** Setup sequence found.
				*/
				Dc_req[id] = dnix(F_NOWAIT | F_READ, id, str, TERM_BFSZ, 0, 0, Tq_fd, id);
/*				signal(SIGTTY, SIG_IGN);*/
				return;
			}
			else if (chk_alrm(id, str, len) > 0) {
				;
			}
			else if (id != Dmy) {
				if (type == WT_DCII) {
					tty_write(WNWRIT, id, len, str);
				}
				else {
#ifdef LOGDATA
	loglen = (len > 0 ? len : 0); /* total data data len to HOST */
	write(logfd, "W", 1);
	write(logfd, &loglen, sizeof(loglen));
	if(len > 0){
		write(logfd, str, len);
	}
	dnix(F_IOCR, logfd, 0, 0, SF_FLUS, 0, 0, 0);
#endif
					write(Tty, str, len);
				}
			}
			/*
			** New Window read request
			*/
			Dc_req[id] = dnix(F_NOWAIT | F_READ, id, str, TERM_BFSZ, 0, 0, Tq_fd, id);
		}
	}
}

int
tek_open()
{
static struct windat	bp = TEK_DEF;
		int	wn;

	if ((wn = open(Mntfile, 2)) < 0 || wincreat(wn, &bp) < 0) {
		close(wn);
	}
	set_comm(wn);
	return(wn);
}

int
vt100_open()
{
static struct windat	bp = VT100_DEF;
		int	wn;

	if ((wn = open(Mntfile, 2)) < 0 || wincreat(wn, &bp) < 0) {
		close(wn);
	}
	set_comm(wn);
	return(wn);
}


int
dc1_open()
{
static struct windat	bp = DCI_DEF;
		int	wn;
		FILE *sgfile;
		int ch;
		unsigned char c;

	bp.wd_tflgs = Hrd_cpy;	/* set Hard Copy device */
	bp.wd_symb = 4;		/* FULT !!! */
	if ((wn = open(Mntfile, 2)) < 0 || wincreat(wn, &bp) < 0) {
		close(wn);
		bp.wd_symb = 0;
		if ((wn = open(Mntfile, 2)) < 0 || wincreat(wn, &bp) < 0) {
			write(Tty, "WMUX: Failed dc1_open\n", 22);
			close(wn);
		}
	}

	set_comm(wn);
#ifdef SCA
{
static unsigned char magcmd[]={ /* MAGNIFY 640,256 */
	0247,
	040,
	052,
	0137,
	047
};
	write(wn, magcmd, sizeof(magcmd));	/* Magnify command */
}
	if((sgfile = fopen("/usr/lib/DWindowC/symbols/sg1","r")) != NULL){
		while((ch = getc(sgfile)) != EOF){
			c = ch;
			write(wn,&c,1);
		}
		fclose(sgfile);
	}
	if((sgfile = fopen("/usr/lib/DWindowC/symbols/sg2","r")) != NULL){
		while((ch = getc(sgfile)) != EOF){
			c = ch;
			write(wn,&c,1);
		}
		fclose(sgfile);
	}

#else	
	write(wn, "\247 * (", 5);	/* Magnify command */
#endif	
	return(wn);
}

/*
** Cancel all pending NOWAIT READ REQUESTS and close all windows.
** Don't touch Tq_fd or Mnt or Dmy or Tty file descriptors.
*/
cancel_all(dummy)
{
	int	i;
	
	if (Dc_alrm.time != 0) {
		signal(SIGALRM, SIG_IGN);
		alarm(0);
		Dc_alrm.time = 0;
	}
#ifdef LOGDATA
	write(logfd, "M", 1);
	sprintf(logbuf, "Cancel all called from %x\n", *(((int *)&dummy) - 1));
	loglen = strlen(logbuf);
	write(logfd, &loglen, sizeof(loglen));
	write(logfd, logbuf, loglen);
	dnix(F_IOCR, logfd, 0, 0, SF_FLUS, 0, 0, 0);
#endif
	for (i = REQSZ - 1; i >= 0; i--) {
#ifdef LOGDATA
		if (i != Tq_fd && i != Mnt && i != Tty && i != Dmy && i != logfd) {
#else
		if (i != Tq_fd && i != Mnt && i != Tty && i != Dmy) {
#endif
			if (Dc_req[i] >= 0) {
				dnix(F_CANCEL, Dc_req[i], 0, 0);
				Dc_req[i] = -1;
			}
			close(i);
		}
	}
	return;
}

fix_nowaitmem()
{
Register int	i;
Register byte	*p;

	p = &Requestbuf[0];
	for (i = REQSZ - 1; i >= 0; i--) {
		Dc_buf[i] = p;
		p += TERM_BFSZ;
	}
	return;
}

wnd_hndlr(file)
char	*file;
{
	int	fd;

	if ((fd = open(file, 2)) < 0) {		/* Wake up the windowhandler */
		error("Can't open mountfile", file);
	}
	winon(fd);				/* Turn on window mode */
	return(fd);
}
/*
** Write signon message, convert /ooo	from octal to char
*/
signon(fd, str)
register int	fd;
register char	*str;
{
register int	i;
	 char	ch;

	while (*str != NULL) {
		if ((ch = *str++) == '/') {
			ch = 0;
			for (i = 3; i > 0; i--) {
				if (*str < '0' || *str > '7') {
					break;
				}
				else {
					ch = ch * 8 + *str++ - '0';
				}
			}
		}
		write(fd, &ch, 1);
	}
}

/*
** Open a dummy window (to take care of setup seqences)
*/
int
dummy_open()
{
Register int		wn;
static struct windat	bp = DUMMY_DEF;

	if ((wn = open(Mntfile, 2)) >= 0 && wincreat(wn, &bp) >= 0) {
		set_comm(wn);
		write(wn, "\245##", 3); 	/* DCII scale cmd (will load fonts) */
	}
	return(wn);
}

set_comm(fd)
Register int	fd;
{
Register struct termio	tty;

	tty.c_iflag = 0;
	tty.c_cflag = (CS8 | B9600 | CREAD);
	tty.c_lflag = 0;
	tty.c_oflag = 0;
	ioctl(fd, TCSETA, &tty);
	Dc_req[fd] = dnix(F_NOWAIT | F_READ, fd, Dc_buf[fd], TERM_BFSZ, 0, 0, Tq_fd, fd);
	def_fnkey(fd);
}

/*
**  Define Setup funktion key.
*/
def_fnkey(wn)
int	wn;	/* Window descriptor */
{
static struct s {
	struct wfnkey	wfnkp;
	char		setup[sizeof(SETUP_SEQ)];
} p = { 3, 0, sizeof(SETUP_SEQ), SETUP_SEQ};

	winfnkey(wn, &p.wfnkp, sizeof(struct s));
	return;
}

error(p1, p2)
char	*p1, *p2;
{
	fprintf(stderr, "WMUX : %s %s\n", p1, p2);
#ifdef LOGDATA
	sprintf(logbuf,"Error %s %s",p1,p2);
	write(logfd, "M", 1);
	loglen = strlen(logbuf);
	write(logfd, &loglen, sizeof(loglen));
	write(logfd, logbuf, loglen);
	dnix(F_IOCR, logfd, 0, 0, SF_FLUS, 0, 0, 0);
#endif	
	exit(1);			/* exit with error !! */
}

main(argc, argv)
int	argc;
char	**argv;
{
	int	i;			/* temp integer */
	int	wn;
	int	open_flag;

/*#ifdef 
	for(i = 1; i < 17;i++){
		(void) signal(i, terminate);
	}
#endif */
	
	if (argc > 1 && strcmp(argv[1], "-V") == 0) {
		error(VERSION, " ");
	}
	if (argc < 4) {
		error("Parameter error", " ");
	}
	Signflg = NO;
	if (argc > 4) {
		Signflg = YES;
		Signstr = (byte *)argv[4];
	}
	close(0);
	close(1);

	Mntfile = argv[2];
	Mnt = wnd_hndlr(Mntfile);

	for (i = 0; i < REQSZ; i++) {		/* Init NOWAIT request numbers */
		Dc_req[i] = -1;
	}
	if (strlen(argv[3]) != strlen("/dev/ttyXX")) {
		error("Printer device ?", argv[3]);
	}
	Hrd_cpy = atoi(argv[3] + 8);
/*
**  Open trap queue.
*/
	if ((Tq_fd = dnix(F_OTQ, 0, 0, 0)) < 0) { /* Open Trap Queue */
		error("Can't open trap queue", " ");
	}

/*
** Open tty port
*/
	Config = get_nvram();
#ifdef	DBG
	fprintf(dbgfile, "wmux: Config = %x\n", Config); 
#endif
	
	if ((Tty = tty_init(argv[1])) < 0) {
		error("Can't open host line", argv[1]);
	}

#ifdef LOGDATA
	/*
	 * Open a log file.
	 */
{
	extern char *mktemp();
	register char *s;
       	s = mktemp( "/tmp/wmuxXXXXXX");
	logfd = creat(s, 0666);
}
#endif /* LOGDATA */
/*
**  Set up terminate signal
*/
	signal(SIGTERM, terminate);
	

	fix_nowaitmem();
	/*   * * * * *
	**  Dmy is highest filedescriptor number not
	**  to be closed by WMUX command.
	*/
	Dmy = dummy_open();

	open_flag = FALSE;
	Dc_alrm.time = 0;


/*
** Main loop.
*/
#ifdef SCA
	Config = (Config & ~MASK_EMUL) | WT_DCI;
#endif
	for ( ; ; ) {
		if ((Config & MASK_EMUL) == WT_DCII) {
			wmux(WT_DCII, 0);
		}
		else if ((Config & MASK_EMUL) == WT_DCI) {
			if (!open_flag) {
				open_flag = TRUE;
				wn = dc1_open();
			}
			wmux(WT_DCI, wn);
		}
		else if ((Config & MASK_EMUL) == WT_TEK4105) {
			if (!open_flag) {
				open_flag = TRUE;
				wn = tek_open();
			}
			wmux(WT_TEK4105, wn);
		}
		else if ((Config & MASK_EMUL) == WT_VT100) {
			if (!open_flag) {
				open_flag = TRUE;
				wn = vt100_open();
			}
			wmux(WT_VT100, wn);
		}
		/*
		**  if wmux() returns it has found a setup sequence.
		*/
		if (set_up(Config) != 0) {
			/*
			** WMUX Emulator Change, shut all off.
			*/
			open_flag = FALSE;
			cancel_all();
		}
	}
	
}
