#
# Makefile to administrate the bitmap dump filters.
#

FILES =	Makefile \
	$(CSRC) \
	$(SCRIPTS)

CSRC =	dump_f4512.c

SCRIPTS = lp.f4512

TARGETS = obj.$(MACHINE)/dump_f4512

CC = $(CCOMP)
CFLAGS = $(ECFLAGS) -O -n
PRINT = print
TOUCH = touch
RM = rm -f
CKASCII = ../../ckascii/ckascii

.DEFAULT:
	@echo "\"$<\" is missing."

#
# Compile and link the filters.
#
compile:	$(TARGETS)

obj.$(MACHINE)/dump_f4512:	dump_f4512.c
	$(CC) $(CFLAGS) dump_f4512.c -o $@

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
# Check ASCII files.
#
ascii:
	@$(CKASCII) $(FILES)
