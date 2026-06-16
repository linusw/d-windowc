#
# Makefile to compile, print, etc. all things concerning the Dynamic Picture
# Programming Language (DPPL).
#

FILES =	Makefile

CD = cd
MAKE = make
PRINT = print
TOUCH = touch
RM = rm -f
CKASCII = ../ckascii/ckascii


#
# Compile.
#
compile:
	$(CD) dpc/c ; $(MAKE)
	$(CD) dpl/c ; $(MAKE)
	$(CD) dpi/c ; $(MAKE)
	$(CD) build/c ; $(MAKE)
	$(CD) dump ; $(MAKE)

#
# Print all recently changed files.
#
printall:
	$(MAKE) print
	$(CD) dpc/c ; $(MAKE) print
	$(CD) dpl/c ; $(MAKE) print
	$(CD) dpi/c ; $(MAKE) print
	$(CD) build/c ; $(MAKE) print
	$(CD) dump ; $(MAKE) print

print: $(FILES)
	$(PRINT) $?
	$(TOUCH) $@

#
# Remove all object files.
#
cleanup:
	$(CD) dpc/c ; $(MAKE) cleanup
	$(CD) dpl/c ; $(MAKE) cleanup
	$(CD) dpi/c ; $(MAKE) cleanup
	$(CD) build/c ; $(MAKE) cleanup
	$(CD) dump ; $(MAKE) cleanup

#
# Remove all 'print' files.
#
pcleanall:
	$(MAKE) pclean
	$(CD) dpc/c ; $(MAKE) pclean
	$(CD) dpl/c ; $(MAKE) pclean
	$(CD) dpi/c ; $(MAKE) pclean
	$(CD) build/c ; $(MAKE) pclean
	$(CD) dump ; $(MAKE) pclean

#
# Remove the 'print' file.
#
pclean:
	$(RM) print

#
# Check that all files are present.
#
ckallfiles:
	@$(MAKE) ckfiles
	@$(CD) dpc/c ; $(MAKE) ckfiles
	@$(CD) dpl/c ; $(MAKE) ckfiles
	@$(CD) dpi/c ; $(MAKE) ckfiles
	@$(CD) build/c ; $(MAKE) ckfiles
	@$(CD) dump ; $(MAKE) ckfiles

#
# Check that files are present.
#
.DEFAULT:
	@echo "\"$<\" is missing."

ckfiles: $(FILES)
	@echo "The \"`pwd`\" directory checked."

#
# Check all ASCII files.
#
allascii:
	$(MAKE) ascii
	$(CD) dpc/c ; $(MAKE) ascii
	$(CD) dpl/c ; $(MAKE) ascii
	$(CD) dpi/c ; $(MAKE) ascii
	$(CD) build/c ; $(MAKE) ascii
	$(CD) dump ; $(MAKE) ascii

ascii:
	@$(CKASCII) $(FILES)
