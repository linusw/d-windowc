#
# Makefile to construct the MMR (Memory Management Routines) searchable
# library.
#

I = ../include/vmehr1
IP = ../include/vmehr1_proto
H = ../h
L = ../lib
ASM_M68K = asm_m68k
ASM_NS32 = asm_ns32

FILES =	Makefile \
	Makecc.m68k \
	Makecc.ns32 \
	$(CSRC) \
	$(ASRC) \
	$I/mmr.h \
	$(IP)/mmr.h \
	$H/defs.h \
	$H/types.h \
	$H/globals.h

CSRC =	init.c \
	alloc.c \
	free.c \
	tfree.c \
	free1.c \
	move.c \
	move1.c \
	find.c \
	fnext.c \
	fall.c \
	fanext.c \
	stat.c \
	compress.c

ASRC =	$(ASM_M68K)/wrdcpy_m68k.s \
	$(ASM_NS32)/wrdcpy_ns32.s

TARGET = $L/obj.$(MACHINE)/libmmr.a
PTARGET = $L/obj.$(MACHINE)/libPmmr.a

PRINT = print
TOUCH = touch
RM = rm -f
CKASCII = ../../ckascii/ckascii


.DEFAULT:
	@echo "\"$<\" is missing."


#
# Compile the MMR library.
#
lib:
	@$(MAKE) -f Makecc.$(CPU) "I=$I" "TARGET=$(TARGET)" "ANSIFLAGS="
	@$(MAKE) -f Makecc.$(CPU) "I=$(IP)" "TARGET=$(PTARGET)" "ANSIFLAGS=-DANSICC"

#
# Print all recently changed files.
#
print: $(FILES)
	$(PRINT) $?
	$(TOUCH) $@

#
# Remove all object files.
#
cleanup:
	$(RM) $(TARGET) $(PTARGET)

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
# Check all ASCII files.
#
ascii:
	@$(CKASCII) $(FILES)
