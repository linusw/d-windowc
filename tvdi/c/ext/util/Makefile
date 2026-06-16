#
# Makefile to administrate the Utility Functions part of the TVDI searchable
# library.
#

Z = ../../..
H = $Z/h
L = $Z/lib

FILES =	Makefile \
	$(CSRC)

CSRC =	cpmem.c

TARGET = $L/obj.$(MACHINE)/libtvdi.a

DFLAGS =
CFLAGS = $(ECFLAGS) -O $(DFLAGS)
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

$(TARGET)(cpmem.o):	cpmem.c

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
