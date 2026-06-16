#
# Makefile to administrate the Interactive Picture Building program.
#

H = ../h
V = ../../../dwinc/include/dwinc
P = ../../h
LP = ../../dpi/lib/obj.$(MACHINE)
LC = ../../../comlib/obj.$(MACHINE)
LM = ../../../mmr/lib/obj.$(MACHINE)

FILES =	Makefile \
	$(CSRC) \
	$H/display.h \
	$H/draw.h \
	$H/icon.h \
	$H/defs.h \
	$H/structs.h \
	$H/globals.h

CSRC =	main.c \
	subpicture.c \
	window.c \
	draw.c \
	build.c \
	usersupplied.c

OBJECTS = obj.$(MACHINE)/main.o \
	  obj.$(MACHINE)/subpicture.o \
	  obj.$(MACHINE)/window.o \
	  obj.$(MACHINE)/draw.o \
	  obj.$(MACHINE)/build.o \
	  obj.$(MACHINE)/usersupplied.o

TARGET = obj.$(MACHINE)/ipb

CC = $(CCOMP)
DFLAGS =
CFLAGS = $(ECFLAGS) $(DFLAGS) -I$V -I$P -O
LD = $(CC)
LDFLAGS = -n
LIBES = $(LP)/pocilib.o $(LC)/libcommon.a $(LM)/libmmr.a -lm
PRINT = print
TOUCH = touch
RM = rm -f
MV = mv
CKASCII = ../../../ckascii/ckascii


.DEFAULT:
	@echo "\"$<\" is missing."


#
# Compile and link the Interactive Picture Building program.
#
$(TARGET):	$(OBJECTS) \
		$(LP)/pocilib.o \
		$(LC)/libcommon.a \
		$(LM)/libmmr.a
	$(LD) $(LDFLAGS) $(OBJECTS) $(LIBES) -o $@

obj.$(MACHINE)/main.o:		main.c \
				$V/dwinc.h \
				$P/picture.h \
				$H/display.h \
				$H/draw.h \
				$H/icon.h \
				$H/defs.h \
				$H/structs.h \
				$H/globals.h
	$(CC) -c $(CFLAGS) main.c
	$(MV) main.o $@

obj.$(MACHINE)/subpicture.o:	subpicture.c \
				$V/dwinc.h \
				$P/picture.h \
				$H/draw.h \
				$H/defs.h \
				$H/structs.h \
				$H/globals.h
	$(CC) -c $(CFLAGS) subpicture.c
	$(MV) subpicture.o $@

obj.$(MACHINE)/window.o:	window.c \
				$V/dwinc.h \
				$V/dwincmac.h \
				$H/display.h \
				$H/icon.h \
				$H/defs.h \
				$H/structs.h \
				$H/globals.h
	$(CC) -c $(CFLAGS) window.c
	$(MV) window.o $@

obj.$(MACHINE)/draw.o:		draw.c \
				$V/dwinc.h \
				$P/picture.h \
				$H/display.h \
				$H/draw.h \
				$H/icon.h \
				$H/defs.h \
				$H/structs.h \
				$H/globals.h
	$(CC) -c $(CFLAGS) draw.c
	$(MV) draw.o $@

obj.$(MACHINE)/build.o:		build.c \
				$V/dwinc.h \
				$P/picture.h \
				$H/display.h \
				$H/draw.h \
				$H/icon.h \
				$H/defs.h \
				$H/structs.h \
				$H/globals.h
	$(CC) -c $(CFLAGS) build.c
	$(MV) build.o $@

obj.$(MACHINE)/usersupplied.o:	usersupplied.c \
				$V/dwinc.h \
				$H/defs.h \
				$H/structs.h \
				$H/globals.h
	$(CC) -c $(CFLAGS) usersupplied.c
	$(MV) usersupplied.o $@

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
