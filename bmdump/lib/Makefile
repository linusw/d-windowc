#
# Makefile to administrate the part of the D-WindowC library containing
# routines to access the D-WindowC handler using file descriptors.
#

I = ../include

FILES =	Makefile \
	$(CSRC)

CSRC =	biostat.c \
	biodump.c

TARGET = obj.$(MACHINE)/libbmap.a

CFLAGS = $(ECFLAGS) -O -I$I

CC = $(CCOMP)
AR = $(ARCHIVE)
ARFLAGS = r
PRINT = print
TOUCH = touch
RM = rm -f
CKASCII = ../../ckascii/ckascii


#
# Compile the library.
#
.PRECIOUS: $(TARGET)

lib:	$(TARGET)(biostat.o) \
	$(TARGET)(biodump.o)

.DEFAULT:
	@echo "\"$<\" is missing."

#
# Change built in rules.
#
.c.a:
	$(CC) -c $(CFLAGS) $*.c
	$(AR) $(ARFLAGS) $@ $%
	$(RM) $%

$(TARGET)(biostat.o):	biostat.c \
			$I/bmapdump.h

$(TARGET)(biodump.o):	biodump.c \
			$I/bmapdump.h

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
# Remove object files.
#
cleanup:
	$(RM) $(TARGET)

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
