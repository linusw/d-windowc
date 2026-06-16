#
# Makefile to administrate the assembler code part of the WDI searchable
# library (M68000 version).
#

Z = ../..
L = $Z/lib

FILES =	Makefile \
	$(ASRC)

ASRC =	memfill_m68k.s \
	ctof_m68k.s \
	ftoc_m68k.s \
	memcp_m68k.s

TARGET = $L/obj.$(MACHINE)/libwdi.a

ARFLAGS = r

AR = $(ARCHIVE)
AS = $(ASSEMBLER)
PRINT = print
TOUCH = touch
RM = rm -f
CKASCII = ../../../ckascii/ckascii


#
# Compile the assembler part of the WDI library.
#
.PRECIOUS: $(TARGET)

lib:	$(TARGET)(memfill_m68k.o) \
	$(TARGET)(ctof_m68k.o) \
	$(TARGET)(ftoc_m68k.o) \
	$(TARGET)(memcp_m68k.o)

.DEFAULT:
	@echo "\"$<\" is missing."

$(TARGET)(memfill_m68k.o): memfill_m68k.s
	$(AS) -o $% memfill_m68k.s
	$(AR) $(ARFLAGS) $@ $%
	$(RM) $%

$(TARGET)(ctof_m68k.o):	ctof_m68k.s
	$(AS) -o $% ctof_m68k.s
	$(AR) $(ARFLAGS) $@ $%
	$(RM) $%

$(TARGET)(ftoc_m68k.o):	ftoc_m68k.s
	$(AS) -o $% ftoc_m68k.s
	$(AR) $(ARFLAGS) $@ $%
	$(RM) $%

$(TARGET)(memcp_m68k.o): memcp_m68k.s
	$(AS) -o $% memcp_m68k.s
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
