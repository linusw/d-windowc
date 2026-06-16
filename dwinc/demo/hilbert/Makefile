#
# Makefile to administrate the "hilbert" demo program.
#

I = ../../include/dwinc

LIB = ../../lib/lib/obj.$(MACHINE)/libdwinc.a

FILES =	Makefile \
	$(CSRC)

CSRC =	hilbert.c

TARGETS = obj.$(MACHINE)/hilbert

CC = $(CCOMP)
CFLAGS = $(ECFLAGS) -O -n -I$I
PRINT = print
TOUCH = touch
RM = rm -f
CKASCII = ../../../ckascii/ckascii


.DEFAULT:
	@echo "\"$<\" is missing."


#
# Compile and link the "hilbert" demo program.
#
compile:	$(TARGETS)

obj.$(MACHINE)/hilbert:	hilbert.c \
			$I/dwinc.h \
			$I/vg100io.h \
			$(LIB)
	$(CC) $(CFLAGS) hilbert.c $(LIB) -o $@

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
