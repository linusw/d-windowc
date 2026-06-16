#
# Makefile to administrate the graphic card support library files.
#

I = ../include
IV = $I/vmehr1

FILES =	Makefile \
	llib-lgcard.c

LINT = lint
LINTFLAGS = -I$I -c -v
PRINT = print
TOUCH = touch
RM = rm -f
CKASCII = ../../ckascii/ckascii

#
# Create the WDI lint library.
#
llib-lgcard.ln:	llib-lgcard.c \
		$(IV)/grphcard.h
	$(LINT) $(LINTFLAGS) llib-lgcard.c -o gcard

#
# Remove binary files.
#
cleanup:
	$(RM) llib-lgcard.ln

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
.DEFAULT:
	@echo "\"$<\" is missing."

ckfiles: $(FILES)
	@echo "The \"`pwd`\" directory checked."

#
# Check ASCII files.
#
ascii:
	@$(CKASCII) $(FILES)
