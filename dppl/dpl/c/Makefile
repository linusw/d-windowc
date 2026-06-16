#
# Makefile to administrate the DPPL linker.
#

H = ../h
C = ../../h

FILES =	Makefile \
	dpl1.c \
	dpl2.c \
	interface.c \
	$H/defs.h \
	$H/types.h \
	$H/globals.h

OBJECTS = obj.$(MACHINE)/dpl1.o \
	  obj.$(MACHINE)/dpl2.o \
	  obj.$(MACHINE)/interface.o

TARGET = obj.$(MACHINE)/dpl

CC = $(CCOMP)
CFLAGS = $(ECFLAGS) -O -I$C
LD = $(CC)
LDFLAGS = -n
LIBES = -lm
PRINT = print
TOUCH = touch
RM = rm -f
MV = mv
CKASCII = ../../../ckascii/ckascii


.DEFAULT:
	@echo "\"$<\" is missing."


#
# Compile and link the DPPL linker.
#
$(TARGET):	$(OBJECTS)
	$(LD) $(LDFLAGS) $(OBJECTS) $(LIBES) -o $@

obj.$(MACHINE)/dpl1.o:		dpl1.c \
				$C/picture.h \
				$H/defs.h \
				$H/types.h \
				$H/globals.h
	$(CC) -c $(CFLAGS) dpl1.c
	$(MV) dpl1.o $@

obj.$(MACHINE)/dpl2.o:		dpl2.c \
				$C/picture.h \
				$H/defs.h \
				$H/types.h \
				$H/globals.h
	$(CC) -c $(CFLAGS) dpl2.c
	$(MV) dpl2.o $@

obj.$(MACHINE)/interface.o:	interface.c \
				$C/picture.h \
				$H/defs.h \
				$H/types.h \
				$H/globals.h
	$(CC) -c $(CFLAGS) interface.c
	$(MV) interface.o $@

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
