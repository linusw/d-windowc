#
# Makefile to generate font files from the ABC1600 for the D-WindowC window
# handler.
#

I1 = ../../include/dwinc

FILES =	Makefile \
	install \
	fontgen.c \
	abcconv.c \
	swe6x10.h \
	usa6x10.h \
	swe6x12.h \
	usa6x12.h \
	swe9x14bold.h \
	usa9x14bold.h \
	swe9x16bold.h \
	usa9x16bold.h \
	swe11x21bold.h \
	usa11x21bold.h \
	swe12x26bold.h \
	usa12x26bold.h \
	digspec.h

TARGETS = swe6x10 \
	  usa6x10 \
	  swe6x12 \
	  usa6x12 \
	  swe9x14bold \
	  usa9x14bold \
	  swe9x16bold \
	  usa9x16bold \
	  swe11x21bold \
	  usa11x21bold \
	  swe12x26bold \
	  usa12x26bold \
	  digspec


CC = cc
CFLAGS = $(ECFLAGS) -I$(I1)
PRINT = print
TOUCH = touch
RM = rm -f
FONTGEN = fontgen
CKASCII = ../../../ckascii/ckascii


.DEFAULT:
	@echo "\"$<\" is missing."


#
# Generate the font files
#
compile: $(TARGETS)

swe6x10:	fontgen.c \
		$(I1)/dwinc.h \
		swe6x10.h
	$(CC) $(CFLAGS) -DFONTDEF='"swe6x10.h"' fontgen.c -o $(FONTGEN)
	$(FONTGEN) $@
	$(RM) $(FONTGEN)

usa6x10:	fontgen.c \
		$(I1)/dwinc.h \
		usa6x10.h
	$(CC) $(CFLAGS) -DFONTDEF='"usa6x10.h"' fontgen.c -o $(FONTGEN)
	$(FONTGEN) $@
	$(RM) $(FONTGEN)

swe6x12:	fontgen.c \
		$(I1)/dwinc.h \
		swe6x12.h
	$(CC) $(CFLAGS) -DFONTDEF='"swe6x12.h"' fontgen.c -o $(FONTGEN)
	$(FONTGEN) $@
	$(RM) $(FONTGEN)

usa6x12:	fontgen.c \
		$(I1)/dwinc.h \
		usa6x12.h
	$(CC) $(CFLAGS) -DFONTDEF='"usa6x12.h"' fontgen.c -o $(FONTGEN)
	$(FONTGEN) $@
	$(RM) $(FONTGEN)

swe9x14bold:	fontgen.c \
		$(I1)/dwinc.h \
		swe9x14bold.h
	$(CC) $(CFLAGS) -DFONTDEF='"swe9x14bold.h"' fontgen.c -o $(FONTGEN)
	$(FONTGEN) $@
	$(RM) $(FONTGEN)

usa9x14bold:	fontgen.c \
		$(I1)/dwinc.h \
		usa9x14bold.h
	$(CC) $(CFLAGS) -DFONTDEF='"usa9x14bold.h"' fontgen.c -o $(FONTGEN)
	$(FONTGEN) $@
	$(RM) $(FONTGEN)

swe9x16bold:	fontgen.c \
		$(I1)/dwinc.h \
		swe9x16bold.h
	$(CC) $(CFLAGS) -DFONTDEF='"swe9x16bold.h"' fontgen.c -o $(FONTGEN)
	$(FONTGEN) $@
	$(RM) $(FONTGEN)

usa9x16bold:	fontgen.c \
		$(I1)/dwinc.h \
		usa9x16bold.h
	$(CC) $(CFLAGS) -DFONTDEF='"usa9x16bold.h"' fontgen.c -o $(FONTGEN)
	$(FONTGEN) $@
	$(RM) $(FONTGEN)

swe11x21bold:	fontgen.c \
		$(I1)/dwinc.h \
		swe11x21bold.h
	$(CC) $(CFLAGS) -DFONTDEF='"swe11x21bold.h"' fontgen.c -o $(FONTGEN)
	$(FONTGEN) $@
	$(RM) $(FONTGEN)

usa11x21bold:	fontgen.c \
		$(I1)/dwinc.h \
		usa11x21bold.h
	$(CC) $(CFLAGS) -DFONTDEF='"usa11x21bold.h"' fontgen.c -o $(FONTGEN)
	$(FONTGEN) $@
	$(RM) $(FONTGEN)

swe12x26bold:	fontgen.c \
		$(I1)/dwinc.h \
		swe12x26bold.h
	$(CC) $(CFLAGS) -DFONTDEF='"swe12x26bold.h"' fontgen.c -o $(FONTGEN)
	$(FONTGEN) $@
	$(RM) $(FONTGEN)

usa12x26bold:	fontgen.c \
		$(I1)/dwinc.h \
		usa12x26bold.h
	$(CC) $(CFLAGS) -DFONTDEF='"usa12x26bold.h"' fontgen.c -o $(FONTGEN)
	$(FONTGEN) $@
	$(RM) $(FONTGEN)

digspec:	fontgen.c \
		$(I1)/dwinc.h \
		digspec.h
	$(CC) $(CFLAGS) -DFONTDEF='"digspec.h"' fontgen.c -o $(FONTGEN)
	$(FONTGEN) $@
	$(RM) $(FONTGEN)

#
# Compile the ABC1600 font conversion program.
#
abcconv: abcconv.c
	$(CC) -O abcconv.c -o $@

#
# Print all recently changed files.
#
print: $(FILES)
	$(PRINT) $?
	$(TOUCH) $@

#
# Clean up.
#
cleanup:
	$(RM) $(TARGETS) abcconv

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
