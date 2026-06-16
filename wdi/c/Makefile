#
# Makefile used to administrate all the parts of the WDI searchable library.
#

L = ../lib
H = ../h
I = ../include

FILES =	Makefile \
	$I/wdi.h \
	$I/wdidraw.h \
	$H/acrtc.h \
	$H/config.h \
	$H/defs.h \
	$H/macros.h \
	$H/types.h \
	$H/globals.h

TARGET = $L/obj.$(MACHINE)/libwdi.a

CD = cd
MAKE = make
RM = rm -f
PRINT = print
TOUCH = touch
CKASCII = ../../ckascii/ckascii

DFLAGS = -DASM

lib:
	$(CD) ext/wctrl ; $(MAKE) ARFLAGS=r DFLAGS="$(DFLAGS)" lib
	$(CD) ext/draw ; $(MAKE) ARFLAGS=r DFLAGS="$(DFLAGS)" lib
	$(CD) int ; $(MAKE) ARFLAGS=r DFLAGS="$(DFLAGS)" lib
	$(CD) ext/util ; $(MAKE) ARFLAGS=r DFLAGS="$(DFLAGS)" lib
	$(CD) asm_$(CPU) ; $(MAKE) ARFLAGS=r lib

qlib:
	$(CD) ext/wctrl ; $(MAKE) ARFLAGS=q DFLAGS="$(DFLAGS)" lib
	$(CD) ext/draw ; $(MAKE) ARFLAGS=q DFLAGS="$(DFLAGS)" lib
	$(CD) int ; $(MAKE) ARFLAGS=q DFLAGS="$(DFLAGS)" lib
	$(CD) ext/util ; $(MAKE) ARFLAGS=q DFLAGS="$(DFLAGS)" lib
	$(CD) asm_$(CPU) ; $(MAKE) ARFLAGS=q lib

wctrl:
	$(CD) ext/wctrl ; $(MAKE) ARFLAGS=r DFLAGS="$(DFLAGS)" lib

draw:
	$(CD) ext/draw ; $(MAKE) ARFLAGS=r DFLAGS="$(DFLAGS)" lib

intern:
	$(CD) int ; $(MAKE) ARFLAGS=r DFLAGS="$(DFLAGS)" lib

util:
	$(CD) ext/util ; $(MAKE) ARFLAGS=r DFLAGS="$(DFLAGS)" lib

asm:
	$(CD) asm_$(CPU) ; $(MAKE) ARFLAGS=r lib

printall:
	$(MAKE) print
	$(CD) ext/wctrl ; $(MAKE) print
	$(CD) ext/draw ; $(MAKE) print
	$(CD) int ; $(MAKE) print
	$(CD) ext/util ; $(MAKE) print
	$(CD) asm_m68k ; $(MAKE) print
	$(CD) asm_ns32 ; $(MAKE) print

print:	$(FILES)
	$(PRINT) $?
	$(TOUCH) $@

cleanup:
	$(RM) $(TARGET)

pcleanall:
	$(MAKE) pclean
	$(CD) ext/wctrl ; $(MAKE) pclean
	$(CD) ext/draw ; $(MAKE) pclean
	$(CD) int ; $(MAKE) pclean
	$(CD) ext/util ; $(MAKE) pclean
	$(CD) asm_m68k ; $(MAKE) pclean
	$(CD) asm_ns32 ; $(MAKE) pclean

pclean:
	$(RM) print

ckallfiles:
	@$(MAKE) ckfiles
	@$(CD) ext/wctrl ; $(MAKE) ckfiles
	@$(CD) ext/draw ; $(MAKE) ckfiles
	@$(CD) int ; $(MAKE) ckfiles
	@$(CD) ext/util ; $(MAKE) ckfiles
	@$(CD) asm_m68k ; $(MAKE) ckfiles
	@$(CD) asm_ns32 ; $(MAKE) ckfiles

ckfiles: $(FILES)
	@echo "The \"`pwd`\" directory checked."

allascii:
	$(MAKE) ascii
	$(CD) ext/wctrl ; $(MAKE) ascii
	$(CD) ext/draw ; $(MAKE) ascii
	$(CD) int ; $(MAKE) ascii
	$(CD) ext/util ; $(MAKE) ascii
	$(CD) asm_m68k ; $(MAKE) ascii
	$(CD) asm_ns32 ; $(MAKE) ascii

ascii:
	@$(CKASCII) $(FILES)
