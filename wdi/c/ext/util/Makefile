#
# Makefile to administrate the Utility Functions part of the WDI searchable
# library.
#

Z = ../../..
I = $Z/include
H = $Z/h
L = $Z/lib

FILES =	Makefile \
	$(CSRC)

CSRC =	cpmem.c

TARGET = $L/obj.$(MACHINE)/libwdi.a

DFLAGS = -DASM

CFLAGS = $(ECFLAGS) -O -I$I -I$Z $(DFLAGS)
ARFLAGS = r

CC = $(CCOMP)
AR = $(ARCHIVE)
PRINT = print
TOUCH = touch
RM = rm -f
CKASCII = ../../../../ckascii/ckascii


#
# Compile the Utility Functions part of the WDI library.
#
.PRECIOUS: $(TARGET)

lib:	$(TARGET)(cpmem.o)

#
# Change built in rules.
#
.c.a:
	$(CC) -c $(CFLAGS) $*.c
	$(AR) $(ARFLAGS) $@ $%
	$(RM) $%

$(TARGET)(cpmem.o):	cpmem.c \
			$I/wdi.h

.DEFAULT:
	@echo "\"$<\" is missing."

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
# Check that all files are present.
#
ckfiles: $(FILES)
	@echo "The \"`pwd`\" directory checked."

#
# Check ASCII files.
#
ascii:
	@$(CKASCII) $(FILES)
