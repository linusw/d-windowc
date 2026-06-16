#
# Makefile to administrate the log handler.
#

FILES =	Makefile \
	$(CSRC) \
	loghnd.doc

CSRC =	loghnd.c

TARGETS = obj.$(MACHINE)/loghnd

CC = $(CCOMP)
CFLAGS = $(ECFLAGS) -O -n
PRINT = print
TOUCH = touch
RM = rm -f
CKASCII = ../ckascii/ckascii


.DEFAULT:
	@echo "\"$<\" is missing."


#
# Compile and link the log handler.
#
compile:	$(TARGETS)

obj.$(MACHINE)/loghnd:	loghnd.c
	$(CC) $(CFLAGS) loghnd.c -o $@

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
