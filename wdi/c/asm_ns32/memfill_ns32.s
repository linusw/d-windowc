	#
	# memfill_ns32.s
	#
	# This function fills a continous block of words with a value.
	# This function is refered from a C program as:
	#
	#	v_memfill(wp, size, val)
	#	word	*wp;
	#	long	size;
	#	word	val;
	#
	# 'wp' is a pointer to the start of the memory block, 'size' is the
	# number of words to fill, and 'val' is the value to fill the block
	# with.
	#
	# 1986-01-29, Peter Andersson, Dataindustrier DIAB AB
	#

	.text
	.globl	_v_memfill

_v_memfill:
	enter	[r6,r7], 0
	movd	8(fp), r2		# r2 = wp
	movd	12(fp), r6		# r6 = size
	movw	16(fp), r7		# r7 = val

	cmpqd	0, r6
	bge	NOFILL			# nothing to fill
	tbitd	$1, r2
	bfc	NOTODD			# we start on a double address
	movw	r7, 0(r2)		# fill the word address first
	addqd	2, r2
	addqd	-1, r6
NOTODD:
	movd	r6, r0
	ashd	$-1, r0			# number of doubles to fill
	cmpqd	0, r0
	bge	NOBMOV			# no doubles to fill
	movd	r2, r1
	movw	r7, 0(r2)		# fill the first double
	movw	r7, 2(r2)
	addqd	4, r2
	addqd	-1, r0
	movsd				# fill using a block move
NOBMOV:
	andd	$1, r6
	cmpqd	0, r6
	beq	NOWLEFT			# no word left to fill
	movw	r7, 0(r2)		# fill the last word
NOWLEFT:
NOFILL:
	exit	[r6,r7]
	ret	0
