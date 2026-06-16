#
# Makefile to administrate the graphic card utility commands.
#

FILES =	Makefile \
	$(CSRC)

CSRC =	sparam.c

TARGETS = obj.$(MACHINE)/sparam


CC = $(CCOMP)
CFLAGS = $(ECFLAGS) -O
PRINT = print
TOUCH = touch
RM = rm -f
CKASCII = ../../ckascii/ckascii


.DEFAULT:
	@echo "\"$<\" is missing."


#
# Compile and link the graphic card utility commands.
#
compile:	$(TARGETS)

obj.$(MACHINE)/sparam:	sparam.c
	$(CC) $(CFLAGS) sparam.c -o $@

#
# Print all recently changed files.
#
print: $(FILES)
	$(PRINT) $?
	$(TOUCH) $@

#
# Remove all object files.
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
# Check all ASCII files.
#
ascii:
	@$(CKASCII) $(FILES)
