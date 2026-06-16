#
# Makefile to administrate the part of the D-WindowC library containing the
# window handler requests.
#

I = ../../include/dwinc

FILES =	Makefile \
	$(CSRC)

CSRC =	winon.c \
	winoff.c \
	wincreat.c \
	winalter.c \
	winlevel.c \
	winstat.c \
	winhead.c \
	winicon.c \
	winrmic.c \
	winrm1ic.c \
	winflgs.c \
	winmpnt.c \
	wintest.c \
	wincnt.c \
	winchbg.c \
	winccmt.c \
	wincfmt.c \
	winrstor.c \
	winwpal.c \
	winrpal.c \
	winksig.c \
	winhtst.c \
	winelog.c \
	windlog.c \
	winszrel.c \
	winfnkey.c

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

lib:	$(TARGET)(winon.o) \
	$(TARGET)(winoff.o) \
	$(TARGET)(wincreat.o) \
	$(TARGET)(winalter.o) \
	$(TARGET)(winlevel.o) \
	$(TARGET)(winstat.o) \
	$(TARGET)(winhead.o) \
	$(TARGET)(winicon.o) \
	$(TARGET)(winrmic.o) \
	$(TARGET)(winrm1ic.o) \
	$(TARGET)(winflgs.o) \
	$(TARGET)(winmpnt.o) \
	$(TARGET)(wintest.o) \
	$(TARGET)(wincnt.o) \
	$(TARGET)(winchbg.o) \
	$(TARGET)(winccmt.o) \
	$(TARGET)(wincfmt.o) \
	$(TARGET)(winrstor.o) \
	$(TARGET)(winwpal.o) \
	$(TARGET)(winrpal.o) \
	$(TARGET)(winksig.o) \
	$(TARGET)(winhtst.o) \
	$(TARGET)(winelog.o) \
	$(TARGET)(windlog.o) \
	$(TARGET)(winszrel.o) \
	$(TARGET)(winfnkey.o)

.DEFAULT:
	@echo "\"$<\" is missing."

#
# Change built in rules.
#
.c.a:
	$(CC) -c $(CFLAGS) $*.c
	$(AR) $(ARFLAGS) $@ $%
	$(RM) $%

$(TARGET)(winon.o):	winon.c \
			$I/dwincmac.h

$(TARGET)(winoff.o):	winoff.c \
			$I/dwincmac.h

$(TARGET)(wincreat.o):	wincreat.c \
			$I/dwinc.h \
			$I/dwincmac.h

$(TARGET)(winalter.o):	winalter.c \
			$I/dwinc.h \
			$I/dwincmac.h

$(TARGET)(winlevel.o):	winlevel.c \
			$I/dwincmac.h

$(TARGET)(winstat.o):	winstat.c \
			$I/dwinc.h \
			$I/dwincmac.h

$(TARGET)(winhead.o):	winhead.c \
			$I/dwinc.h \
			$I/dwincmac.h

$(TARGET)(winicon.o):	winicon.c \
			$I/dwinc.h \
			$I/dwincmac.h

$(TARGET)(winrmic.o):	winrmic.c \
			$I/dwincmac.h

$(TARGET)(winrm1ic.o):	winrm1ic.c \
			$I/dwincmac.h

$(TARGET)(winflgs.o):	winflgs.c \
			$I/dwinc.h \
			$I/dwincmac.h

$(TARGET)(winmpnt.o):	winmpnt.c \
			$I/dwinc.h \
			$I/dwincmac.h

$(TARGET)(wintest.o):	wintest.c \
			$I/dwincmac.h

$(TARGET)(wincnt.o):	wincnt.c \
			$I/dwinc.h \
			$I/dwincmac.h

$(TARGET)(winchbg.o):	winchbg.c \
			$I/dwinc.h \
			$I/dwincmac.h

$(TARGET)(winccmt.o):	winccmt.c \
			$I/dwinc.h \
			$I/dwincmac.h

$(TARGET)(wincfmt.o):	wincfmt.c \
			$I/dwinc.h \
			$I/dwincmac.h

$(TARGET)(winrstor.o):	winrstor.c \
			$I/dwincmac.h

$(TARGET)(winwpal.o):	winwpal.c \
			$I/dwincmac.h

$(TARGET)(winrpal.o):	winrpal.c \
			$I/dwincmac.h

$(TARGET)(winksig.o):	winksig.c \
			$I/dwincmac.h

$(TARGET)(winhtst.o):	winhtst.c \
			$I/dwincmac.h

$(TARGET)(winelog.o):	winelog.c \
			$I/dwincmac.h

$(TARGET)(windlog.o):	windlog.c \
			$I/dwincmac.h

$(TARGET)(winszrel.o):	winszrel.c \
			$I/dwinc.h \
			$I/dwincmac.h

$(TARGET)(winfnkey.o):	winfnkey.c \
			$I/dwinc.h \
			$I/dwincmac.h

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
