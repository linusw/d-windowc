#
# Makefile to administrate the DWINC library files.
#

I = ../../include
ID = $I/dwinc

FILES =	Makefile \
	llib-ldwinc.c

LINT = lint
LINTFLAGS = -I$I -c -v
PRINT = print
TOUCH = touch
RM = rm -f
CKASCII = ../../../ckascii/ckascii

#
# Create the lint library.
#
llib-ldwinc.ln:	llib-ldwinc.c \
		$(ID)/dwinc.h \
		$(ID)/vg100io.h
	$(LINT) $(LINTFLAGS) llib-ldwinc.c -o dwinc

#
# Remove all binary files.
#
cleanup:
	$(RM) llib-ldwinc.ln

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
