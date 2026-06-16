#
# Makefile to administrate the TVDI demo program.
#

I = ../include
IG = ../../grphcard/include

FILES =	Makefile \
	$(CSRC)

CSRC =	gdemo.c

TARGETS = obj.$(MACHINE2)/gdemo

LIBES = ../../grphcard/lib/obj.$(MACHINE2)/libgcard.a \
	../lib/obj.$(MACHINE)/libtvdi.a \
	../../mmr/lib/obj.$(MACHINE)/libmmr.a

CC = $(CCOMP)
CFLAGS = $(ECFLAGS) -I$I -I$(IG) -O
PRINT = print
TOUCH = touch
RM = rm -f
CKASCII = ../../ckascii/ckascii


.DEFAULT:
	@echo "\"$<\" is missing."


#
# Compile and link the TVDI demo program.
#
compile:	$(TARGETS)

obj.$(MACHINE2)/gdemo:	gdemo.c \
			$(LIBES) \
			$I/vmehr1/tvdi.h \
			$I/vmehr1/tvdidraw.h \
			$(IG)/vmehr1/grphcard.h
	$(CC) $(CFLAGS) gdemo.c $(LIBES) -o $@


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
	$(RM) $(TARGETS)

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
