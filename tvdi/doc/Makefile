#
# Makefile to print the documentation for the TVDI function library.
#

FILES =	Makefile \
	tvdi.doc

PRINT = print
TOUCH = touch
RM = rm -f
CKASCII = ../../ckascii/ckascii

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
