#
# Makefile to print documentation files.
#

FILES =	Makefile \
	proc_info.doc \
	ws_info \
	mouse.doc \
	keyboard.doc

PRINT = print
TOUCH = touch
RM = rm -f
CKASCII = ../ckascii/ckascii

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
