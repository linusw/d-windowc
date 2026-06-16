#
# Makefile to administrate the MMR library files.
#

FILES =	Makefile \
	llib-lmmr.c

LINT = lint
LINTFLAGS = -c -v
PRINT = print
TOUCH = touch
RM = rm -f
CKASCII = ../../ckascii/ckascii

#
# Create the lint library.
#
llib-lmmr.ln:	llib-lmmr.c
	$(LINT) $(LINTFLAGS) llib-lmmr.c -o mmr

#
# Remove all binary files.
#
cleanup:
	$(RM) llib-lmmr.ln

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
