#
# Makefile to administrate the part of the D-WindowC library containing
# routines to access the D-WindowC handler using file descriptors.
#

I = ../../include/dwinc

FILES =	Makefile \
	$(CSRC)

CSRC =	wopen.c

TARGET = ../lib/obj.$(MACHINE)/libdwinc.a

CFLAGS = $(ECFLAGS) -O -I$I

CC = $(CCOMP)
AR = $(ARCHIVE)
ARFLAGS = r
PRINT = print
TOUCH = touch
RM = rm -f
CKASCII = ../../../ckascii/ckascii


#
# Compile the library.
#
.PRECIOUS: $(TARGET)

lib:	$(TARGET)(wopen.o)

.DEFAULT:
	@echo "\"$<\" is missing."

#
# Change built in rules.
#
.c.a:
	$(CC) -c $(CFLAGS) $*.c
	$(AR) $(ARFLAGS) $@ $%
	$(RM) $%

$(TARGET)(wopen.o):	wopen.c \
			$I/dwinc.h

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
