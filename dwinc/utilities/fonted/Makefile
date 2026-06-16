#
# Makefile for the font editor - fonted.
#

I = ../../include/dwinc

#
# These macro specifies if we are using a prototype version of the MMR library
# or not.
# If we want to use prototypes (which produces more efficient code), define
# the macros as:
#
#	IM = ../../../mmr/include/vmehr1_proto
#	LIBMMR = ../../../mmr/lib/obj.$(MACHINE)/libPmmr.a
#
# otherwise define them as:
#
#	IM = ../../../mmr/include/vmehr1
#	LIBMMR = ../../../mmr/lib/obj.$(MACHINE)/libmmr.a
#
IM = ../../../mmr/include/vmehr1_proto
LIBMMR = ../../../mmr/lib/obj.$(MACHINE)/libPmmr.a

LIBES =	../../lib/lib/obj.$(MACHINE)/libdwinc.a \
	$(LIBMMR)

FILES =	Makefile \
	fonted.c \
	doicons.c \
	display.c \
	bitops.c \
	fonted_defs.h \
	fonted_type.h \
	fonted_glbl.h

OBJECTS = obj.$(MACHINE)/fonted.o \
	  obj.$(MACHINE)/doicons.o \
	  obj.$(MACHINE)/display.o \
	  obj.$(MACHINE)/bitops.o

TARGET = obj.$(MACHINE)/fonted

MAKE = make
PRINT = print
TOUCH = touch
CC = $(CCOMP)
LD = $(CC)
RM = rm -f
MV = mv
CKASCII = ../../../ckascii/ckascii

CFLAGS = $(ECFLAGS) -I$(IM) -I$I -O
LDFLAGS = -n


#
# Compile the font editor.
#
$(TARGET): $(OBJECTS) \
	   $(LIBES)
	$(LD) $(LDFLAGS) $(OBJECTS) $(LIBES) -o $@

obj.$(MACHINE)/fonted.o: fonted.c \
			 $(IM)/mmr.h \
			 $I/dwinc.h \
			 $I/vg100io.h \
			 fonted_defs.h \
			 fonted_type.h \
			 fonted_glbl.h
	$(CC) -c $(CFLAGS) fonted.c
	$(MV) fonted.o $@

obj.$(MACHINE)/doicons.o: doicons.c \
			  $(IM)/mmr.h \
			  $I/dwinc.h \
			  $I/vg100io.h \
			  fonted_defs.h \
			  fonted_type.h \
			  fonted_glbl.h
	$(CC) -c $(CFLAGS) doicons.c
	$(MV) doicons.o $@

obj.$(MACHINE)/display.o: display.c \
			  $(IM)/mmr.h \
			  $I/dwinc.h \
			  $I/vg100io.h \
			  fonted_defs.h \
			  fonted_type.h \
			  fonted_glbl.h
	$(CC) -c $(CFLAGS) display.c
	$(MV) display.o $@

obj.$(MACHINE)/bitops.o: bitops.c \
			 $(IM)/mmr.h \
			 $I/dwinc.h \
			 $I/vg100io.h \
			 fonted_defs.h \
			 fonted_type.h \
			 fonted_glbl.h
	$(CC) -c $(CFLAGS) bitops.c
	$(MV) bitops.o $@

#
# Remove all object files.
#
cleanup:
	$(RM) $(TARGET) $(OBJECTS)

#
# Print all recently changed files.
#
print: $(FILES)
	$(PRINT) $?
	$(TOUCH) $@

#
# Remove the 'print' file.
#
pclean:
	$(RM) print

#
# Check that files are present.
#
.DEFAULT:
	@echo "\"$<\" is missing."

ckfiles: $(FILES)
	@echo "The \"`pwd`\" directory checked."

#
# Check ASCII files.
#
ascii:
	@$(CKASCII) $(FILES)
