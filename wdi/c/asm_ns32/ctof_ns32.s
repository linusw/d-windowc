	#
	# ctof_ns32.s
	#
	# This function is used to copy a block from the virtual bitmap in
	# the CPU memory to the frame buffer. It is supposed that the
	# ACRTC already has been set up for DMA write.
	# This function is refered from a C program as:
	#
	#	v_ctof(wp, wrdprow, rows, wordw, cmdreg)
	#	word	*wp;
	#	int	wrdprow;
	#	int	rows;
	#	int	wordw;
	#	word	*cmdreg;
	#
	# 'wp' is a pointer to the starting point in the lowest pixel line to
	# copy, 'wrdprow' is the number of words per pixel line minus one to
	# copy, 'rows' is the number of pixel lines minus one to copy, 'wordw'
	# is the width in unit of words of one whole pixel line in the virtual
	# bitmap, and 'cmdreg' is a pointer to the command register of the
	# ACRTC.
	#
	# 1986-03-07, Peter Andersson, Dataindustrier DIAB AB
	#

	.globl	_v_ctof
	.text
_v_ctof:
	enter	[r4,r5,r6,r7], 0
	movd	8(fp), r1		# r1 = wp
	addr	1(16(fp)), r6		# r6 = rows
	movd	20(fp), r5		# r5 = wordw

	movd	r1, r7			# save start of in pixel row in r2
	addd	r5, r5			# multiply 'wordw' by 2

LOOP1:
	movd	24(fp),r2		# cmdreg adr (destination).
	addr	9(12(fp)),r0		# number of words.
	movqd	-8,r4
	andd	r0,r4			# r4 = number of 8 word groups.
	xord	r4,r0			# r0 = resudial number of words.
	br	LOOP2e
LOOP2:
	movmw	r1,r2,8			# move an 8 word block.
	addr	16(r1),r1		# increment source address.
LOOP2e:
	acbd	-8,r4,LOOP2

	movsw				# move resudial part.

	subd	r5, r7			# compute start of the above pixel row
	movd	r7, r1
	acbd	-1, r6, LOOP1		# jump until completed

	exit	[r4,r5,r6,r7]
	ret	0
