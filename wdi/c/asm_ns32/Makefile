#
# Makefile to administrate the assembler code part of the WDI searchable
# library (NS32000 version).
#

Z = ../..
L = $Z/lib

FILES =	Makefile \
	$(ASRC)

ASRC =	ctof_ns32.s \
	ftoc_ns32.s \
	memfill_ns32.s \
	memcp_ns32.s

TARGET = $L/obj.$(MACHINE)/libwdi.a

ARFLAGS = r

AR = $(ARCHIVE)
AS = $(ASSEMBLER)
PRINT = print
TOUCH = touch
RM = rm -f
CKASCII = ../../../ckascii/ckascii


#
# Assemble the assembler code part of the WDI library.
#
.PRECIOUS: $(TARGET)

lib:	$(TARGET)(ctof_ns32.o) \
	$(TARGET)(ftoc_ns32.o) \
	$(TARGET)(memfill_ns32.o) \
	$(TARGET)(memcp_ns32.o)

.DEFAULT:
	@echo "\"$<\" is missing."

$(TARGET)(ctof_ns32.o):	   ctof_ns32.s
	$(AS) -o $% ctof_ns32.s
	$(AR) $(ARFLAGS) $@ $%
	$(RM) $%

$(TARGET)(ftoc_ns32.o):	   ftoc_ns32.s
	$(AS) -o $% ftoc_ns32.s
	$(AR) $(ARFLAGS) $@ $%
	$(RM) $%

$(TARGET)(memfill_ns32.o): memfill_ns32.s
	$(AS) -o $% memfill_ns32.s
	$(AR) $(ARFLAGS) $@ $%
	$(RM) $%

$(TARGET)(memcp_ns32.o): memcp_ns32.s
	$(AS) -o $% memcp_ns32.s
	$(AR) $(ARFLAGS) $@ $%
	$(RM) $%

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
