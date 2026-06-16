#
# Makefile to generate graphic symbol generator files for the D-WindowC
# window handler.
#

I1 = ../include/dwinc

FILES =	Makefile \
	gfontgen.c \
	gstandard.h

TARGETS = gstandard

CC = cc
DFLAGS = -DPICTINT
CFLAGS = $(ECFLAGS) -I$(I1) $(DFLAGS)
PRINT = print
TOUCH = touch
RM = rm -f
GFONTGEN = gfontgen
CKASCII = ../../ckascii/ckascii


.DEFAULT:
	@echo "\"$<\" is missing."


#
# Generate the font files
#
compile: $(TARGETS)

gstandard:	gfontgen.c \
		$(I1)/dwinc.h \
		gstandard.h
	$(CC) $(CFLAGS) -DFONTDEF='"gstandard.h"' gfontgen.c -o $(GFONTGEN)
	$(GFONTGEN) $@
	$(RM) $(GFONTGEN)

#
# Print all recently changed files.
#
print: $(FILES)
	$(PRINT) $?
	$(TOUCH) $@

#
# Remove all binary files.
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
