#
# Makefile to administrate the Control part of the TVDI searchable library.
#

Z = ../../..
I = $Z/include/vmehr1
H = $Z/h
L = $Z/lib

FILES =	Makefile \
	$(CSRC)

CSRC =	init.c \
	mpnt.c \
	mpenble.c \
	mpdisble.c \
	drawsetup.c \
	defsgen.c \
	freesgen.c \
	mousehand.c

TARGET = $L/obj.$(MACHINE)/libtvdi.a

DFLAGS =
CFLAGS = $(ECFLAGS) -O -I$I -I$Z $(DFLAGS)
ARFLAGS = r

CC = $(CCOMP)
AR = $(ARCHIVE)
PRINT = print
TOUCH = touch
RM = rm -f
CKASCII = ../../../../ckascii/ckascii


#
# Compile the Control part of the TVDI library.
#
.PRECIOUS: $(TARGET)

lib:	$(TARGET)(init.o) \
	$(TARGET)(mpnt.o) \
	$(TARGET)(mpenble.o) \
	$(TARGET)(mpdisble.o) \
	$(TARGET)(drawsetup.o) \
	$(TARGET)(defsgen.o) \
	$(TARGET)(freesgen.o) \
	$(TARGET)(mousehand.o)

#
# Change built in rules.
#
.c.a:
	$(CC) -c $(CFLAGS) $*.c
	$(AR) $(ARFLAGS) $@ $%
	$(RM) $%

$(TARGET)(init.o):	init.c \
			$I/tvdi.h \
			$H/acrtc.h \
			$H/defs.h \
			$H/types.h \
			$H/globals.h

$(TARGET)(mpnt.o):	mpnt.c \
			$I/tvdi.h \
			$H/acrtc.h \
			$H/config.h \
			$H/defs.h \
			$H/types.h \
			$H/globals.h

$(TARGET)(mpenble.o):	mpenble.c \
			$I/tvdi.h \
			$H/defs.h \
			$H/types.h \
			$H/globals.h

$(TARGET)(mpdisble.o):	mpdisble.c \
			$I/tvdi.h \
			$H/defs.h \
			$H/types.h \
			$H/globals.h

$(TARGET)(drawsetup.o):	drawsetup.c \
			$I/tvdi.h \
			$H/defs.h \
			$H/types.h \
			$H/globals.h

$(TARGET)(defsgen.o):	defsgen.c \
			$I/tvdi.h \
			$H/defs.h \
			$H/types.h \
			$H/globals.h

$(TARGET)(freesgen.o):	freesgen.c \
			$I/tvdi.h \
			$H/defs.h \
			$H/types.h \
			$H/globals.h

$(TARGET)(mousehand.o):	mousehand.c \
			$I/tvdi.h \
			$H/defs.h \
			$H/types.h \
			$H/globals.h

.DEFAULT:
	@echo "\"$<\" is missing."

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
