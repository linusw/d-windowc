#
# Makefile to administrate the DPPL compiler.
#

H = ../h
C = ../../h

FILES =	Makefile \
	main.c \
	parser.y \
	tokens.c \
	parsesupport.c \
	makecode.c \
	interface.c \
	$H/defs.h \
	$H/types.h \
	$H/macros.h \
	$H/globals.h \
	$H/rword.h \
	$C/picture.h


YACCSRC = obj.$(MACHINE)/parser.c
YACCOUT = y.tab.c
YACCHSRC = obj.$(MACHINE)/parser.h
YACCHOUT = y.tab.h

OBJECTS = obj.$(MACHINE)/parser.o \
	  obj.$(MACHINE)/main.o \
	  obj.$(MACHINE)/tokens.o \
	  obj.$(MACHINE)/parsesupport.o \
	  obj.$(MACHINE)/makecode.o \
	  obj.$(MACHINE)/interface.o

TARGET = obj.$(MACHINE)/dpc

YACC = $(YACCNM) -d
CC = $(CCOMP)
CFLAGS = $(ECFLAGS) -O -I$C
# CFLAGS = $(ECFLAGS) -O -DPDEBUG -I$C
LD = $(CC)
LDFLAGS = -n
LIBES = -lm
PRINT = print
TOUCH = touch
RM = rm -f
MV = mv
LN = ln
CKASCII = ../../../ckascii/ckascii


.DEFAULT:
	@echo "\"$<\" is missing."


#
# Compile and link the DPPL compiler.
#
$(TARGET):	$(OBJECTS)
	$(LD) $(LDFLAGS) $(OBJECTS) $(LIBES) -o $@

obj.$(MACHINE)/parser.o:	$(YACCSRC) \
				$C/picture.h \
				$H/defs.h \
				$H/types.h \
				$H/globals.h
	$(LN) $(YACCSRC) parser.c
	$(LN) $(YACCHSRC) parser.h
	$(CC) -c $(CFLAGS) parser.c
	$(RM) parser.c parser.h
	$(MV) parser.o $@

$(YACCSRC):	parser.y
	$(YACC) parser.y
	$(MV) $(YACCOUT) $@
	$(MV) $(YACCHOUT) $(YACCHSRC)

obj.$(MACHINE)/main.o:		main.c \
				$C/picture.h \
				$H/defs.h \
				$H/types.h \
				$H/globals.h \
				parser.y \
				$(YACCHSRC) \
				$H/rword.h
	$(LN) $(YACCHSRC) parser.h
	$(CC) -c $(CFLAGS) main.c
	$(RM) parser.h
	$(MV) main.o $@

obj.$(MACHINE)/tokens.o:	tokens.c \
				$C/picture.h \
				$H/defs.h \
				$H/types.h \
				$H/globals.h \
				parser.y \
				$(YACCHSRC)
	$(LN) $(YACCHSRC) parser.h
	$(CC) -c $(CFLAGS) tokens.c
	$(RM) parser.h
	$(MV) tokens.o $@

obj.$(MACHINE)/parsesupport.o:	parsesupport.c \
				$C/picture.h \
				$H/defs.h \
				$H/types.h \
				$H/macros.h \
				$H/globals.h
	$(CC) -c $(CFLAGS) parsesupport.c
	$(MV) parsesupport.o $@

obj.$(MACHINE)/makecode.o:	makecode.c \
				$C/picture.h \
				$H/defs.h \
				$H/types.h \
				$H/globals.h
	$(CC) -c $(CFLAGS) makecode.c
	$(MV) makecode.o $@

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
# Clean up.
#
cleanup:
	$(RM) $(TARGET) $(OBJECTS) $(YACCSRC) $(YACCHSRC)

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
