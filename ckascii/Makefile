#
# Makefile to administrate the ASCII file check command.
#

FILES =	Makefile \
	$(CSRC)

CSRC = ckascii.c

TARGETS = ckascii


CC = cc
CFLAGS = $(ECFLAGS) -O -n
PRINT = print
TOUCH = touch
RM = rm -f
CKASCII = ./ckascii


.DEFAULT:
	@echo "\"$<\" is missing."


#
# Compile and link the ASCII file check program.
#
compile:	$(TARGETS)

ckascii: ckascii.c
	$(CC) $(CFLAGS) $@.c -o $@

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
# Check all the ASCII files.
#
ascii:
	@$(CKASCII) $(FILES)
