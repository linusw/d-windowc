/* undefs.h */

/*
 * This file contains definitions of constants which are not defined in
 * UNIX system V.
 */

/* 1986-10-08, Peter Andersson, Dataindustrier DIAB AB */


#ifndef F_SETCT
#define		F_SETCT		97
#endif  F_SETCT

#ifndef S_IRWXU
#define		S_IRWXU		00700
#endif  S_IRWXU
#ifndef S_IRWXG
#define		S_IRWXG		00070
#endif  S_IRWXG
#ifndef S_IRWXO
#define		S_IRWXO		00007
#endif  S_IRWXO

#ifndef TIOCHPCL
#define		TIOCHPCL	(('t' << 8) | 2)
#endif  TIOCHPCL
#ifndef TIOCGETP
#define		TIOCGETP	(('t' << 8) | 8)
#endif  TIOCGETP
#ifndef TIOCSETP
#define		TIOCSETP	(('t' << 8) | 9)
#endif  TIOCSETP
#ifndef TIOCSETN
#define		TIOCSETN	(('t' << 8) | 10)
#endif  TIOCSETN
#ifndef TIOCEXCL
#define		TIOCEXCL	(('t' << 8) | 13)
#endif  TIOCEXCL
#ifndef TIOCNXCL
#define		TIOCNXCL	(('t' << 8) | 14)
#endif  TIOCNXCL
#ifndef TIOCFLUSH
#define		TIOCFLUSH	(('t' << 8) | 16)
#endif  TIOCFLUSH
#ifndef TIOCSETC
#define		TIOCSETC	(('t' << 8) | 17)
#endif  TIOCSETC
#ifndef TIOCGETC
#define		TIOCGETC	(('t' << 8) | 18)
#endif  TIOCGETC
#ifndef FIORDCHK
#define		FIORDCHK	(('f' << 8) | 3)
#endif  FIORDCHK
#ifndef PKEYSIG
#define		PKEYSIG		(('p' << 8) | 9)
#endif  PKEYSIG

#ifndef XCLUDE
#define		XCLUDE		0100000
#endif  XCLUDE
#ifndef NCC
#define		NCC		8
#endif  NCC
#ifndef VCEOF
#define		VCEOF		NCC
#endif  VCEOF
#ifndef VCEOL
#define		VCEOL		(NCC + 1)
#endif  VCEOL

#ifndef minor()
#define	minor(x)	(short)((x) & 0377)
#endif  minor()
