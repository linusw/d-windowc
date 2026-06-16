	| memcp_m68k.s
	|
	| 1986-02-07, Peter Andersson, Dataindustrier DIAB AB
	|

	|
	| This function copies the specified number of words (2 bytes) from
	| the specified source area to the specified destination area.
	| This function is refered from a C program as:
	|
	|	v_cpinc(srcp, dstp, size, mask)
	|	word	*srcp;
	|	word	*dstp;
	|	long	size;
	|	word	mask;
	|
	| 'srcp' is a pointer to the start of the source area, 'dstp' is a
	| pointer to the start of the destination area, 'size' is the
	| number of words to copy, and 'mask' indicates which bits in the
	| words that shall be copied.
	|
	|

	.text
	.globl	_v_cpinc

ISTKUSE = 16				| Stack use

_v_cpinc:
	tstb	-ISTKUSE-132(sp)
	movl	4(sp), a0
	movl	8(sp), a1
	movl	12(sp), d0
	movw	18(sp), d1		| Get mask
	swap	d1			| Move mask into high word
	movw	18(sp), d1		| Move mask into low word
	notl	d1			| d1 contains inverted mask
	jne	INOTALL			| We must mask while copying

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

INOTALL:
	movl	d2, -(sp)		| Save registers
	movl	d3, -(sp)
	movl	d4, -(sp)
	movl	d5, -(sp)
	movl	d1, d2
	notl	d2			| d2 contains non-inverted mask
	btst	#0, d0
	jeq	NIEVEN			| An even number of words
	movw	(a1), d3		| Copy the odd word
	andw	d1, d3
	movw	(a0)+, d4
	andw	d2, d4
	orw	d3, d4
	movw	d4, (a1)+

NIEVEN:
	asrl	#1, d0			| Divide by 2
	jra	NILOOPEND
NILOOP:
	movl	#32767, d5
	cmpl	d0, d5
	jle	NILOOP1
	movl	d0, d5
NILOOP1:
	subl	d5, d0
	subql	#1, d5
NIINLOOP:
	movl	(a1), d3
	andl	d1, d3
	movl	(a0)+, d4
	andl	d2, d4
	orl	d3, d4
	movl	d4, (a1)+
	dbf	d5, NIINLOOP

NILOOPEND:
	tstl	d0
	jgt	NILOOP
	movl	(sp)+, d5		| Restore registers and return
	movl	(sp)+, d4
	movl	(sp)+, d3
	movl	(sp)+, d2
	rts



	|
	| This function copies the specified number of words (2 bytes) from
	| the specified source area to the specified destination area.
	| This function is refered from a C program as:
	|
	|	v_cpdec(srcp, dstp, size, mask)
	|	word	*srcp;
	|	word	*dstp;
	|	long	size;
	|	word	mask;
	|
	| 'srcp' is a pointer beyond the source area, 'dstp' is a pointer
	| beyond the destination area, 'size' is the number of words to copy,
	| and 'mask' indicates which bits in the word that shall be copied.
	|
	|

	.text
	.globl	_v_cpdec

DSTKUSE = 16				| Stack use

_v_cpdec:
	tstb	-DSTKUSE-132(sp)
	movl	4(sp), a0
	movl	8(sp), a1
	movl	12(sp), d0
	movw	18(sp), d1		| Get mask
	swap	d1			| Move mask into high word
	movw	18(sp), d1		| Move mask into low word
	notl	d1			| d1 contains inverted mask
	jne	DNOTALL			| We must mask while copying

	btst	#0, d0			| Start by copying one word if
	jeq	DEVEN			| the size is odd.
	movw	-(a0), -(a1)
DEVEN:
	asrl	#1, d0			| Divide size by two
	jra	DLOOPEND
DLOOP:
	movl	#32767, d1
	cmpl	d0, d1
	jle	DLOOP1
	movl	d0, d1
DLOOP1:
	subl	d1, d0
	subql	#1, d1
DINLOOP:
	movl	-(a0), -(a1)
	dbf	d1, DINLOOP
DLOOPEND:
	tstl	d0
	jgt	DLOOP
	rts

DNOTALL:
	movl	d2, -(sp)		| Save registers
	movl	d3, -(sp)
	movl	d4, -(sp)
	movl	d5, -(sp)
	movl	d1, d2
	notl	d2			| d2 contains non-inverted mask
	btst	#0, d0
	jeq	NDEVEN			| An even number of words
	movw	(a1), d3		| Copy the odd word
	andw	d1, d3
	movw	-(a0), d4
	andw	d2, d4
	orw	d3, d4
	movw	d4, -(a1)

NDEVEN:
	asrl	#1, d0			| Divide by 2
	jra	NDLOOPEND
NDLOOP:
	movl	#32767, d5
	cmpl	d0, d5
	jle	NDLOOP1
	movl	d0, d5
NDLOOP1:
	subl	d5, d0
	subql	#1, d5
NDINLOOP:
	movl	(a1), d3
	andl	d1, d3
	movl	-(a0), d4
	andl	d2, d4
	orl	d3, d4
	movl	d4, -(a1)
	dbf	d5, NDINLOOP

NDLOOPEND:
	tstl	d0
	jgt	NDLOOP
	movl	(sp)+, d5		| Restore registers and return
	movl	(sp)+, d4
	movl	(sp)+, d3
	movl	(sp)+, d2
	rts
