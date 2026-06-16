	| wrdcpy_m68k.s
	|
	| 1986-05-14, Peter Andersson, Dataindustrier DIAB AB
	|

	|
	| This function copies the specified number of bytes from the
	| specified source area to the specified destination area.
	| It is supposed that the specified size is even.
	| This function is refered from a C program as:
	|
	|	m_wrdcpy(srcp, dstp, size)
	|	word	*srcp;
	|	word	*dstp;
	|	long	size;
	|
	| 'srcp' is a pointer to the start of the source area, 'dstp' is a
	| pointer to the start of the destination area, and 'size' is the
	| number of bytes to copy.
	|
	|

	.text
	.globl	_m_wrdcpy

ISTKUSE = 0				| Stack use

_m_wrdcpy:
	tstb	-ISTKUSE-132(sp)
	movl	4(sp), a0
	movl	8(sp), a1
	movl	12(sp), d0
	asrl	#1, d0			| Divide size by two
	btst	#0, d0			| Start by copying one word if
	jeq	IEVEN			| the size is odd.
	movw	(a0)+, (a1)+
IEVEN:
	asrl	#1, d0			| Divide size by two
	jra	ILOOPEND
ILOOP:
	movl	#32767, d1
	cmpl	d0, d1
	jle	ILOOP1
	movl	d0, d1
ILOOP1:
	subl	d1, d0
	subql	#1, d1
IINLOOP:
	movl	(a0)+, (a1)+
	dbf	d1, IINLOOP
ILOOPEND:
	tstl	d0
	jgt	ILOOP
	rts
