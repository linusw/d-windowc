#
# Makefile to compile, print, etc. all things concerning the TVDI library.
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
	$(CD) c ; $(MAKE)
	$(CD) demo ; $(MAKE)
	$(CD) lib ; $(MAKE)

#
# Print all recently changed files.
#
printall:
	$(MAKE) print
	$(CD) doc ; $(MAKE) print
	$(CD) c ; $(MAKE) printall
	$(CD) demo ; $(MAKE) print
	$(CD) lib ; $(MAKE) print

print: $(FILES)
	$(PRINT) $?
	$(TOUCH) $@

#
# Remove all object files.
#
cleanup:
	$(CD) c ; $(MAKE) cleanup
	$(CD) demo ; $(MAKE) cleanup
	$(CD) lib ; $(MAKE) cleanup

#
# Remove all 'print' files.
#
pcleanall:
	$(MAKE) pclean
	$(CD) doc ; $(MAKE) pclean
	$(CD) c ; $(MAKE) pcleanall
	$(CD) demo ; $(MAKE) pclean
	$(CD) lib ; $(MAKE) pclean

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
	@$(CD) doc ; $(MAKE) ckfiles
	@$(CD) c ; $(MAKE) ckallfiles
	@$(CD) demo ; $(MAKE) ckfiles
	@$(CD) lib ; $(MAKE) ckfiles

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
	$(CD) doc ; $(MAKE) ascii
	$(CD) c ; $(MAKE) allascii
	$(CD) demo ; $(MAKE) ascii
	$(CD) lib ; $(MAKE) ascii

ascii:
	@$(CKASCII) $(FILES)
