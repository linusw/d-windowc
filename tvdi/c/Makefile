#
# Makefile used to administrate all the parts of the TVDI searchable library.
#

L = ../lib
H = ../h
I = ../include/vmehr1

FILES =	Makefile \
	$I/tvdi.h \
	$I/tvdidraw.h \
	$H/acrtc.h \
	$H/config.h \
	$H/defs.h \
	$H/types.h \
	$H/globals.h

TARGET = $L/obj.$(MACHINE)/libtvdi.a

CD = cd
MAKE = make
RM = rm -f
PRINT = print
TOUCH = touch
CKASCII = ../../ckascii/ckascii

DFLAGS = -DBLINK -DASM

lib:
	$(CD) ext/tctrl ; $(MAKE) ARFLAGS=r DFLAGS="$(DFLAGS)" lib
	$(CD) ext/draw ; $(MAKE) ARFLAGS=r DFLAGS="$(DFLAGS)" lib
	$(CD) int ; $(MAKE) ARFLAGS=r DFLAGS="$(DFLAGS)" lib
	$(CD) ext/util ; $(MAKE) ARFLAGS=r DFLAGS="$(DFLAGS)" lib

qlib:
	$(CD) ext/tctrl ; $(MAKE) ARFLAGS=q DFLAGS="$(DFLAGS)" lib
	$(CD) ext/draw ; $(MAKE) ARFLAGS=q DFLAGS="$(DFLAGS)" lib
	$(CD) int ; $(MAKE) ARFLAGS=q DFLAGS="$(DFLAGS)" lib
	$(CD) ext/util ; $(MAKE) ARFLAGS=q DFLAGS="$(DFLAGS)" lib

tctrl:
	$(CD) ext/tctrl ; $(MAKE) ARFLAGS=r DFLAGS="$(DFLAGS)" lib

draw:
	$(CD) ext/draw ; $(MAKE) ARFLAGS=r DFLAGS="$(DFLAGS)" lib

intern:
	$(CD) int ; $(MAKE) ARFLAGS=r DFLAGS="$(DFLAGS)" lib

util:
	$(CD) ext/util ; $(MAKE) ARFLAGS=r DFLAGS="$(DFLAGS)" lib

printall:
	$(MAKE) print
	$(CD) ext/tctrl ; $(MAKE) print
	$(CD) ext/draw ; $(MAKE) print
	$(CD) int ; $(MAKE) print
	$(CD) ext/util ; $(MAKE) print

print:	$(FILES)
	$(PRINT) $?
	$(TOUCH) $@

cleanup:
	$(RM) $(TARGET)

pcleanall:
	$(MAKE) pclean
	$(CD) ext/tctrl ; $(MAKE) pclean
	$(CD) ext/draw ; $(MAKE) pclean
	$(CD) int ; $(MAKE) pclean
	$(CD) ext/util ; $(MAKE) pclean

pclean:
	$(RM) print

ckallfiles:
	@$(MAKE) ckfiles
	@$(CD) ext/tctrl ; $(MAKE) ckfiles
	@$(CD) ext/draw ; $(MAKE) ckfiles
	@$(CD) int ; $(MAKE) ckfiles
	@$(CD) ext/util ; $(MAKE) ckfiles

ckfiles: $(FILES)
	@echo "The \"`pwd`\" directory checked."

allascii:
	$(MAKE) ascii
	$(CD) ext/tctrl ; $(MAKE) ascii
	$(CD) ext/draw ; $(MAKE) ascii
	$(CD) int ; $(MAKE) ascii
	$(CD) ext/util ; $(MAKE) ascii

ascii:
	@$(CKASCII) $(FILES)
