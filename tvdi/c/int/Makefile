#
# Makefile to administrate the internal part of the TVDI searchable library.
#

Z = ../..
I = $Z/include/vmehr1
H = $Z/h
L = $Z/lib

FILES =	Makefile \
	$(CSRC)

CSRC =	wptnram.c \
	drwfix.c \
	mponoff.c \
	curhand.c \
	trcol.c \
	afrct.c \
	fixcols.c

TARGET = $L/obj.$(MACHINE)/libtvdi.a

CFLAGS = $(ECFLAGS) -O -I$I -I$Z $(DFLAGS)
ARFLAGS = r

CC = $(CCOMP)
AR = $(ARCHIVE)
PRINT = print
TOUCH = touch
RM = rm -f
CKASCII = ../../../ckascii/ckascii


#
# Compile the internal part of the TVDI library.
#
.PRECIOUS: $(TARGET)

lib:	$(TARGET)(drwfix.o) \
	$(TARGET)(mponoff.o) \
	$(TARGET)(wptnram.o) \
	$(TARGET)(curhand.o) \
	$(TARGET)(trcol.o) \
	$(TARGET)(afrct.o) \
	$(TARGET)(fixcols.o)

.DEFAULT:
	@echo "\"$<\" is missing."

#
# Change built in rules.
#
.c.a:
	$(CC) -c $(CFLAGS) $*.c
	$(AR) $(ARFLAGS) $@ $%
	$(RM) $%

$(TARGET)(wptnram.o):	wptnram.c \
			$I/tvdi.h \
			$H/acrtc.h \
			$H/config.h \
			$H/defs.h \
			$H/types.h \
			$H/globals.h

$(TARGET)(drwfix.o):	drwfix.c \
			$I/tvdi.h \
			$H/acrtc.h \
			$H/config.h \
			$H/defs.h \
			$H/types.h \
			$H/globals.h

$(TARGET)(mponoff.o):	mponoff.c \
			$I/tvdi.h \
			$H/acrtc.h \
			$H/config.h \
			$H/defs.h \
			$H/types.h \
			$H/globals.h

$(TARGET)(curhand.o):	curhand.c \
			$I/tvdi.h \
			$H/acrtc.h \
			$H/config.h \
			$H/defs.h \
			$H/types.h \
			$H/globals.h

$(TARGET)(trcol.o):	trcol.c \
			$I/tvdi.h \
			$H/defs.h \
			$H/types.h \
			$H/globals.h

$(TARGET)(afrct.o):	afrct.c \
			$I/tvdi.h \
			$H/acrtc.h \
			$H/config.h \
			$H/defs.h \
			$H/types.h \
			$H/globals.h

$(TARGET)(fixcols.o):	fixcols.c \
			$I/tvdi.h \
			$I/tvdidraw.h \
			$H/defs.h \
			$H/types.h \
			$H/globals.h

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
