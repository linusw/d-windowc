	#
	# ftoc_ns32.s
	#
	# This function is used to copy a block from the frame buffer to the
	# virtual bitmap in the CPU memory. It is supposed that the ACRTC
	# already has been set up for DMA read.
	# This function is refered from a C program as:
	#
	#	v_ftoc(wp, wrdprow, rows, wordw, dmardp)
	#	word	*wp;
	#	int	wrdprow;
	#	int	rows;
	#	int	wordw;
	#	word	*dmardp;
	#
	# 'wp' is a pointer to the starting point in the lowest pixel line to
	# copy, 'wrdprow' is the number of words per pixel line minus one to
	# copy, 'rows' is the number of pixel lines minus one to copy, 'wordw'
	# is the width in unit of words of one whole pixel line in the virtual
	# bitmap, and 'dmardp' is a pointer to the DMA read port on the graphic
	# card.
	#
	# 1986-05-28, Peter Andersson, Dataindustrier DIAB AB
	#

	.globl	_v_ftoc
	.text
_v_ftoc:
	enter	[r4,r5,r6,r7], 0
	addr	1(16(fp)), r6		# r6 = rows
	movd	20(fp), r5		# r5 = wordw
	movd	8(fp), r2		# r2 = wp

	movd	r2, r7			# save start of in pixel row in r7
	addd	r5, r5			# multiply 'wordw' by 2

LOOP1:
	movd	24(fp),r1		# restore source pointer.
	cmpw	0(r2), r2[r4:w]		# page in pages
	addr	9(12(fp)),r0		# number of words/row
	movqd	-8,r4
	andd	r0,r4			# r4 = number of 8 word blocks.
	xord	r4,r0			# r0 = 3lsb of count.
	br	LOOP2e
LOOP2:
	movmw	r1,r2,8			# move one block of 8 words.
	addr	16(r2),r2
LOOP2e:
	acbd	-8,r4,LOOP2

	movsw				# move any resudial words.

	subd	r5, r7			# compute start of the above pixel row
	movd	r7, r2
	acbd	-1, r6, LOOP1		# jump until completed

	exit	[r4,r5,r6,r7]
	ret	0
