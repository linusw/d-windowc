#
# Makefile to administrate the drawing part of the WDI searchable library.
#

Z = ../../..
I = $Z/include
H = $Z/h
L = $Z/lib

#
# This macro specifies if we are using a prototype version of the MMR library
# or not.
# If we want to use prototypes (which produces more efficient code), define
# the macro as:
#
#	IM = $Z/../mmr/include/vmehr1_proto
#
# otherwise define it as:
#
#	IM = $Z/../mmr/include/vmehr1
#
IM = $Z/../mmr/include/vmehr1_proto

#DFLAGS = -DASM -DSCA
DFLAGS = -DASM

FILES =	Makefile \
	$(CSRC)

CSRC =	swrit.c \
	gswrit.c \
	winscroll.c \
	mvscur.c \
	gscur.c \
	sgincr.c \
	symcol.c \
	srot.c \
	ulinonoff.c \
	scuronoff.c \
	sblinkonoff.c \
	sgchange.c \
	gmouse.c \
	haircross.c \
	ghcross.c \
	onmp.c \
	offmp.c \
	dot.c \
	cdot.c \
	getdot.c \
	line.c \
	cline.c \
	rect.c \
	polyl.c \
	polyg.c \
	fcirc.c \
	circ.c \
	ellip.c \
	arc.c \
	larc.c \
	earc.c \
	polyfill.c \
	fill.c \
	cfill.c \
	paint.c \
	pxwrite.c \
	clrall.c \
	clear.c \
	eponoff.c \
	bplanes.c \
	sparea.c \
	scpp.c \
	sopmode.c \
	scolmode.c \
	smodes.c \
	sbcolor.c \
	sfcolor.c \
	scolrs.c \
	invmsk.c \
	sccmp.c \
	scarea.c \
	pattern.c

TARGET = $L/obj.$(MACHINE)/libwdi.a

CFLAGS = $(ECFLAGS) -O -I$(IM) -I$I -I$Z $(DFLAGS)
ARFLAGS = r

CC = $(CCOMP)
AR = $(ARCHIVE)
PRINT = print
TOUCH = touch
RM = rm -f
CKASCII = ../../../../ckascii/ckascii


#
# Compile the drawing part of the WDI library.
#
.PRECIOUS: $(TARGET)

lib:	$(TARGET)(swrit.o) \
	$(TARGET)(gswrit.o) \
	$(TARGET)(winscroll.o) \
	$(TARGET)(mvscur.o) \
	$(TARGET)(gscur.o) \
	$(TARGET)(sgincr.o) \
	$(TARGET)(symcol.o) \
	$(TARGET)(srot.o) \
	$(TARGET)(ulinonoff.o) \
	$(TARGET)(scuronoff.o) \
	$(TARGET)(sblinkonoff.o) \
	$(TARGET)(sgchange.o) \
	$(TARGET)(gmouse.o) \
	$(TARGET)(haircross.o) \
	$(TARGET)(ghcross.o) \
	$(TARGET)(onmp.o) \
	$(TARGET)(offmp.o) \
	$(TARGET)(dot.o) \
	$(TARGET)(cdot.o) \
	$(TARGET)(getdot.o) \
	$(TARGET)(line.o) \
	$(TARGET)(cline.o) \
	$(TARGET)(rect.o) \
	$(TARGET)(polyl.o) \
	$(TARGET)(polyg.o) \
	$(TARGET)(fcirc.o) \
	$(TARGET)(circ.o) \
	$(TARGET)(ellip.o) \
	$(TARGET)(arc.o) \
	$(TARGET)(larc.o) \
	$(TARGET)(earc.o) \
	$(TARGET)(polyfill.o) \
	$(TARGET)(fill.o) \
	$(TARGET)(cfill.o) \
	$(TARGET)(paint.o) \
	$(TARGET)(pxwrite.o) \
	$(TARGET)(clrall.o) \
	$(TARGET)(clear.o) \
	$(TARGET)(eponoff.o) \
	$(TARGET)(bplanes.o) \
	$(TARGET)(sparea.o) \
	$(TARGET)(scpp.o) \
	$(TARGET)(sopmode.o) \
	$(TARGET)(scolmode.o) \
	$(TARGET)(smodes.o) \
	$(TARGET)(sbcolor.o) \
	$(TARGET)(sfcolor.o) \
	$(TARGET)(scolrs.o) \
	$(TARGET)(invmsk.o) \
	$(TARGET)(sccmp.o) \
	$(TARGET)(scarea.o) \
	$(TARGET)(pattern.o)

.DEFAULT:
	@echo "\"$<\" is missing."

#
# Change built in rules.
#
.c.a:
	$(CC) -c $(CFLAGS) $*.c
	$(AR) $(ARFLAGS) $@ $%
	$(RM) $%

$(TARGET)(swrit.o):	swrit.c \
			$(IM)/mmr.h \
			$I/wdi.h \
			$I/wdidraw.h \
			$H/acrtc.h \
			$H/config.h \
			$H/defs.h \
			$H/types.h \
			$H/globals.h

$(TARGET)(gswrit.o):	gswrit.c \
			$(IM)/mmr.h \
			$I/wdi.h \
			$I/wdidraw.h \
			$H/acrtc.h \
			$H/config.h \
			$H/defs.h \
			$H/types.h \
			$H/globals.h

$(TARGET)(winscroll.o):	winscroll.c \
			$(IM)/mmr.h \
			$I/wdi.h \
			$I/wdidraw.h \
			$H/acrtc.h \
			$H/config.h \
			$H/defs.h \
			$H/types.h \
			$H/globals.h

$(TARGET)(mvscur.o):	mvscur.c \
			$I/wdi.h \
			$I/wdidraw.h \
			$H/defs.h \
			$H/types.h \
			$H/globals.h

$(TARGET)(gscur.o):	gscur.c \
			$I/wdi.h \
			$I/wdidraw.h \
			$H/defs.h \
			$H/types.h \
			$H/globals.h

$(TARGET)(sgincr.o):	sgincr.c \
			$I/wdi.h \
			$I/wdidraw.h \
			$H/defs.h \
			$H/types.h \
			$H/globals.h

$(TARGET)(symcol.o):	symcol.c \
			$I/wdi.h \
			$I/wdidraw.h \
			$H/defs.h \
			$H/types.h \
			$H/globals.h

$(TARGET)(srot.o):	srot.c \
			$I/wdi.h \
			$I/wdidraw.h \
			$H/acrtc.h \
			$H/defs.h \
			$H/types.h \
			$H/globals.h

$(TARGET)(ulinonoff.o):	ulinonoff.c \
			$I/wdi.h \
			$I/wdidraw.h \
			$H/defs.h \
			$H/types.h \
			$H/globals.h

$(TARGET)(scuronoff.o):	scuronoff.c \
			$I/wdi.h \
			$I/wdidraw.h \
			$H/defs.h \
			$H/types.h \
			$H/globals.h

$(TARGET)(sblinkonoff.o): sblinkonoff.c \
			  $I/wdi.h \
			  $I/wdidraw.h \
			  $H/defs.h \
			  $H/types.h \
			  $H/globals.h

$(TARGET)(sgchange.o):	sgchange.c \
			$(IM)/mmr.h \
			$I/wdi.h \
			$I/wdidraw.h \
			$H/acrtc.h \
			$H/defs.h \
			$H/types.h \
			$H/globals.h

$(TARGET)(gmouse.o):	gmouse.c \
			$I/wdi.h \
			$I/wdidraw.h \
			$H/defs.h \
			$H/types.h \
			$H/globals.h

$(TARGET)(haircross.o):	haircross.c \
			$I/wdi.h \
			$I/wdidraw.h \
			$H/defs.h \
			$H/types.h \
			$H/globals.h

$(TARGET)(ghcross.o):	ghcross.c \
			$I/wdi.h \
			$I/wdidraw.h \
			$H/defs.h \
			$H/types.h \
			$H/globals.h

$(TARGET)(onmp.o):	onmp.c \
			$I/wdi.h \
			$I/wdidraw.h \
			$H/defs.h \
			$H/types.h \
			$H/globals.h

$(TARGET)(offmp.o):	offmp.c \
			$I/wdi.h \
			$I/wdidraw.h \
			$H/defs.h \
			$H/types.h \
			$H/globals.h

$(TARGET)(dot.o):	dot.c \
			$I/wdi.h \
			$I/wdidraw.h \
			$H/acrtc.h \
			$H/config.h \
			$H/defs.h \
			$H/types.h \
			$H/globals.h

$(TARGET)(cdot.o):	cdot.c \
			$I/wdi.h \
			$I/wdidraw.h \
			$H/acrtc.h \
			$H/config.h \
			$H/defs.h \
			$H/types.h \
			$H/globals.h

$(TARGET)(getdot.o):	getdot.c \
			$(IM)/mmr.h \
			$I/wdi.h \
			$I/wdidraw.h \
			$H/acrtc.h \
			$H/config.h \
			$H/defs.h \
			$H/types.h \
			$H/globals.h

$(TARGET)(line.o):	line.c \
			$I/wdi.h \
			$I/wdidraw.h \
			$H/acrtc.h \
			$H/config.h \
			$H/defs.h \
			$H/types.h \
			$H/globals.h

$(TARGET)(cline.o):	cline.c \
			$I/wdi.h \
			$I/wdidraw.h \
			$H/acrtc.h \
			$H/config.h \
			$H/defs.h \
			$H/types.h \
			$H/globals.h

$(TARGET)(rect.o):	rect.c \
			$I/wdi.h \
			$I/wdidraw.h \
			$H/acrtc.h \
			$H/config.h \
			$H/defs.h \
			$H/types.h \
			$H/globals.h

$(TARGET)(polyl.o):	polyl.c \
			$I/wdi.h \
			$I/wdidraw.h \
			$H/acrtc.h \
			$H/config.h \
			$H/defs.h \
			$H/types.h \
			$H/globals.h

$(TARGET)(polyg.o):	polyg.c \
			$I/wdi.h \
			$I/wdidraw.h \
			$H/acrtc.h \
			$H/config.h \
			$H/defs.h \
			$H/types.h \
			$H/globals.h

$(TARGET)(fcirc.o):	fcirc.c \
			$I/wdi.h \
			$I/wdidraw.h \
			$H/acrtc.h \
			$H/config.h \
			$H/defs.h \
			$H/types.h \
			$H/globals.h

$(TARGET)(circ.o):	circ.c \
			$I/wdi.h \
			$I/wdidraw.h \
			$H/acrtc.h \
			$H/config.h \
			$H/defs.h \
			$H/types.h \
			$H/globals.h

$(TARGET)(ellip.o):	ellip.c \
			$I/wdi.h \
			$I/wdidraw.h \
			$H/acrtc.h \
			$H/config.h \
			$H/macros.h \
			$H/defs.h \
			$H/types.h \
			$H/globals.h

$(TARGET)(arc.o):	arc.c \
			$I/wdi.h \
			$I/wdidraw.h \
			$H/acrtc.h \
			$H/config.h \
			$H/defs.h \
			$H/types.h \
			$H/globals.h

$(TARGET)(larc.o):	larc.c \
			$I/wdi.h \
			$I/wdidraw.h \
			$H/acrtc.h \
			$H/config.h \
			$H/defs.h \
			$H/macros.h \
			$H/types.h \
			$H/globals.h

$(TARGET)(earc.o):	earc.c \
			$I/wdi.h \
			$I/wdidraw.h \
			$H/acrtc.h \
			$H/config.h \
			$H/defs.h \
			$H/types.h \
			$H/globals.h

$(TARGET)(polyfill.o):	polyfill.c \
			$(IM)/mmr.h \
			$I/wdi.h \
			$I/wdidraw.h \
			$H/acrtc.h \
			$H/config.h \
			$H/defs.h \
			$H/types.h \
			$H/globals.h

$(TARGET)(fill.o):	fill.c \
			$I/wdi.h \
			$I/wdidraw.h \
			$H/acrtc.h \
			$H/config.h \
			$H/defs.h \
			$H/types.h \
			$H/globals.h

$(TARGET)(cfill.o):	cfill.c \
			$I/wdi.h \
			$I/wdidraw.h \
			$H/acrtc.h \
			$H/config.h \
			$H/defs.h \
			$H/types.h \
			$H/globals.h

$(TARGET)(paint.o):	paint.c \
			$I/wdi.h \
			$I/wdidraw.h \
			$H/acrtc.h \
			$H/config.h \
			$H/defs.h \
			$H/types.h \
			$H/globals.h

$(TARGET)(pxwrite.o):	pxwrite.c \
			$I/wdi.h \
			$I/wdidraw.h \
			$H/acrtc.h \
			$H/config.h \
			$H/defs.h \
			$H/types.h \
			$H/globals.h

$(TARGET)(clrall.o):	clrall.c \
			$I/wdi.h \
			$I/wdidraw.h \
			$H/defs.h \
			$H/types.h \
			$H/globals.h

$(TARGET)(clear.o):	clear.c \
			$(IM)/mmr.h \
			$I/wdi.h \
			$I/wdidraw.h \
			$H/defs.h \
			$H/types.h \
			$H/globals.h

$(TARGET)(eponoff.o):	eponoff.c \
			$I/wdi.h \
			$I/wdidraw.h \
			$H/defs.h \
			$H/types.h \
			$H/globals.h

$(TARGET)(bplanes.o):	bplanes.c \
			$I/wdi.h \
			$I/wdidraw.h \
			$H/acrtc.h \
			$H/config.h \
			$H/defs.h \
			$H/types.h \
			$H/globals.h

$(TARGET)(sparea.o):	sparea.c \
			$I/wdi.h \
			$I/wdidraw.h \
			$H/acrtc.h \
			$H/config.h \
			$H/defs.h \
			$H/types.h \
			$H/globals.h

$(TARGET)(scpp.o):	scpp.c \
			$I/wdi.h \
			$I/wdidraw.h \
			$H/acrtc.h \
			$H/defs.h \
			$H/types.h \
			$H/globals.h

$(TARGET)(sopmode.o):	sopmode.c \
			$I/wdi.h \
			$I/wdidraw.h \
			$H/acrtc.h \
			$H/config.h \
			$H/defs.h \
			$H/types.h \
			$H/globals.h

$(TARGET)(scolmode.o):	scolmode.c \
			$I/wdi.h \
			$I/wdidraw.h \
			$H/defs.h \
			$H/types.h \
			$H/globals.h

$(TARGET)(smodes.o):	smodes.c \
			$I/wdi.h \
			$I/wdidraw.h \
			$H/acrtc.h \
			$H/config.h \
			$H/defs.h \
			$H/types.h \
			$H/globals.h

$(TARGET)(sbcolor.o):	sbcolor.c \
			$I/wdi.h \
			$I/wdidraw.h \
			$H/acrtc.h \
			$H/config.h \
			$H/defs.h \
			$H/types.h \
			$H/globals.h

$(TARGET)(sfcolor.o):	sfcolor.c \
			$I/wdi.h \
			$I/wdidraw.h \
			$H/acrtc.h \
			$H/config.h \
			$H/defs.h \
			$H/types.h \
			$H/globals.h

$(TARGET)(scolrs.o):	scolrs.c \
			$I/wdi.h \
			$I/wdidraw.h \
			$H/acrtc.h \
			$H/config.h \
			$H/defs.h \
			$H/types.h \
			$H/globals.h

$(TARGET)(invmsk.o):	invmsk.c \
			$I/wdi.h \
			$I/wdidraw.h \
			$H/defs.h \
			$H/types.h \
			$H/globals.h

$(TARGET)(sccmp.o):	sccmp.c \
			$I/wdi.h \
			$I/wdidraw.h \
			$H/acrtc.h \
			$H/config.h \
			$H/defs.h \
			$H/types.h \
			$H/globals.h

$(TARGET)(scarea.o):	scarea.c \
			$I/wdi.h \
			$I/wdidraw.h \
			$H/defs.h \
			$H/types.h \
			$H/globals.h

$(TARGET)(pattern.o):	pattern.c \
			$I/wdi.h \
			$I/wdidraw.h \
			$H/acrtc.h \
			$H/defs.h \
			$H/types.h \
			$H/globals.h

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
