#
# Makefile to compile, print, etc. the D-WindowC ACE F77 "toolkit" library.
#

I = ./inc

FILES = Makefile \
	$I/dwinc.inc

TARGET = obj.$(MACHINE)/libf77dwinc.a

CD = cd
MAKE = make
PRINT = print
TOUCH = touch
RM = rm -f
CKASCII = ../../../ckascii/ckascii
ARFLAGS = r

#
# Compile.
#
compile:
	$(CD) src ; $(MAKE) "ARFLAGS=$(ARFLAGS)"

#
# Print all recently changed files.
#
printall:
	$(MAKE) print
	$(CD) src ; $(MAKE) print

print: $(FILES)
	$(PRINT) $?
	$(TOUCH) $@

#
# Remove object files.
#
cleanup:
	$(RM) $(TARGET)

#
# Remove all 'print' files.
#
pcleanall:
	$(MAKE) pclean
	$(CD) src ; $(MAKE) pclean

pclean:
	$(RM) print

#
# Check that all files are present.
#
ckallfiles:
	@$(MAKE) ckfiles
	@$(CD) src ; $(MAKE) ckfiles

.DEFAULT:
	@echo "\"$<\" is missing."

ckfiles: $(FILES)
	@echo "The \"`pwd`\" directory checked."

#
# Check all ASCII files.
#
allascii:
	$(MAKE) ascii
	$(CD) src ; $(MAKE) ascii

ascii:
	@$(CKASCII) $(FILES)
