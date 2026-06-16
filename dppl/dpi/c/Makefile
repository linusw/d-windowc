#
# Makefile to administrate the DPPL interpreter modules.
#

C = ../../h
L = ../lib
H = ../h

FILES =	Makefile \
	dpilib.c \
	pocilib.c \
	$H/types.h

OBJECTS = $L/obj.$(MACHINE)/dpilib.o \
	  $L/obj.$(MACHINE)/pocilib.o

CC = $(CCOMP)
CFLAGS = $(ECFLAGS) -O -I$C
PRINT = print
TOUCH = touch
RM = rm -f
MV = mv
CKASCII = ../../../ckascii/ckascii


.DEFAULT:
	@echo "\"$<\" is missing."


#
# Compile the DPPL interpreter modules.
#
compile: $(OBJECTS)

$L/obj.$(MACHINE)/dpilib.o:	dpilib.c \
				$C/picture.h \
				$H/types.h
	$(CC) -c $(CFLAGS) dpilib.c
	$(MV) dpilib.o $@

$L/obj.$(MACHINE)/pocilib.o:	pocilib.c \
				$C/picture.h
	$(CC) -c $(CFLAGS) pocilib.c
	$(MV) pocilib.o $@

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
	$(RM) $(TARGET) $(OBJECTS)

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
