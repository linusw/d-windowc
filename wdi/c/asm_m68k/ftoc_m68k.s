	|
	| ftoc_m68k.s
	|
	| This function is used to copy a block from the frame buffer to the
	| virtual bitmap in the CPU memory. It is supposed that the ACRTC
	| already has been set up for DMA read.
	| This function is refered from a C program as:
	|
	|	v_ftoc(wp, wrdprow, rows, wordw, dmardp)
	|	word	*wp;
	|	int	wrdprow;
	|	int	rows;
	|	int	wordw;
	|	word	*dmardp;
	|
	| 'wp' is a pointer to the starting point in the lowest pixel line to
	| copy, 'wrdprow' is the number of words per pixel line minus one to
	| copy, 'rows' is the number of pixel lines minus one to copy, 'wordw'
	| is the width in unit of words of one whole pixel line in the virtual
	| bitmap, and 'dmardp' is a pointer to the DMA read port on the
	| graphic card.
	|
	| 1986-05-28, Peter Andersson, Dataindustrier DIAB AB
	|

STKUSE = 12				| Stack usage

	.text
	.globl	_v_ftoc
_v_ftoc:
	tstb	-STKUSE-132(sp)
	movl	d2, -(sp)
	movl	d3, -(sp)
	movl	a3, -(sp)
	movl	STKUSE+4(sp), a0	| a0 = wp
	movl	STKUSE+8(sp), d0	| d0 = wrdprow
	movl	STKUSE+12(sp), d1	| d1 = rows
	movl	STKUSE+16(sp), d2	| d2 = wordw
	movl	STKUSE+20(sp), a1	| a1 = dmardp

	movl	a0, a3
ROWLOOP:
	movl	d0, d3
COLLOOP:
	movw	(a1), (a0)+
	dbf	d3, COLLOOP

	subl	d2, a3
	subl	d2, a3
	movl	a3, a0
	dbf	d1, ROWLOOP

	movl	(sp)+, a3		| Restore a3
	movl	(sp)+, d3		| Restore d3
	movl	(sp)+, d2		| Restore d2

	rts
