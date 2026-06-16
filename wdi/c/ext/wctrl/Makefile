#
# Makefile to administrate the Window Control part of the WDI searchable
# library.
#

Z = ../../..
I = $Z/include
H = $Z/h
L = $Z/lib

#
# This macro specifies if we are using a prototype version of the MMR library
# or not.
# If we want to use prototypes (which produces more efficient code), define
# the macro as:
#
#	IM = $Z/../mmr/include/vmehr1_proto
#
# otherwise define it as:
#
#	IM = $Z/../mmr/include/vmehr1
#
IM = $Z/../mmr/include/vmehr1_proto

DFLAGS = -DASM

FILES =	Makefile \
	$(CSRC)

CSRC =	init.c \
	wopen.c \
	nxtwn.c \
	wclose.c \
	winalter.c \
	szhint.c \
	winlevel.c \
	wstat.c \
	wflags.c \
	whead.c \
	wicon.c \
	rmicon.c \
	rm1icon.c \
	levelact.c \
	closeact.c \
	changeact.c \
	restore.c \
	bground.c \
	drawbg.c \
	mpnt.c \
	mpglbl.c \
	mpenble.c \
	mpdisble.c \
	wtol.c \
	opncnt.c \
	kbputs.c \
	drawsetup.c \
	defsgen.c \
	freesgen.c \
	gdefsgen.c \
	gfreesgen.c \
	getgsgen.c \
	mvmous.c \
	mousehand.c \
	gcptxt.c \
	dcptxt.c \
	bmstat.c \
	bmdump.c

TARGET = $L/obj.$(MACHINE)/libwdi.a

CFLAGS = $(ECFLAGS) -O -I$(IM) -I$I -I$Z $(DFLAGS)
ARFLAGS = r

CC = $(CCOMP)
AR = $(ARCHIVE)
PRINT = print
TOUCH = touch
RM = rm -f
CKASCII = ../../../../ckascii/ckascii


#
# Compile the Window Control part of the WDI library.
#
.PRECIOUS: $(TARGET)

lib:	$(TARGET)(init.o) \
	$(TARGET)(wopen.o) \
	$(TARGET)(nxtwn.o) \
	$(TARGET)(wclose.o) \
	$(TARGET)(wflags.o) \
	$(TARGET)(whead.o) \
	$(TARGET)(wicon.o) \
	$(TARGET)(rmicon.o) \
	$(TARGET)(rm1icon.o) \
	$(TARGET)(levelact.o) \
	$(TARGET)(closeact.o) \
	$(TARGET)(changeact.o) \
	$(TARGET)(restore.o) \
	$(TARGET)(bground.o) \
	$(TARGET)(drawbg.o) \
	$(TARGET)(mpnt.o) \
	$(TARGET)(mpglbl.o) \
	$(TARGET)(mpenble.o) \
	$(TARGET)(mpdisble.o) \
	$(TARGET)(wtol.o) \
	$(TARGET)(opncnt.o) \
	$(TARGET)(kbputs.o) \
	$(TARGET)(drawsetup.o) \
	$(TARGET)(defsgen.o) \
	$(TARGET)(freesgen.o) \
	$(TARGET)(gdefsgen.o) \
	$(TARGET)(gfreesgen.o) \
	$(TARGET)(getgsgen.o) \
	$(TARGET)(mvmous.o) \
	$(TARGET)(mousehand.o) \
	$(TARGET)(winalter.o) \
	$(TARGET)(szhint.o) \
	$(TARGET)(winlevel.o) \
	$(TARGET)(wstat.o) \
	$(TARGET)(gcptxt.o) \
	$(TARGET)(dcptxt.o) \
	$(TARGET)(bmstat.o) \
	$(TARGET)(bmdump.o)

#
# Change built in rules.
#
.c.a:
	$(CC) -c $(CFLAGS) $*.c
	$(AR) $(ARFLAGS) $@ $%
	$(RM) $%

$(TARGET)(init.o):	init.c \
			$I/wdi.h \
			$H/defs.h \
			$H/types.h \
			$H/globals.h

$(TARGET)(wopen.o):	wopen.c \
			$(IM)/mmr.h \
			$I/wdi.h \
			$H/acrtc.h \
			$H/defs.h \
			$H/types.h \
			$H/globals.h

$(TARGET)(nxtwn.o):	nxtwn.c \
			$I/wdi.h \
			$H/defs.h \
			$H/types.h \
			$H/globals.h

$(TARGET)(wclose.o):	wclose.c \
			$(IM)/mmr.h \
			$I/wdi.h \
			$H/defs.h \
			$H/types.h \
			$H/globals.h

$(TARGET)(wflags.o):	wflags.c \
			$(IM)/mmr.h \
			$I/wdi.h \
			$H/defs.h \
			$H/types.h \
			$H/globals.h

$(TARGET)(whead.o):	whead.c \
			$(IM)/mmr.h \
			$I/wdi.h \
			$H/defs.h \
			$H/types.h \
			$H/globals.h

$(TARGET)(wicon.o):	wicon.c \
			$(IM)/mmr.h \
			$I/wdi.h \
			$H/defs.h \
			$H/types.h \
			$H/globals.h

$(TARGET)(rmicon.o):	rmicon.c \
			$(IM)/mmr.h \
			$I/wdi.h \
			$H/defs.h \
			$H/types.h \
			$H/globals.h

$(TARGET)(rm1icon.o):	rm1icon.c \
			$(IM)/mmr.h \
			$I/wdi.h \
			$H/defs.h \
			$H/types.h \
			$H/globals.h

$(TARGET)(levelact.o):	levelact.c \
			$(IM)/mmr.h \
			$I/wdi.h \
			$H/defs.h \
			$H/types.h

$(TARGET)(closeact.o):	closeact.c \
			$(IM)/mmr.h \
			$I/wdi.h \
			$H/defs.h \
			$H/types.h

$(TARGET)(changeact.o):	changeact.c \
			$(IM)/mmr.h \
			$I/wdi.h \
			$H/defs.h \
			$H/types.h

$(TARGET)(restore.o):	restore.c \
			$(IM)/mmr.h \
			$I/wdi.h \
			$H/defs.h \
			$H/types.h \
			$H/globals.h

$(TARGET)(bground.o):	bground.c \
			$I/wdi.h \
			$H/defs.h \
			$H/types.h \
			$H/globals.h

$(TARGET)(drawbg.o):	drawbg.c \
			$I/wdi.h \
			$H/defs.h \
			$H/types.h \
			$H/globals.h

$(TARGET)(mpnt.o):	mpnt.c \
			$(IM)/mmr.h \
			$I/wdi.h \
			$H/acrtc.h \
			$H/config.h \
			$H/defs.h \
			$H/types.h \
			$H/globals.h

$(TARGET)(mpglbl.o):	mpglbl.c \
			$(IM)/mmr.h \
			$I/wdi.h \
			$H/defs.h \
			$H/types.h \
			$H/globals.h

$(TARGET)(mpenble.o):	mpenble.c \
			$I/wdi.h \
			$H/defs.h \
			$H/types.h \
			$H/globals.h

$(TARGET)(mpdisble.o):	mpdisble.c \
			$I/wdi.h \
			$H/defs.h \
			$H/types.h \
			$H/globals.h

$(TARGET)(wtol.o):	wtol.c \
			$I/wdi.h \
			$H/defs.h \
			$H/types.h \
			$H/globals.h

$(TARGET)(opncnt.o):	opncnt.c \
			$I/wdi.h \
			$H/defs.h \
			$H/types.h \
			$H/globals.h

$(TARGET)(kbputs.o):	kbputs.c \
			$(IM)/mmr.h \
			$I/wdi.h \
			$H/defs.h \
			$H/types.h \
			$H/globals.h

$(TARGET)(drawsetup.o):	drawsetup.c \
			$(IM)/mmr.h \
			$I/wdi.h \
			$H/defs.h \
			$H/types.h \
			$H/globals.h

$(TARGET)(defsgen.o):	defsgen.c \
			$(IM)/mmr.h \
			$I/wdi.h \
			$H/defs.h \
			$H/types.h \
			$H/globals.h

$(TARGET)(freesgen.o):	freesgen.c \
			$(IM)/mmr.h \
			$I/wdi.h \
			$H/defs.h \
			$H/types.h \
			$H/globals.h

$(TARGET)(gdefsgen.o):	gdefsgen.c \
			$(IM)/mmr.h \
			$I/wdi.h \
			$H/defs.h

$(TARGET)(gfreesgen.o):	gfreesgen.c \
			$(IM)/mmr.h \
			$I/wdi.h \
			$H/defs.h

$(TARGET)(getgsgen.o):	getgsgen.c \
			$(IM)/mmr.h \
			$I/wdi.h \
			$H/defs.h

$(TARGET)(winalter.o):	winalter.c \
			$(IM)/mmr.h \
			$I/wdi.h \
			$H/defs.h \
			$H/types.h \
			$H/globals.h

$(TARGET)(szhint.o):	szhint.c \
			$(IM)/mmr.h \
			$I/wdi.h \
			$H/defs.h \
			$H/types.h

$(TARGET)(winlevel.o):	winlevel.c \
			$(IM)/mmr.h \
			$I/wdi.h \
			$H/defs.h \
			$H/macros.h \
			$H/types.h \
			$H/globals.h

$(TARGET)(wstat.o):	wstat.c \
			$(IM)/mmr.h \
			$I/wdi.h \
			$H/defs.h \
			$H/types.h \
			$H/globals.h

$(TARGET)(mvmous.o):	mvmous.c \
			$(IM)/mmr.h \
			$I/wdi.h \
			$H/defs.h \
			$H/types.h \
			$H/globals.h

$(TARGET)(mousehand.o):	mousehand.c \
			$(IM)/mmr.h \
			$I/wdi.h \
			$H/acrtc.h \
			$H/config.h \
			$H/defs.h \
			$H/types.h \
			$H/globals.h

$(TARGET)(gcptxt.o):	gcptxt.c \
			$(IM)/mmr.h \
			$I/wdi.h \
			$H/defs.h

$(TARGET)(dcptxt.o):	dcptxt.c \
			$(IM)/mmr.h \
			$I/wdi.h \
			$H/defs.h

$(TARGET)(bmstat.o):	bmstat.c \
			$(IM)/mmr.h \
			$I/wdi.h \
			$H/acrtc.h \
			$H/config.h \
			$H/defs.h \
			$H/types.h \
			$H/globals.h

$(TARGET)(bmdump.o):	bmdump.c \
			$(IM)/mmr.h \
			$I/wdi.h \
			$H/acrtc.h \
			$H/config.h \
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
