/* dnixmacros.h */

/*
 * This file contains macros which are shorthands for the dnix() system call.
 */

/* 1985-10-14, Peter Andersson, Dataindustrier DIAB AB */



/*
 * Mount handler.
 * name = name of directory to mount on (full pathname without a leading '/').
 * len = length of 'name'.
 */
#define	MOUNT(name, len)	dnix(F_MOUNT, RDIRLU, name, len, 0, 0, 0, 0)

/*
 * Terminate a request.
 * rn = request number of request to terminate.
 * par1 = returned parameter to process making the request.
 * par2 = parameter to kernel.
 */
#define	TERMREQ(rn, par1, par2)		dnix(F_TERMIN, rn, par1, par2)

/*
 * Read from user buffer (type 1 request).
 * rn = request number.
 * bp = buffer to read into.
 * bc = number of bytes to read.
 * offs = offset from start of the user's buffer.
 */
#define	RDUBUF1(rn, bp, bc, offs)	dnix(F_UREAD, rn, bp, bc, offs, 0, 0, 0)

/*
 * Read from user buffer with nowait (type 2 request). Otherwise as above.
 */
#define	RDUBUF2(rn, bp, bc, offs)	dnix(F_T2URD, rn, bp, bc, offs)

/*
 * Write to user buffer (type 1 request).
 * rn = request number.
 * bp = pointer to buffer to write from.
 * bc = number of bytes to write.
 * offs = offset from start of the user's buffer.
 */
#define	WRUBUF1(rn, bp, bc, offs)	dnix(F_UWRITE, rn, bp, bc, offs, 0, 0, 0)

/*
 * Write to user buffer with nowait (type 2 request). Otherwise as above.
 */
#define	WRUBUF2(rn, bp, bc, offs)	dnix(F_T2UWR, rn, bp, bc, offs)

/*
 * Macro to read handler information in request.
 * rn = request number.
 * bp = pointer to appropriate structure.
 */
#define	RDHNDINF(rn, bp)	dnix(F_RDREQ, rn, bp, 0, sizeof(struct hireq))

/*
 * Macro to write handler information to request.
 * rn = request number.
 * bp = pointer to appropriate structure.
 */
#define	WRHNDINF(rn, bp)	dnix(F_WHREQ, rn, bp, sizeof(struct hireq))

/*
 * Macro to reread request and handler information from request.
 * rn = request number.
 * bp = pointer to appropriate structure.
 */
#define	RERDRHI(rn, bp)		dnix(F_RDREQ, rn, bp, sizeof(struct ireq), sizeof(struct hireq))

/*
 * Macro used to do an I/O control write.
 * fd = file descriptor.
 * code = I/O control code.
 * bp = pointer to data.
 * bc = size of data.
 */
#define	IOCTLW(fd, code, bp, bc)	dnix(F_IOCW, fd, bp, bc, code, 0, 0, 0)

/*
 * Macro to get the process group id. (as the returned value) for the open
 * request whose request number is given.
 * Note that this must be done before the open request is terminated.
 * rn = request number.
 */
#define	GETPGID(rn)	dnix(F_GROI, rn, 0)

/*
 * Send a signal to a whole process group.
 * pgid = negative process group id.
 * sig = signal.
 */
#define	SIGPGRP(pgid, sig)	kill(pgid, sig)
