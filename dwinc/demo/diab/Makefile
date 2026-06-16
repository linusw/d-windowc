#
# Makefile to administrate the DIAB logotype demo program.
#

I = ../../include/dwinc

LIB = ../../lib/lib/obj.$(MACHINE)/libdwinc.a

FILES =	Makefile \
	$(CSRC)

CSRC =	diab.c

TARGETS = obj.$(MACHINE)/diab

CC = $(CCOMP)
CFLAGS = $(ECFLAGS) -O -n -I$I
PRINT = print
TOUCH = touch
RM = rm -f
CKASCII = ../../../ckascii/ckascii


.DEFAULT:
	@echo "\"$<\" is missing."


#
# Compile and link the DIAB logotype demo program.
#
compile:	$(TARGETS)

obj.$(MACHINE)/diab:	diab.c \
			$I/dwinc.h \
			$I/vg100io.h \
			$(LIB)
	$(CC) $(CFLAGS) diab.c $(LIB) -o $@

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
