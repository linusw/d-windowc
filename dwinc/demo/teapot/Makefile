#
# Makefile to administrate the "teapot" demo program.
#

I1 = ../../include
I2 = $(I1)/dwinc

LIB = ../../lib/lib/obj.$(MACHINE)/libdwinc.a

FILES =	Makefile \
	$(CSRC)

CSRC =	teapot.c

TARGETS = obj.$(MACHINE)/teapot


CC = $(CCOMP)
CFLAGS = $(ECFLAGS) -O -n -I$(I1)
PRINT = print
TOUCH = touch
RM = rm -f
CKASCII = ../../../ckascii/ckascii


.DEFAULT:
	@echo "\"$<\" is missing."


#
# Compile and link the "teapot" demo program.
#
compile:	$(TARGETS)

obj.$(MACHINE)/teapot:	teapot.c \
			$(I2)/dwinc.h \
			$(I2)/vg100io.h \
			$(LIB)
	$(CC) $(CFLAGS) teapot.c $(LIB) -lm -o $@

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
