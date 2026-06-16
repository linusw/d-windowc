	# memcp_ns32.s
	#
	# 1986-02-07, Peter Andersson, Dataindustrier DIAB AB
	#

	#
	# This function copies the specified number of words (2 bytes) from
	# the specified source area to the specified destination area.
	# This function is refered from a C program as:
	#
	#	v_cpinc(srcp, dstp, size)
	#	word	*srcp;
	#	word	*dstp;
	#	long	size;
	#
	# 'srcp' is a pointer to the start of the source area, 'dstp' is a
	# pointer to the start of the destination area, and 'size' is the
	# number of words to copy.
	#
	#

	.text
	.globl	_v_cpinc

_v_cpinc:
	movd	4(sp), r1	# r1 = srcp
	movd	8(sp), r2	# r2 = dstp
	movd	12(sp), r0	# r0 = size

	movsw			# do the block move

	ret	0



	#
	# This function copies the specified number of words (2 bytes) from
	# the specified source area to the specified destination area.
	# This function is refered from a C program as:
	#
	#	v_cpdec(srcp, dstp, size)
	#	word	*srcp;
	#	word	*dstp;
	#	long	size;
	#
	# 'srcp' is a pointer beyond the source area, 'dstp' is a pointer
	# beyond the destination area, and 'size' is the number of words
	# to copy.
	#
	#

	.text
	.globl	_v_cpdec

_v_cpdec:
	movd	4(sp), r1	# r1 = srcp
	movd	8(sp), r2	# r2 = dstp
	movd	12(sp), r0	# r0 = size

	movsw	b		# do the block move

	ret	0
