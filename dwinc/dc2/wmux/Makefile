#
# Makefile for the window multiplexor - wmux.
#

I = ../../include/dwinc
LIBES = ../../lib/lib/obj.$(MACHINE)/libdwinc.a

FILES =	Makefile \
	wmux.c \
	defs.h \
	structs.h \
	globals.h \
	wmux.doc

CC=$(CCOMP)
MAKE = make
PRINT = print
TOUCH = touch
RM = rm -f
CKASCII = ../../../ckascii/ckascii

CFLAGS = $(ECFLAGS) -O -I$I


#
# Compile the window multiplexor.
#
obj.$(MACHINE)/wmux:	wmux.c \
			$I/dwinc.h \
			defs.h \
			structs.h \
			globals.h \
			$(LIBES)
	$(CC) $(CFLAGS) wmux.c $(LIBES) -o $@

#
# Remove all object files.
#
cleanup:
	$(RM) obj.$(MACHINE)/wmux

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
# Check that files are present.
#
.DEFAULT:
	@echo "\"$<\" is missing."

ckfiles: $(FILES)
	@echo "The \"`pwd`\" directory checked."

#
# Check ASCII files.
#
ascii:
	@$(CKASCII) $(FILES)
