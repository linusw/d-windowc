#
# Makefile to maintain the library containing routines to initialize and
# access the Hitachi HD63484 ACRTC graphic card.
#

H = ../h
I = ../include/vmehr1
L = ../lib

TARGET = $L/obj.$(MACHINE2)/libgcard.a

FILES =	Makefile \
	$(CSRC) \
	$H/defs.h \
	$H/structs.h \
	$I/grphcard.h

CSRC =	rdparam.c \
	addresses.c \
	grinit.c \
	paltbl.c \
	pal1col.c \
	acrtcinit.c \
	pan1.c \
	pan2.c \
	clrleds.c

OBJECTS = $(TARGET)(rdparam.o) \
	  $(TARGET)(addresses.o) \
	  $(TARGET)(grinit.o) \
	  $(TARGET)(paltbl.o) \
	  $(TARGET)(pal1col.o) \
	  $(TARGET)(acrtcinit.o) \
	  $(TARGET)(pan1.o) \
	  $(TARGET)(pan2.o) \
	  $(TARGET)(clrleds.o)

CFLAGS = $(ECFLAGS) $(DFLAGS) -I$I -O
ARFLAGS = r

CC = $(CCOMP)
AR = $(ARCHIVE)
PRINT = print
TOUCH = touch
RM = rm -f
CKASCII = ../../ckascii/ckascii


.DEFAULT:
	@echo "\"$<\" is missing."


#
# Compile the library.
#
compile:
	@$(MAKE) target_$(CPU2)

target_m68010:
	@$(MAKE) "DFLAGS=-DM68010" lib

target_m68020:
	@$(MAKE) "DFLAGS=-DM68020" lib

target_m68030:
	@$(MAKE) "DFLAGS=-DM68030" lib

target_ns32:
	@$(MAKE) "DFLAGS=-DNS32032" lib

.PRECIOUS: $(TARGET)

lib:	$(OBJECTS)


#
# Change built in rules.
#
.c.a:
	$(CC) -c $(CFLAGS) $*.c
	$(AR) $(ARFLAGS) $@ $%
	$(RM) $%

$(TARGET)(rdparam.o):	rdparam.c \
			$H/defs.h \
			$I/grphcard.h

$(TARGET)(addresses.o):	addresses.c \
			$H/defs.h \
			$H/structs.h \
			$I/grphcard.h

$(TARGET)(grinit.o):	grinit.c \
			$H/defs.h \
			$H/structs.h \
			$I/grphcard.h

$(TARGET)(paltbl.o):	paltbl.c \
			$H/defs.h \
			$H/structs.h

$(TARGET)(pal1col.o):	pal1col.c \
			$H/defs.h \
			$H/structs.h

$(TARGET)(acrtcinit.o):	acrtcinit.c \
			$H/defs.h \
			$H/structs.h \
			$I/grphcard.h

$(TARGET)(pan1.o):	pan1.c \
			$H/defs.h \
			$H/structs.h \
			$I/grphcard.h

$(TARGET)(pan2.o):	pan2.c \
			$H/defs.h \
			$H/structs.h \
			$I/grphcard.h

$(TARGET)(clrleds.o):	clrleds.c \
			$H/defs.h \
			$H/structs.h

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
	$(RM) $(TARGET)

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
# Check all ASCII files.
#
ascii:
	@$(CKASCII) $(FILES)
