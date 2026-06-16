#
# Makefile to administrate the part of the D-WindowC library containing
# VG100 window string format routines.
#

FILES =	Makefile \
	$(CSRC) \
	winstring.h

CSRC =	sbox1.c \
	sbox2.c \
	slarrw.c \
	srarrw.c \
	sdarrw.c \
	suarrw.c \
	sltarrw.c \
	srtarrw.c \
	sdtarrw.c \
	sutarrw.c \
	scuu.c \
	scud.c \
	scuf.c \
	scub.c \
	scup.c \
	sil.c \
	sdl.c \
	sech.c \
	sstbm.c \
	scnl.c \
	scpl.c \
	scha.c \
	scht.c \
	sed.c \
	sel.c \
	sctc.c \
	scbt.c \
	svpa.c \
	stbc.c \
	ssm.c \
	srm.c \
	ssgr.c \
	sdsr.c \
	ssterm.c \
	sarc.c \
	scircle.c \
	sclip.c \
	sdefptn.c \
	sellipse.c \
	sfcircle.c \
	sfill.c \
	spaint.c \
	sepaint.c \
	sline.c \
	smove.c \
	soffhc.c \
	sonhc.c \
	spalette.c \
	spoint.c \
	sscbgfg.c \
	sssbgfg.c \
	sstcur.c \
	sgorg.c \
	sclrall.c \
	ssgopm.c \
	spsm.c \
	sprm.c \
	sfgen.c \
	spdsr.c \
	smvacur.c \
	smrep.c \
	ssbgrc.c \
	smvmous.c \
	scrdmod.c \
	sitoa.c

TARGET = ../lib/obj.$(MACHINE)/libdwinc.a

CFLAGS = $(ECFLAGS) -O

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

lib:	$(TARGET)(sbox1.o) \
	$(TARGET)(sbox2.o) \
	$(TARGET)(slarrw.o) \
	$(TARGET)(srarrw.o) \
	$(TARGET)(sdarrw.o) \
	$(TARGET)(suarrw.o) \
	$(TARGET)(sltarrw.o) \
	$(TARGET)(srtarrw.o) \
	$(TARGET)(sdtarrw.o) \
	$(TARGET)(sutarrw.o) \
	$(TARGET)(scuu.o) \
	$(TARGET)(scud.o) \
	$(TARGET)(scuf.o) \
	$(TARGET)(scub.o) \
	$(TARGET)(scup.o) \
	$(TARGET)(sil.o) \
	$(TARGET)(sdl.o) \
	$(TARGET)(sech.o) \
	$(TARGET)(sstbm.o) \
	$(TARGET)(scnl.o) \
	$(TARGET)(scpl.o) \
	$(TARGET)(scha.o) \
	$(TARGET)(scht.o) \
	$(TARGET)(sed.o) \
	$(TARGET)(sel.o) \
	$(TARGET)(sctc.o) \
	$(TARGET)(scbt.o) \
	$(TARGET)(svpa.o) \
	$(TARGET)(stbc.o) \
	$(TARGET)(ssm.o) \
	$(TARGET)(srm.o) \
	$(TARGET)(ssgr.o) \
	$(TARGET)(sdsr.o) \
	$(TARGET)(ssterm.o) \
	$(TARGET)(sarc.o) \
	$(TARGET)(scircle.o) \
	$(TARGET)(sclip.o) \
	$(TARGET)(sdefptn.o) \
	$(TARGET)(sellipse.o) \
	$(TARGET)(sfcircle.o) \
	$(TARGET)(sfill.o) \
	$(TARGET)(spaint.o) \
	$(TARGET)(sepaint.o) \
	$(TARGET)(sline.o) \
	$(TARGET)(smove.o) \
	$(TARGET)(soffhc.o) \
	$(TARGET)(sonhc.o) \
	$(TARGET)(spalette.o) \
	$(TARGET)(spoint.o) \
	$(TARGET)(sscbgfg.o) \
	$(TARGET)(sssbgfg.o) \
	$(TARGET)(sstcur.o) \
	$(TARGET)(sgorg.o) \
	$(TARGET)(sclrall.o) \
	$(TARGET)(ssgopm.o) \
	$(TARGET)(spsm.o) \
	$(TARGET)(sprm.o) \
	$(TARGET)(sfgen.o) \
	$(TARGET)(spdsr.o) \
	$(TARGET)(smvacur.o) \
	$(TARGET)(smrep.o) \
	$(TARGET)(ssbgrc.o) \
	$(TARGET)(smvmous.o) \
	$(TARGET)(scrdmod.o) \
	$(TARGET)(sitoa.o)

.DEFAULT:
	@echo "\"$<\" is missing."

#
# Change built in rules.
#
.c.a:
	$(CC) -c $(CFLAGS) $*.c
	$(AR) $(ARFLAGS) $@ $%
	$(RM) $%

$(TARGET)(sbox1.o):	sbox1.c

$(TARGET)(sbox2.o):	sbox2.c

$(TARGET)(slarrw.o):	slarrw.c

$(TARGET)(srarrw.o):	srarrw.c

$(TARGET)(sdarrw.o):	sdarrw.c

$(TARGET)(suarrw.o):	suarrw.c

$(TARGET)(sltarrw.o):	sltarrw.c

$(TARGET)(srtarrw.o):	srtarrw.c

$(TARGET)(sdtarrw.o):	sdtarrw.c

$(TARGET)(sutarrw.o):	sutarrw.c

$(TARGET)(scuu.o):	scuu.c \
			winstring.h

$(TARGET)(scud.o):	scud.c \
			winstring.h

$(TARGET)(scuf.o):	scuf.c \
			winstring.h

$(TARGET)(scub.o):	scub.c \
			winstring.h

$(TARGET)(scup.o):	scup.c \
			winstring.h

$(TARGET)(sil.o):	sil.c \
			winstring.h

$(TARGET)(sdl.o):	sdl.c \
			winstring.h

$(TARGET)(sech.o):	sech.c \
			winstring.h

$(TARGET)(sstbm.o):	sstbm.c \
			winstring.h

$(TARGET)(scnl.o):	scnl.c \
			winstring.h

$(TARGET)(scpl.o):	scpl.c \
			winstring.h

$(TARGET)(scha.o):	scha.c \
			winstring.h

$(TARGET)(scht.o):	scht.c \
			winstring.h

$(TARGET)(sed.o):	sed.c \
			winstring.h

$(TARGET)(sel.o):	sel.c \
			winstring.h

$(TARGET)(sctc.o):	sctc.c \
			winstring.h

$(TARGET)(scbt.o):	scbt.c \
			winstring.h

$(TARGET)(svpa.o):	svpa.c \
			winstring.h

$(TARGET)(stbc.o):	stbc.c \
			winstring.h

$(TARGET)(ssm.o):	ssm.c \
			winstring.h

$(TARGET)(srm.o):	srm.c \
			winstring.h

$(TARGET)(ssgr.o):	ssgr.c \
			winstring.h

$(TARGET)(sdsr.o):	sdsr.c \
			winstring.h

$(TARGET)(ssterm.o):	ssterm.c \
			winstring.h

$(TARGET)(sarc.o):	sarc.c \
			winstring.h

$(TARGET)(scircle.o):	scircle.c \
			winstring.h

$(TARGET)(sclip.o):	sclip.c \
			winstring.h

$(TARGET)(sdefptn.o):	sdefptn.c \
			winstring.h

$(TARGET)(sellipse.o):	sellipse.c \
			winstring.h

$(TARGET)(sfcircle.o):	sfcircle.c \
			winstring.h

$(TARGET)(sfill.o):	sfill.c \
			winstring.h

$(TARGET)(spaint.o):	spaint.c \
			winstring.h

$(TARGET)(sepaint.o):	sepaint.c \
			winstring.h

$(TARGET)(sline.o):	sline.c \
			winstring.h

$(TARGET)(smove.o):	smove.c \
			winstring.h

$(TARGET)(soffhc.o):	soffhc.c \
			winstring.h

$(TARGET)(sonhc.o):	sonhc.c \
			winstring.h

$(TARGET)(spalette.o):	spalette.c \
			winstring.h

$(TARGET)(spoint.o):	spoint.c \
			winstring.h

$(TARGET)(sscbgfg.o):	sscbgfg.c \
			winstring.h

$(TARGET)(sssbgfg.o):	sssbgfg.c \
			winstring.h

$(TARGET)(sstcur.o):	sstcur.c \
			winstring.h

$(TARGET)(sgorg.o):	sgorg.c \
			winstring.h

$(TARGET)(sclrall.o):	sclrall.c \
			winstring.h

$(TARGET)(ssgopm.o):	ssgopm.c \
			winstring.h

$(TARGET)(spsm.o):	spsm.c \
			winstring.h

$(TARGET)(sprm.o):	sprm.c \
			winstring.h

$(TARGET)(sfgen.o):	sfgen.c \
			winstring.h

$(TARGET)(spdsr.o):	spdsr.c \
			winstring.h

$(TARGET)(smvacur.o):	smvacur.c \
			winstring.h

$(TARGET)(smrep.o):	smrep.c \
			winstring.h

$(TARGET)(ssbgrc.o):	ssbgrc.c \
			winstring.h

$(TARGET)(smvmous.o):	smvmous.c \
			winstring.h

$(TARGET)(scrdmod.o):	scrdmod.c \
			winstring.h

$(TARGET)(sitoa.o):	sitoa.c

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
