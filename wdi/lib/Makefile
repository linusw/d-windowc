#
# Makefile to administrate the WDI library files.
#

I = ../include

FILES =	Makefile \
	llib-lwdi.c

LINT = lint
LINTFLAGS = -I$I -c -v
PRINT = print
TOUCH = touch
RM = rm -f
CKASCII = ../../ckascii/ckascii

#
# Create the WDI lint library.
#
llib-lwdi.ln:	llib-lwdi.c \
		$I/wdi.h \
		$I/wdidraw.h
	$(LINT) $(LINTFLAGS) llib-lwdi.c -o wdi

#
# Remove binary files.
#
cleanup:
	$(RM) llib-lwdi.ln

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
