#
# Makefile to administrate the bitmap dump commands.
#

I = ../include
L = ../lib

FILES =	Makefile \
	$(CSRC)

CSRC =	bmread.c

BMLIB = $L/obj.$(MACHINE)/libbmap.a

TARGETS = obj.$(MACHINE)/bmread

CC = $(CCOMP)
CFLAGS = $(ECFLAGS) -O -n -I$(I)
PRINT = print
TOUCH = touch
RM = rm -f
CKASCII = ../../ckascii/ckascii

.DEFAULT:
	@echo "\"$<\" is missing."

#
# Compile and link the commands.
#
compile:	$(TARGETS)

obj.$(MACHINE)/bmread:	bmread.c \
			$I/bmapdump.h \
			$(BMLIB)
	$(CC) $(CFLAGS) bmread.c $(BMLIB) -o $@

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
