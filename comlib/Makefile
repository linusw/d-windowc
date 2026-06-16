#
# Makefile to maintain the library of routines common to several of the
# programs in ISG90.
#

FILES =	Makefile \
	$(CSRC)

CSRC =	sformat.c

TARGET = obj.$(MACHINE)/libcommon.a

OBJECTS = $(TARGET)(sformat.o)

CFLAGS = $(ECFLAGS) -O
ARFLAGS = r

CC = $(CCOMP)
AR = $(ARCHIVE)
PRINT = print
TOUCH = touch
RM = rm -f
CKASCII = ../ckascii/ckascii


.DEFAULT:
	@echo "\"$<\" is missing."


#
# Compile the library.
#
.PRECIOUS: $(TARGET)

lib:	$(OBJECTS)

#
# Change built in rules.
#
.c.a:
	$(CC) -c $(CFLAGS) $*.c
	$(AR) $(ARFLAGS) $@ $%
	$(RM) $%

$(TARGET)(sformat.o):	sformat.c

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
	$(RM) $(TARGET)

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
# Check all ASCII files.
#
ascii:
	@$(CKASCII) $(FILES)
