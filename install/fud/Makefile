#
# Makefile for the FUD (File UpDate) program.
#

FILES =	Makefile \
	$(CSRC)

CSRC = fud.c

TARGETS = obj.$(MACHINE)/fud


CC = $(CCOMP)
CFLAGS = $(ECFLAGS) -O -n
PRINT = print
TOUCH = touch
RM = rm -f
CKASCII = ../../ckascii/ckascii


.DEFAULT:
	@echo "\"$<\" is missing."


#
# Compile and link the ASCII file check program.
#
compile:	$(TARGETS)

obj.$(MACHINE)/fud:	fud.c
	$(CC) $(CFLAGS) fud.c -o $@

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
