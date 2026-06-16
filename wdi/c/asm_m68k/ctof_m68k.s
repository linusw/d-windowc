	|
	| ctof_m68k.s
	|
	| This function is used to copy a block from the virtual bitmap in
	| the CPU memory to the frame buffer. It is supposed that the
	| ACRTC already has been set up for DMA write.
	| This function is refered from a C program as:
	|
	|	v_ctof(wp, wrdprow, rows, wordw, cmdreg)
	|	word	*wp;
	|	int	wrdprow;
	|	int	rows;
	|	int	wordw;
	|	word	*cmdreg;
	|
	| 'wp' is a pointer to the starting point in the lowest pixel line to
	| copy, 'wrdprow' is the number of words per pixel line minus one to
	| copy, 'rows' is the number of pixel lines minus one to copy, 'wordw'
	| is the width in unit of words of one whole pixel line in the virtual
	| bitmap, and 'cmdreg' is a pointer to the command register of the
	| ACRTC.
	|
	| 1986-01-29, Peter Andersson, Dataindustrier DIAB AB
	|

STKUSE = 12				| Stack usage

	.text
	.globl	_v_ctof
_v_ctof:
	tstb	-STKUSE-132(sp)
	movl	4(sp), a0
	movl	8(sp), d0
	movl	12(sp), d1
	movl	20(sp), a1
	movl	d2, -(sp)		| Save d2
	movl	20(sp), d2
	movl	d3, -(sp)		| Save d3
	movl	a2, -(sp)		| Save a2

	movl	a0, a2
ROWLOOP:
	movl	d0, d3
COLLOOP:
	movw	(a0)+, (a1)
	dbf	d3, COLLOOP

	subl	d2, a2
	subl	d2, a2
	movl	a2, a0
	dbf	d1, ROWLOOP

	movl	(sp)+, a2		| Restore a2
	movl	(sp)+, d3		| Restore d3
	movl	(sp)+, d2		| Restore d2

	rts
