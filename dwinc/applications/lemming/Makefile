#
# Makefile for the lemming graphics editor.
#

I = ../../include/dwinc
L = ../../lib/lib
S = shar
UU = fonts/uu
BF = fonts/bf
P = pictures

CC = $(CCOMP)
CFLAGS = -O -I$I -Dvoid=int
LD = $(CC)
LDFLAGS = -n
AR = $(ARCHIVE)
ARFLAGS = r
RM = rm -f
MV = mv
LINT = lint
LINTFLAGS = -x -lm -I/usr/include/dwinc
PRINT = print
TOUCH = touch
CKASCII = ../../../ckascii/ckascii

TARGET = obj.$(MACHINE)/lemvg100

LIB = obj.$(MACHINE)/liblemming.a

LIBES =	$L/obj.$(MACHINE)/libdwinc.a

FILES =	Makefile \
	INFO \
	README \
	lemming.doc \
	lem.rc \
	$(CSRC) \
	lemvg100.c \
	lemik.c \
	lemx.c \
	$(HSRC)

CSRC =	lemmain.c \
	lemcut.c \
	lemhelp.c \
	lemstart.c \
	lemattr.c \
	lemio.c \
	lemmisc.c \
	lempic.c \
	lemrc.c \
	lemundo.c \
	lemedit.c \
	lemgroup.c \
	lemspecial.c \
	lemvec.c \
	lemalpha.c \
	lemtext.c \
	lemfont.c \
	lemalloc.c \
	lemstop.c \
	lemmark.c \
	lemselect.c \
	lemop.c \
	lemobj.c \
	lembox.c \
	lemelli.c \
	lemline.c \
	lemobjsup.c \
	lemgeo.c \
	lemtick.c \
	lemglobal.c

HSRC =	lem.h \
	lemfont.h

OBJ =	$(LIB)(lemmain.o) \
	$(LIB)(lemcut.o) \
	$(LIB)(lemhelp.o) \
	$(LIB)(lemstart.o) \
	$(LIB)(lemattr.o) \
	$(LIB)(lemio.o) \
	$(LIB)(lemmisc.o) \
	$(LIB)(lempic.o) \
	$(LIB)(lemrc.o) \
	$(LIB)(lemundo.o) \
	$(LIB)(lemedit.o) \
	$(LIB)(lemgroup.o) \
	$(LIB)(lemspecial.o) \
	$(LIB)(lemvec.o) \
	$(LIB)(lemalpha.o) \
	$(LIB)(lemtext.o) \
	$(LIB)(lemfont.o) \
	$(LIB)(lemalloc.o) \
	$(LIB)(lemstop.o) \
	$(LIB)(lemmark.o) \
	$(LIB)(lemselect.o) \
	$(LIB)(lemop.o) \
	$(LIB)(lemobj.o) \
	$(LIB)(lembox.o) \
	$(LIB)(lemelli.o) \
	$(LIB)(lemline.o) \
	$(LIB)(lemobjsup.o) \
	$(LIB)(lemgeo.o) \
	$(LIB)(lemtick.o)

SHAR =	$S/lemming1.shar \
	$S/lemming2.shar \
	$S/lemming3.shar \
	$S/lemming4.shar \
	$S/lemming1.patch \
	$S/lemming2.patch

UUFONTS = $(UU)/Helvetica6.uu \
	  $(UU)/Helvetica8.uu \
	  $(UU)/Helvetica10.uu \
	  $(UU)/Helvetica12.uu \
	  $(UU)/Helvetica18.uu \
	  $(UU)/TimesRom8.uu \
	  $(UU)/TimesRom10.uu \
	  $(UU)/TimesRom12.uu \
	  $(UU)/TimesRom18.uu \
	  $(UU)/OldEng10.uu \
	  $(UU)/OldEng18.uu \
	  $(UU)/Hippo12.uu \
	  $(UU)/Gacha10.uu

BFFONTS = $(BF)/Helvetica6.bf \
	  $(BF)/Helvetica8.bf \
	  $(BF)/Helvetica10.bf \
	  $(BF)/Helvetica12.bf \
	  $(BF)/Helvetica18.bf \
	  $(BF)/TimesRom8.bf \
	  $(BF)/TimesRom10.bf \
	  $(BF)/TimesRom12.bf \
	  $(BF)/TimesRom18.bf \
	  $(BF)/OldEng10.bf \
	  $(BF)/OldEng18.bf \
	  $(BF)/Hippo12.bf \
	  $(BF)/Gacha10.bf

PICTURES = $P/editops.lem \
	   $P/transforms.lem

.c.a:
	$(CC) -c $(CFLAGS) $*.c
	$(AR) $(ARFLAGS) $@ $%
	$(RM) $%

.PRECIOUS: $(LIB)

$(TARGET):	obj.$(MACHINE)/lemvg100.o \
		$(OBJ) \
		obj.$(MACHINE)/lemglobal.o \
		$(LIBES)
	$(CC) $(CFLAGS) obj.$(MACHINE)/lemvg100.o $(LIB) obj.$(MACHINE)/lemglobal.o $(LIBES) -lm -o $@

#lemik:		lemik.o $(OBJ) lemglobal.o
#	$(CC) $(CFLAGS) lemik.o $(LIB) lemglobal.o -lIkonas -lLocator -lm -o lemik

#lemx:		lemx.o $(OBJ) lemglobal.o
#	$(CC) $(CFLAGS) lemx.o $(LIB) lemglobal.o -lX -lm -o lemx


$(LIB)(lemalloc.o):		lemalloc.c \
				lem.h

$(LIB)(lemalpha.o):		lemalpha.c \
				lem.h

$(LIB)(lemattr.o):		lemattr.c \
				lem.h

$(LIB)(lembox.o):		lembox.c \
				lem.h

$(LIB)(lemcut.o):		lemcut.c \
				lem.h

$(LIB)(lemedit.o):		lemedit.c \
				lem.h

$(LIB)(lemelli.o):		lemelli.c \
				lem.h

$(LIB)(lemfont.o):		lemfont.c \
				lem.h \
				lemfont.h

$(LIB)(lemgeo.o):		lemgeo.c \
				lem.h

obj.$(MACHINE)/lemglobal.o:	lemglobal.c \
				lem.h \
				lemfont.h
	$(CC) -c $(CFLAGS) lemglobal.c
	$(MV) lemglobal.o $@

$(LIB)(lemgroup.o):		lemgroup.c \
				lem.h

$(LIB)(lemhelp.o):		lemhelp.c \
				lem.h \
				lemfont.h

$(LIB)(lemio.o):		lemio.c \
				lem.h

$(LIB)(lemline.o):		lemline.c \
				lem.h

$(LIB)(lemmain.o):		lemmain.c \
				lem.h

$(LIB)(lemmark.o):		lemmark.c \
				lem.h

$(LIB)(lemmisc.o):		lemmisc.c \
				lem.h

$(LIB)(lemobj.o):		lemobj.c \
				lem.h

$(LIB)(lemobjsup.o):		lemobjsup.c \
				lem.h

$(LIB)(lemop.o):		lemop.c \
				lem.h

$(LIB)(lempic.o):		lempic.c \
				lem.h

$(LIB)(lemrc.o):		lemrc.c \
				lem.h \
				lemfont.h

$(LIB)(lemselect.o):		lemselect.c \
				lem.h

$(LIB)(lemspecial.o):		lemspecial.c \
				lem.h

$(LIB)(lemstart.o):		lemstart.c \
				lem.h

$(LIB)(lemstop.o):		lemstop.c \
				lem.h

$(LIB)(lemtext.o):		lemtext.c \
				lem.h \
				lemfont.h

$(LIB)(lemtick.o):		lemtick.c \
				lem.h \
				lemfont.h

$(LIB)(lemundo.o):		lemundo.c \
				lem.h

$(LIB)(lemvec.o):		lemvec.c \
				lem.h

obj.$(MACHINE)/lemvg100.o:	lemvg100.c \
				lem.h \
				lemfont.h \
				$I/dwinc.h \
				$I/vg100io.h
	$(CC) -c $(CFLAGS) lemvg100.c
	$(MV) lemvg100.o $@

obj.$(MACHINE)/lemik.o:		lemik.c \
				lem.h
	$(CC) -c $(CFLAGS) lemik.c
	$(MV) lemik.o $@

obj.$(MACHINE)/lemx.o:		lemx.c \
				lem.h
	$(CC) -c $(CFLAGS) lemx.c
	$(MV) lemx.o $@

#
# Check the code using LINT.
#
lintvg100:
	$(LINT) $(LINTFLAGS) $(CSRC) lemvg100.c

#
# Print all recently changed files.
#
print:	$(FILES)
	$(PRINT) $?
	$(TOUCH) $@

#
# Remove the 'print' file.
#
pclean:
	$(RM) print

#
# Remove all object files.
#
cleanup:
	rm -f $(LIB) obj.$(MACHINE)/lemglobal.o \
	      obj.$(MACHINE)/lemvg100.o obj.$(MACHINE)/lemvg100 \
	      obj.$(MACHINE)/lemik.o obj.$(MACHINE)/lemik \
	      obj.$(MACHINE)/lemx.o obj.$(MACHINE)/lemx

#
# Check that files are present.
#
.DEFAULT:
	@echo "\"$<\" is missing."

ckfiles: $(FILES) $(SHAR) $(UUFONTS) $(BFFONTS) $(PICTURES)
	@echo "The \"`pwd`\" directory checked."

#
# Check ASCII files.
#
ascii:
	@$(CKASCII) $(FILES) $(SHAR) $(UUFONTS) $(PICTURES)

#
# Install the fonts in the appropriate directory.
#
fontinstall:
	-mkdir /usr/local/lib/lemming
	-mkdir /usr/local/lib/lemming/fonts
	cp $(BFFONTS) /usr/local/lib/lemming/fonts/.
