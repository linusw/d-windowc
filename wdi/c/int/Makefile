#
# Makefile to administrate the internal part of the WDI searchable library.
#

Z = ../..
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

CSRC =	windivide.c \
	updwin.c \
	updrect.c \
	cksize.c \
	cpst.c \
	pwinno.c \
	iconchk.c \
	invon.c \
	invoff.c \
	clrbgr.c \
	wptnram.c \
	drwbord.c \
	clrwin.c \
	drwfix.c \
	invicon.c \
	chkmpon.c \
	mponoff.c \
	balloc.c \
	talloc.c \
	cputoframe.c \
	frametocpu.c \
	bitmapdraw.c \
	ftocalgn.c \
	rewrit.c \
	trewrit.c \
	mpover.c \
	dsphdr.c \
	ldsphdr.c \
	curhand.c \
	sndicon.c \
	dspind.c \
	indloc.c \
	trcol.c \
	afrct.c \
	chinfo.c \
	fixcols.c \
	ckptn.c \
	intsqrt.c

TARGET = $L/obj.$(MACHINE)/libwdi.a

CFLAGS = $(ECFLAGS) -O -I$(IM) -I$I -I$Z $(DFLAGS)
ARFLAGS = r

CC = $(CCOMP)
AR = $(ARCHIVE)
PRINT = print
TOUCH = touch
RM = rm -f
CKASCII = ../../../ckascii/ckascii


#
# Compile the internal part of the WDI library.
#
.PRECIOUS: $(TARGET)

lib:	$(TARGET)(updwin.o) \
	$(TARGET)(updrect.o) \
	$(TARGET)(windivide.o) \
	$(TARGET)(cksize.o) \
	$(TARGET)(cpst.o) \
	$(TARGET)(iconchk.o) \
	$(TARGET)(invon.o) \
	$(TARGET)(invoff.o) \
	$(TARGET)(clrbgr.o) \
	$(TARGET)(clrwin.o) \
	$(TARGET)(drwfix.o) \
	$(TARGET)(invicon.o) \
	$(TARGET)(chkmpon.o) \
	$(TARGET)(pwinno.o) \
	$(TARGET)(mponoff.o) \
	$(TARGET)(balloc.o) \
	$(TARGET)(talloc.o) \
	$(TARGET)(rewrit.o) \
	$(TARGET)(trewrit.o) \
	$(TARGET)(bitmapdraw.o) \
	$(TARGET)(ftocalgn.o) \
	$(TARGET)(frametocpu.o) \
	$(TARGET)(cputoframe.o) \
	$(TARGET)(mpover.o) \
	$(TARGET)(dsphdr.o) \
	$(TARGET)(ldsphdr.o) \
	$(TARGET)(drwbord.o) \
	$(TARGET)(wptnram.o) \
	$(TARGET)(curhand.o) \
	$(TARGET)(sndicon.o) \
	$(TARGET)(dspind.o) \
	$(TARGET)(indloc.o) \
	$(TARGET)(trcol.o) \
	$(TARGET)(afrct.o) \
	$(TARGET)(chinfo.o) \
	$(TARGET)(fixcols.o) \
	$(TARGET)(ckptn.o) \
	$(TARGET)(intsqrt.o)

.DEFAULT:
	@echo "\"$<\" is missing."

#
# Change built in rules.
#
.c.a:
	$(CC) -c $(CFLAGS) $*.c
	$(AR) $(ARFLAGS) $@ $%
	$(RM) $%

$(TARGET)(windivide.o):	windivide.c \
			$(IM)/mmr.h \
			$I/wdi.h \
			$H/defs.h \
			$H/types.h \
			$H/globals.h

$(TARGET)(updwin.o):	updwin.c \
			$(IM)/mmr.h \
			$I/wdi.h \
			$H/defs.h \
			$H/macros.h \
			$H/types.h \
			$H/globals.h

$(TARGET)(updrect.o):	updrect.c \
			$(IM)/mmr.h \
			$I/wdi.h \
			$H/defs.h \
			$H/types.h \
			$H/globals.h

$(TARGET)(cksize.o):	cksize.c \
			$I/wdi.h \
			$H/defs.h \
			$H/types.h \
			$H/globals.h

$(TARGET)(cpst.o):	cpst.c \
			$I/wdi.h \
			$H/defs.h \
			$H/types.h \
			$H/globals.h

$(TARGET)(pwinno.o):	pwinno.c \
			$(IM)/mmr.h \
			$I/wdi.h \
			$H/defs.h \
			$H/types.h \
			$H/globals.h

$(TARGET)(iconchk.o):	iconchk.c \
			$I/wdi.h \
			$H/defs.h \
			$H/types.h

$(TARGET)(invon.o):	invon.c \
			$(IM)/mmr.h \
			$I/wdi.h \
			$H/defs.h \
			$H/types.h \
			$H/globals.h

$(TARGET)(invoff.o):	invoff.c \
			$I/wdi.h \
			$H/defs.h \
			$H/types.h \
			$H/globals.h

$(TARGET)(clrbgr.o):	clrbgr.c \
			$I/wdi.h \
			$H/acrtc.h \
			$H/config.h \
			$H/defs.h \
			$H/types.h \
			$H/globals.h

$(TARGET)(wptnram.o):	wptnram.c \
			$I/wdi.h \
			$H/acrtc.h \
			$H/config.h \
			$H/defs.h \
			$H/macros.h \
			$H/types.h \
			$H/globals.h

$(TARGET)(drwbord.o):	drwbord.c \
			$I/wdi.h \
			$H/acrtc.h \
			$H/config.h \
			$H/defs.h \
			$H/types.h \
			$H/globals.h

$(TARGET)(clrwin.o):	clrwin.c \
			$I/wdi.h \
			$H/defs.h \
			$H/types.h \
			$H/globals.h

$(TARGET)(drwfix.o):	drwfix.c \
			$I/wdi.h \
			$H/acrtc.h \
			$H/config.h \
			$H/defs.h \
			$H/types.h \
			$H/globals.h

$(TARGET)(invicon.o):	invicon.c \
			$I/wdi.h \
			$H/acrtc.h \
			$H/config.h \
			$H/defs.h \
			$H/types.h \
			$H/globals.h

$(TARGET)(chkmpon.o):	chkmpon.c \
			$I/wdi.h \
			$H/defs.h \
			$H/types.h \
			$H/globals.h

$(TARGET)(mponoff.o):	mponoff.c \
			$(IM)/mmr.h \
			$I/wdi.h \
			$H/acrtc.h \
			$H/config.h \
			$H/defs.h \
			$H/types.h \
			$H/globals.h

$(TARGET)(balloc.o):	balloc.c \
			$(IM)/mmr.h \
			$I/wdi.h \
			$H/config.h \
			$H/defs.h \
			$H/types.h \
			$H/globals.h

$(TARGET)(talloc.o):	talloc.c \
			$(IM)/mmr.h \
			$I/wdi.h \
			$H/defs.h \
			$H/types.h

$(TARGET)(cputoframe.o): cputoframe.c \
			 $(IM)/mmr.h \
			 $I/wdi.h \
			 $H/acrtc.h \
			 $H/config.h \
			 $H/defs.h \
			 $H/types.h \
			 $H/globals.h

$(TARGET)(frametocpu.o): frametocpu.c \
			 $(IM)/mmr.h \
			 $I/wdi.h \
			 $H/acrtc.h \
			 $H/config.h \
			 $H/defs.h \
			 $H/types.h \
			 $H/globals.h

$(TARGET)(bitmapdraw.o): bitmapdraw.c \
			 $(IM)/mmr.h \
			 $I/wdi.h \
			 $H/acrtc.h \
			 $H/config.h \
			 $H/defs.h \
			 $H/types.h \
			 $H/globals.h

$(TARGET)(ftocalgn.o):	ftocalgn.c \
			$I/wdi.h \
			$H/acrtc.h \
			$H/config.h \
			$H/defs.h \
			$H/types.h \
			$H/globals.h

$(TARGET)(rewrit.o):	rewrit.c \
			$I/wdi.h \
			$H/acrtc.h \
			$H/config.h \
			$H/defs.h \
			$H/types.h \
			$H/globals.h

$(TARGET)(trewrit.o):	trewrit.c \
			$(IM)/mmr.h \
			$I/wdi.h \
			$H/acrtc.h \
			$H/config.h \
			$H/defs.h \
			$H/types.h \
			$H/globals.h

$(TARGET)(mpover.o):	mpover.c \
			$(IM)/mmr.h \
			$I/wdi.h \
			$H/defs.h \
			$H/types.h \
			$H/globals.h

$(TARGET)(dsphdr.o):	dsphdr.c \
			$I/wdi.h \
			$H/defs.h \
			$H/types.h \
			$H/globals.h

$(TARGET)(ldsphdr.o):	ldsphdr.c \
			$(IM)/mmr.h \
			$I/wdi.h \
			$H/acrtc.h \
			$H/config.h \
			$H/defs.h \
			$H/types.h \
			$H/globals.h

$(TARGET)(curhand.o):	curhand.c \
			$(IM)/mmr.h \
			$I/wdi.h \
			$H/acrtc.h \
			$H/config.h \
			$H/defs.h \
			$H/types.h \
			$H/globals.h

$(TARGET)(sndicon.o):	sndicon.c \
			$I/wdi.h \
			$H/defs.h \
			$H/types.h \
			$H/globals.h

$(TARGET)(dspind.o):	dspind.c \
			$I/wdi.h \
			$H/acrtc.h \
			$H/config.h \
			$H/defs.h \
			$H/types.h \
			$H/globals.h

$(TARGET)(indloc.o):	indloc.c \
			$I/wdi.h \
			$H/defs.h \
			$H/types.h \
			$H/globals.h

$(TARGET)(trcol.o):	trcol.c \
			$I/wdi.h \
			$H/defs.h \
			$H/types.h \
			$H/globals.h

$(TARGET)(afrct.o):	afrct.c \
			$I/wdi.h \
			$H/acrtc.h \
			$H/config.h \
			$H/defs.h \
			$H/types.h \
			$H/globals.h

$(TARGET)(chinfo.o):	chinfo.c \
			$(IM)/mmr.h \
			$I/wdi.h \
			$H/defs.h \
			$H/types.h

$(TARGET)(fixcols.o):	fixcols.c \
			$I/wdi.h \
			$I/wdidraw.h \
			$H/defs.h \
			$H/types.h \
			$H/globals.h

$(TARGET)(ckptn.o):	ckptn.c \
			$I/wdi.h \
			$H/defs.h \
			$H/types.h

$(TARGET)(intsqrt.o):	intsqrt.c \
			$I/wdi.h \
			$H/defs.h \
			$H/types.h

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
