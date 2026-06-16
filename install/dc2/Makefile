#
# Makefile to print the DataColor II installation file and related files.
#

FILES =	Makefile \
	distribution \
	install.dc2 \
	workstation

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
