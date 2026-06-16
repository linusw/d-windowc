#
# Makefile to administrate the "mandelbrot" demo program.
#

I = ../../include/dwinc

LIB = ../../lib/lib/obj.$(MACHINE)/libdwinc.a

FILES =	Makefile \
	$(CSRC)

CSRC =	mandelbrot.c

TARGETS = obj.$(MACHINE)/mandelbrot

CC = $(CCOMP)
CFLAGS = $(ECFLAGS) -O -n -I$I
PRINT = print
TOUCH = touch
RM = rm -f


.DEFAULT:
	@echo "\"$<\" is missing."


#
# Compile and link the "mandelbrot" demo program.
#
compile:	$(TARGETS)

obj.$(MACHINE)/mandelbrot:	mandelbrot.c \
				$I/dwinc.h \
				$I/vg100io.h \
				$(LIB)
	$(CC) $(CFLAGS) mandelbrot.c $(LIB) -o $@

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
