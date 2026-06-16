#
# Makefile to administrate the ACE F77 library interface to the D-WindowC
# window handler.
#

I = ../../../include/dwinc

FILES =	Makefile \
	$(CSRC)

CSRC =	won_.c \
	woff_.c \
	wcreat_.c \
	walter_.c \
	wlevel_.c \
	wstat_.c \
	whead_.c \
	wicon_.c \
	wrmic_.c \
	wrm1ic_.c \
	wflgs_.c \
	wmpnt_.c \
	wtest_.c \
	wcnt_.c \
	wchbg_.c \
	wccmt_.c \
	wcfmt_.c \
	wrstor_.c \
	wwpal_.c \
	wrpal_.c \
	wksig_.c \
	whtst_.c \
	welog_.c \
	wdlog_.c \
	fdopen_.c


TARGET = ../obj.$(MACHINE)/libf77dwinc.a

CFLAGS = $(ECFLAGS) -O -I$I

CC = $(CCOMP)
AR = $(ARCHIVE)
ARFLAGS = r
PRINT = print
TOUCH = touch
RM = rm -f
CKASCII = ../../../../ckascii/ckascii


#
# Compile the library.
#
.PRECIOUS: $(TARGET)

lib:	$(TARGET)(won_.o) \
	$(TARGET)(woff_.o) \
	$(TARGET)(wcreat_.o) \
	$(TARGET)(walter_.o) \
	$(TARGET)(wlevel_.o) \
	$(TARGET)(wstat_.o) \
	$(TARGET)(whead_.o) \
	$(TARGET)(wicon_.o) \
	$(TARGET)(wrmic_.o) \
	$(TARGET)(wrm1ic_.o) \
	$(TARGET)(wflgs_.o) \
	$(TARGET)(wmpnt_.o) \
	$(TARGET)(wtest_.o) \
	$(TARGET)(wcnt_.o) \
	$(TARGET)(wchbg_.o) \
	$(TARGET)(wccmt_.o) \
	$(TARGET)(wcfmt_.o) \
	$(TARGET)(wrstor_.o) \
	$(TARGET)(wwpal_.o) \
	$(TARGET)(wrpal_.o) \
	$(TARGET)(wksig_.o) \
	$(TARGET)(whtst_.o) \
	$(TARGET)(welog_.o) \
	$(TARGET)(wdlog_.o) \
	$(TARGET)(fdopen_.o)

.DEFAULT:
	@echo "\"$<\" is missing."

#
# Change built in rules.
#
.c.a:
	$(CC) -c $(CFLAGS) $*.c
	$(AR) $(ARFLAGS) $@ $%
	$(RM) $%

$(TARGET)(won_.o):	won_.c \
			$I/dwincmac.h

$(TARGET)(woff_.o):	woff_.c \
			$I/dwincmac.h

$(TARGET)(wcreat_.o):	wcreat_.c \
			$I/dwinc.h \
			$I/dwincmac.h

$(TARGET)(walter_.o):	walter_.c \
			$I/dwinc.h \
			$I/dwincmac.h

$(TARGET)(wlevel_.o):	wlevel_.c \
			$I/dwincmac.h

$(TARGET)(wstat_.o):	wstat_.c \
			$I/dwinc.h \
			$I/dwincmac.h

$(TARGET)(whead_.o):	whead_.c \
			$I/dwinc.h \
			$I/dwincmac.h

$(TARGET)(wicon_.o):	wicon_.c \
			$I/dwinc.h \
			$I/dwincmac.h

$(TARGET)(wrmic_.o):	wrmic_.c \
			$I/dwincmac.h

$(TARGET)(wrm1ic_.o):	wrm1ic_.c \
			$I/dwincmac.h

$(TARGET)(wflgs_.o):	wflgs_.c \
			$I/dwinc.h \
			$I/dwincmac.h

$(TARGET)(wmpnt_.o):	wmpnt_.c \
			$I/dwinc.h \
			$I/dwincmac.h

$(TARGET)(wtest_.o):	wtest_.c \
			$I/dwincmac.h

$(TARGET)(wcnt_.o):	wcnt_.c \
			$I/dwinc.h \
			$I/dwincmac.h

$(TARGET)(wchbg_.o):	wchbg_.c \
			$I/dwinc.h \
			$I/dwincmac.h

$(TARGET)(wccmt_.o):	wccmt_.c \
			$I/dwinc.h \
			$I/dwincmac.h

$(TARGET)(wcfmt_.o):	wcfmt_.c \
			$I/dwinc.h \
			$I/dwincmac.h

$(TARGET)(wrstor_.o):	wrstor_.c \
			$I/dwincmac.h

$(TARGET)(wwpal_.o):	wwpal_.c \
			$I/dwincmac.h

$(TARGET)(wrpal_.o):	wrpal_.c \
			$I/dwincmac.h

$(TARGET)(wksig_.o):	wksig_.c \
			$I/dwincmac.h

$(TARGET)(whtst_.o):	whtst_.c \
			$I/dwincmac.h

$(TARGET)(welog_.o):	welog_.c \
			$I/dwincmac.h

$(TARGET)(wdlog_.o):	wdlog_.c \
			$I/dwincmac.h

$(TARGET)(fdopen_.o):	fdopen_.c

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
