#
# Makefile for the special DataColorII init
#

I = 
LIBES =

FILES =	Makefile \
	init.c

MAKE = make
PRINT = print
TOUCH = touch
CC = $(CCOMP)
RM = rm -f
CKASCII = ../../../ckascii/ckascii

CFLAGS = $(ECFLAGS) -O


#
# Compile the init program
#
obj.$(MACHINE)/init:	init.c
	$(CC) $(CFLAGS) init.c -o $@

#
# Remove all object files.
#
cleanup:
	$(RM) obj.$(MACHINE)/init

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
