#
# Makefile to administrate the D-WindowC window handler and the handler
# with an integrated Picture Interpreter.
#

INCLUDE = ../../include
I = $(INCLUDE)/dwinc
DNIX = $(INCLUDE)/dnix
H = ../h

#
# These macro specifies if we are using a prototype version of the MMR library
# or not.
# If we want to use prototypes (which produces more efficient code), define
# the macros as:
#
#	IM = ../../../mmr/include/vmehr1_proto
#	LIBMMR = ../../../mmr/lib/obj.$(MACHINE)/libPmmr.a
#
# otherwise define them as:
#
#	IM = ../../../mmr/include/vmehr1
#	LIBMMR = ../../../mmr/lib/obj.$(MACHINE)/libmmr.a
#
IM = ../../../mmr/include/vmehr1_proto
LIBMMR = ../../../mmr/lib/obj.$(MACHINE)/libPmmr.a

FILES =	Makefile \
	Makecc \
	Makecc_dc \
	Makecc_p \
	$(CSRC) \
	$I/com_mem.h \
	$I/adm3a.h \
	$I/dwinc.h \
	$I/dwincmac.h \
	$(DNIX)/flash.h \
	$H/keyboard.h \
	$H/config.h \
	$H/terminal.h \
	$H/vg100defs.h \
	$H/tektronix.h \
	$H/adm3adefs.h \
	$H/dc2defs.h \
	$H/defs.h \
	$H/version.h \
	$H/termtypes.h \
	$H/structs.h \
	$H/globals.h \
	$H/dnixmacros.h \
	$H/primitives.h \
	$H/undefs.h

CSRC =	main.c \
	requests.c \
	rqstsupport.c \
	vt100_1.c \
	vt100_2.c \
	tek4105.c \
	tek4105p.c \
	tek4105a1.c \
	tek4105a2.c \
	tek4105s.c \
	tek4105ansi.c \
	adm3a.c \
	datacolor.c \
	termsupport.c \
	keyboard.c \
	usersupplied.c \
	pictsupport.c


PRINT = print
TOUCH = touch
RM = rm -f
CKASCII = ../../../ckascii/ckascii


.DEFAULT:
	@echo "\"$<\" is missing."


#
# Compile and link the window handler.
#
compile:
	@$(MAKE) -f Makecc "IM=$(IM)" "LIBMMR=$(LIBMMR)"

#
# Compile and link the window handler containing the DataColor emulator.
#
dcompile:
	@$(MAKE) -f Makecc_dc "IM=$(IM)" "LIBMMR=$(LIBMMR)"

#
# Compile and link the window handler with integrated Picture Interpreter.
#
pcompile:
	@$(MAKE) -f Makecc_p "IM=$(IM)" "LIBMMR=$(LIBMMR)"

#
# Compile and link all versions of the window handler.
#
all:
	@$(MAKE) -f Makecc "IM=$(IM)" "LIBMMR=$(LIBMMR)"
	@$(MAKE) -f Makecc_dc "IM=$(IM)" "LIBMMR=$(LIBMMR)"
	@$(MAKE) -f Makecc_p "IM=$(IM)" "LIBMMR=$(LIBMMR)"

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
	@$(MAKE) -f Makecc cleanup
	@$(MAKE) -f Makecc_dc cleanup
	@$(MAKE) -f Makecc_p cleanup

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
