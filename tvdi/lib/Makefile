#
# Makefile to administrate the TVDI library files.
#

I = ../include
IV = $I/vmehr1

FILES =	Makefile \
	llib-ltvdi.c

LINT = lint
LINTFLAGS = -I$I -c -v
PRINT = print
TOUCH = touch
RM = rm -f
CKASCII = ../../ckascii/ckascii

#
# Create the WDI lint library.
#
llib-ltvdi.ln:	llib-ltvdi.c \
		$(IV)/tvdi.h \
		$(IV)/tvdidraw.h
	$(LINT) $(LINTFLAGS) llib-ltvdi.c -o tvdi

#
# Remove binary files.
#
cleanup:
	$(RM) llib-ltvdi.ln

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
