	# wrdcpy_ns32.s
	#
	# 1986-04-10, Peter Andersson, Dataindustrier DIAB AB
	#

	#
	# This function copies the specified number of bytes from the
	# specified source area to the specified destination area.
	# It is supposed that the specified size is even.
	# This function is refered from a C program as:
	#
	#	m_wrdcpy(srcp, dstp, size)
	#	word	*srcp;
	#	word	*dstp;
	#	long	size;
	#
	# 'srcp' is a pointer to the start of the source area, 'dstp' is a
	# pointer to the start of the destination area, and 'size' is the
	# number of bytes to copy.
	#
	#

	.text
	.globl	_m_wrdcpy

_m_wrdcpy:
	movd	4(sp), r1	# r1 = srcp
	movd	8(sp), r2	# r2 = dstp
	movd	12(sp), r0	# r0 = size

	ashd	$-1, r0		# divide by 2
	movsw			# do the block move

	ret	0
