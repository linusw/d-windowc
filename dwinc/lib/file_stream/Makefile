#
# Makefile to administrate the part of the D-WindowC library containing
# routines to access the window handler through file pointers.
#

I = ../../include/dwinc

FILES =	Makefile \
	$(CSRC)

CSRC =	fwopen.c \
	fwinon.c \
	fwinoff.c \
	fwincreat.c \
	fwinalter.c \
	fwinlevel.c \
	fwinstat.c \
	fwinhead.c \
	fwinicon.c \
	fwinrmic.c \
	fwinrm1ic.c \
	fwinflgs.c \
	fwinmpnt.c \
	fwintest.c \
	fwincnt.c \
	fwinchbg.c \
	fwinccmt.c \
	fwincfmt.c \
	fwinrstor.c \
	fwinwpal.c \
	fwinrpal.c \
	fwinksig.c \
	fwinhtst.c \
	fwinelog.c \
	fwindlog.c \
	fwinszrel.c \
	fwinfnkey.c

TARGET = ../lib/obj.$(MACHINE)/libdwinc.a

CFLAGS = $(ECFLAGS) -O -I$I

CC = $(CCOMP)
AR = $(ARCHIVE)
ARFLAGS = r
PRINT = print
TOUCH = touch
RM = rm -f
CKASCII = ../../../ckascii/ckascii


#
# Compile the library.
#
.PRECIOUS: $(TARGET)

lib:	$(TARGET)(fwopen.o) \
	$(TARGET)(fwinon.o) \
	$(TARGET)(fwinoff.o) \
	$(TARGET)(fwincreat.o) \
	$(TARGET)(fwinalter.o) \
	$(TARGET)(fwinlevel.o) \
	$(TARGET)(fwinstat.o) \
	$(TARGET)(fwinhead.o) \
	$(TARGET)(fwinicon.o) \
	$(TARGET)(fwinrmic.o) \
	$(TARGET)(fwinrm1ic.o) \
	$(TARGET)(fwinflgs.o) \
	$(TARGET)(fwinmpnt.o) \
	$(TARGET)(fwintest.o) \
	$(TARGET)(fwincnt.o) \
	$(TARGET)(fwinchbg.o) \
	$(TARGET)(fwinccmt.o) \
	$(TARGET)(fwincfmt.o) \
	$(TARGET)(fwinrstor.o) \
	$(TARGET)(fwinwpal.o) \
	$(TARGET)(fwinrpal.o) \
	$(TARGET)(fwinksig.o) \
	$(TARGET)(fwinhtst.o) \
	$(TARGET)(fwinelog.o) \
	$(TARGET)(fwindlog.o) \
	$(TARGET)(fwinszrel.o) \
	$(TARGET)(fwinfnkey.o)

.DEFAULT:
	@echo "\"$<\" is missing."

#
# Change built in rules.
#
.c.a:
	$(CC) -c $(CFLAGS) $*.c
	$(AR) $(ARFLAGS) $@ $%
	$(RM) $%

$(TARGET)(fwopen.o):	fwopen.c \
			$I/dwinc.h

$(TARGET)(fwinon.o):	fwinon.c

$(TARGET)(fwinoff.o):	fwinoff.c

$(TARGET)(fwincreat.o):	fwincreat.c \
			$I/dwinc.h

$(TARGET)(fwinalter.o):	fwinalter.c \
			$I/dwinc.h

$(TARGET)(fwinlevel.o):	fwinlevel.c

$(TARGET)(fwinstat.o):	fwinstat.c \
			$I/dwinc.h

$(TARGET)(fwinhead.o):	fwinhead.c \
			$I/dwinc.h

$(TARGET)(fwinicon.o):	fwinicon.c \
			$I/dwinc.h

$(TARGET)(fwinrmic.o):	fwinrmic.c

$(TARGET)(fwinrm1ic.o):	fwinrm1ic.c

$(TARGET)(fwinflgs.o):	fwinflgs.c \
			$I/dwinc.h

$(TARGET)(fwinmpnt.o):	fwinmpnt.c \
			$I/dwinc.h

$(TARGET)(fwintest.o):	fwintest.c

$(TARGET)(fwincnt.o):	fwincnt.c \
			$I/dwinc.h

$(TARGET)(fwinchbg.o):	fwinchbg.c \
			$I/dwinc.h

$(TARGET)(fwinccmt.o):	fwinccmt.c \
			$I/dwinc.h

$(TARGET)(fwincfmt.o):	fwincfmt.c \
			$I/dwinc.h

$(TARGET)(fwinrstor.o):	fwinrstor.c \
			$I/dwinc.h

$(TARGET)(fwinwpal.o):	fwinwpal.c

$(TARGET)(fwinrpal.o):	fwinrpal.c

$(TARGET)(fwinksig.o):	fwinksig.c

$(TARGET)(fwinhtst.o):	fwinhtst.c

$(TARGET)(fwinelog.o):	fwinelog.c

$(TARGET)(fwindlog.o):	fwindlog.c

$(TARGET)(fwinszrel.o):	fwinszrel.c \
			$I/dwinc.h

$(TARGET)(fwinfnkey.o):	fwinfnkey.c \
			$I/dwinc.h

#
# Print all recently changed files.
#
print: $(FILES)
	$(PRINT) $?
	$(TOUCH) $@

#
# Remove the 'print' file.
#
pclean:
	$(RM) print

#
# Check that all files are present.
#
ckfiles: $(FILES)
	@echo "The \"`pwd`\" directory checked."

#
# Check ASCII files.
#
ascii:
	@$(CKASCII) $(FILES)
