#
# Makefile for the window shell - wsh.
#

H = ../h
I = ../../include/dwinc

FILES =	Makefile \
	wsh.c \
	wsh_defs.h \
	wsh_glbl.h \
	$H/language.h \
	$H/wsh.h

MAKE = make
PRINT = print
TOUCH = touch
CC = $(CCOMP)
RM = rm -f
CKASCII = ../../../ckascii/ckascii

CFLAGS = $(ECFLAGS) -O -n -I$I


#
# Compile the window shell.
#
obj.$(MACHINE)/wsh:	wsh.c \
			$I/dwinc.h \
			$I/dwincmac.h \
			$H/wsh.h \
			wsh_defs.h \
			wsh_glbl.h
	$(CC) $(CFLAGS) wsh.c -o $@

#
# Remove all object files.
#
cleanup:
	$(RM) obj.$(MACHINE)/wsh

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
