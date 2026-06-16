#
# Makefile to administrate the "lines" demo program.
#

I1 = ../../include/dwinc

LIB = ../../lib/lib/obj.$(MACHINE)/libdwinc.a

FILES =	Makefile \
	$(CSRC)

CSRC =	lines.c

TARGETS = obj.$(MACHINE)/lines


CC = $(CCOMP)
CFLAGS = $(ECFLAGS) -O -n -I$(I1)
PRINT = print
TOUCH = touch
RM = rm -f
CKASCII = ../../../ckascii/ckascii


.DEFAULT:
	@echo "\"$<\" is missing."


#
# Compile and link the "lines" demo program.
#
compile:	$(TARGETS)

obj.$(MACHINE)/lines:	lines.c \
			$(I1)/dwinc.h \
			$(I1)/vg100io.h \
			$(LIB)
	$(CC) $(CFLAGS) lines.c $(LIB) -o $@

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
