/* version.h */

/*
 * This file contains the message displayed when the window handler is
 * started.
 */

/* 1987-09-17, Peter Andersson, Diab Data AB */

#if SCA || MODO
#ifdef SCA
#define		SIGNON		"D-WindowC Ver. 1.2 (SCA)\n"
#else
#define		SIGNON		"D-WindowC Ver. 1.3 (MODO)\n"
#else
#define		SIGNON		"D-WindowC Ver. 1.2\n"
#endif
#define		SIGNONLEN	(sizeof(SIGNON) - 1)
