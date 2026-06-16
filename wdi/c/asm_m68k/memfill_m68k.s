	|
	| memfill_m68k.s
	|
	| This function fills a continous block of words with a value.
	| This function is refered from a C program as:
	|
	|	v_memfill(wp, size, val, mask)
	|	word	*wp;
	|	long	size;
	|	word	val;
	|	word	mask;
	|
	| 'wp' is a pointer to the start of the memory block, 'size' is the
	| number of words to fill, 'val' is the value to fill the block with,
	| and 'mask' indicates which bitplanes that shall be filled.
	|
	| 1986-01-29, Peter Andersson, Dataindustrier DIAB AB
	|

STKUSE = 8				| Stack use

	.text
	.globl	_v_memfill

_v_memfill:
	tstb	-STKUSE-132(sp)
	movl	4(sp), a0
	movl	8(sp), d0
	movw	14(sp), d1
	swap	d1			| Put value in MS word
	movw	14(sp), d1		| Put value in LS word
	movl	d2, -(sp)		| Save d2
	asrl	#1, d0			| Divide size by two
	movw	22(sp), d2
	swap	d2			| Put mask in MS word
	movw	22(sp), d2		| Put mask in LS word
	notl	d2
	jne	NOTALL			| Not all bitplanes

	jra	LOOPEND
LOOP:
	movl	#32767, d2
	cmpl	d0, d2
	jle	LOOP1
	movl	d0, d2
LOOP1:
	subl	d2, d0
	subql	#1, d2
INLOOP:
	movl	d1, (a0)+
	dbf	d2, INLOOP
LOOPEND:
	tstl	d0
	jgt	LOOP
	movl	(sp)+, d2		| Restore d2
	btst	#0, 11(sp)		| Write one more word if
	jeq	EVEN			| the size was odd.
	movw	d1, (a0)
EVEN:
	rts

NOTALL:
	movl	d3, -(sp)		| Save d3
	notl	d2
	andl	d2, d1			| Mask the word to write
	notl	d2			| Inverted 'mask' in d2
	jra	NLOOPEND
NLOOP:
	movl	#32767, d3
	cmpl	d0, d3
	jle	NLOOP1
	movl	d0, d3
NLOOP1:
	subl	d3, d0
	subql	#1, d3
NINLOOP:
	andl	d2, (a0)
	orl	d1, (a0)+
	dbf	d3, NINLOOP
NLOOPEND:
	tstl	d0
	jgt	NLOOP
	btst	#0, 19(sp)		| Write one more word if the
	jeq	NEVEN			| size was odd.
	andw	d2, (a0)
	orw	d1, (a0)
NEVEN:
	movl	(sp)+, d3		| Restore d3
	movl	(sp)+, d2		| Restore d2
	rts
