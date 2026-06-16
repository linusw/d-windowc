#
# Makefile for the DataColorII Hardcopy interface
#

I = 
LIBES = 

FILES =	Makefile \
	b3150.c

MAKE = make
PRINT = print
TOUCH = touch
CC = $(CCOMP)
RM = rm -f
CKASCII = ../../../ckascii/ckascii

CFLAGS = $(ECFLAGS) -O


#
# Compile the window multiplexor.
#
obj.$(MACHINE)/b3150:	b3150.c 
	$(CC) $(CFLAGS) b3150.c $(LIBES) -o $@

#
# Remove all object files.
#
cleanup:
	$(RM) obj.$(MACHINE)/b3150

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
