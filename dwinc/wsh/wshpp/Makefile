#
# Makefile for the window shell preprocessor - wshpp.
#

H = ../h
I = ../../include/dwinc

FILES =	Makefile \
	wshpp1.c \
	wshpp2.c \
	wshpp3.c \
	expression.y \
	wshpp_file.c \
	wshpp_defs.h \
	wshpp_type.h \
	wshpp_glbl.h

YACCSRC = obj.$(MACHINE)/expression.c
YACCOUT = y.tab.c

OBJECTS = obj.$(MACHINE)/wshpp1.o \
	  obj.$(MACHINE)/wshpp2.o \
	  obj.$(MACHINE)/wshpp3.o \
	  obj.$(MACHINE)/expression.o \
	  obj.$(MACHINE)/wshpp_file.o

TARGET = obj.$(MACHINE)/wshpp

YACC = $(YACCNM)
MV = mv
PRINT = print
TOUCH = touch
RM = rm -f
CFLAGS = $(ECFLAGS) -O -I$I
CC = $(CCOMP)
LDFLAGS = -n
LD = $(CC)
LN = ln
CKASCII = ../../../ckascii/ckascii


#
# Compile the window shell preprocessor.
#
$(TARGET): $(OBJECTS)
	$(LD) $(LDFLAGS) $(OBJECTS) -o $@

obj.$(MACHINE)/wshpp1.o:	wshpp1.c \
				$I/dwinc.h \
				$H/language.h \
				$H/wsh.h \
				wshpp_defs.h \
				wshpp_type.h \
				wshpp_glbl.h
	$(CC) -c $(CFLAGS) wshpp1.c
	$(MV) wshpp1.o $@

obj.$(MACHINE)/wshpp2.o:	wshpp2.c \
				$I/dwinc.h \
				$I/adm3a.h \
				$H/language.h \
				$H/wsh.h \
				wshpp_defs.h \
				wshpp_type.h \
				wshpp_glbl.h
	$(CC) -c $(CFLAGS) wshpp2.c
	$(MV) wshpp2.o $@

obj.$(MACHINE)/wshpp3.o:	wshpp3.c \
				$I/dwinc.h \
				$H/language.h \
				$H/wsh.h \
				wshpp_defs.h \
				wshpp_type.h \
				wshpp_glbl.h
	$(CC) -c $(CFLAGS) wshpp3.c
	$(MV) wshpp3.o $@

obj.$(MACHINE)/expression.o:	$(YACCSRC) \
				$I/dwinc.h \
				$H/wsh.h \
				wshpp_defs.h \
				wshpp_type.h \
				wshpp_glbl.h
	$(LN) $(YACCSRC) expression.c
	$(CC) -c $(CFLAGS) expression.c
	$(MV) expression.o $@
	$(RM) expression.c

$(YACCSRC):			expression.y
	$(YACC) expression.y
	$(MV) $(YACCOUT) $@

obj.$(MACHINE)/wshpp_file.o:	wshpp_file.c \
				$I/dwinc.h \
				$H/wsh.h \
				wshpp_defs.h \
				wshpp_type.h \
				wshpp_glbl.h
	$(CC) -c $(CFLAGS) wshpp_file.c
	$(MV) wshpp_file.o $@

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
# Remove all object files.
#
cleanup:
	$(RM) $(YACCSRC) $(OBJECTS) $(TARGET)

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
