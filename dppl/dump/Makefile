#
# Makefile to administrate the DPPL dump programs.
#

C = ../h

FILES =	Makefile \
	odump.c \
	edump.c

TARGETS = obj.$(MACHINE)/odump \
	  obj.$(MACHINE)/edump

CC = $(CCOMP)
CFLAGS = $(ECFLAGS) -O -I$C -n
PRINT = print
TOUCH = touch
RM = rm -f
CKASCII = ../../ckascii/ckascii


.DEFAULT:
	@echo "\"$<\" is missing."


#
# Compile the dump programs.
#
compile: $(TARGETS)

obj.$(MACHINE)/odump:	odump.c \
			$C/picture.h
	$(CC) $(CFLAGS) odump.c -o $@

obj.$(MACHINE)/edump:	edump.c \
			$C/picture.h
	$(CC) $(CFLAGS) edump.c -o $@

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
	$(RM) $(TARGETS)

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
