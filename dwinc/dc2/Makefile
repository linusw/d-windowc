#
# Makefile to compile, print, etc. the Datacolor II programs.
#

FILES =	Makefile

CD = cd
MAKE = make
PRINT = print
TOUCH = touch
RM = rm -f
CKASCII = ../../ckascii/ckascii


#
# Compile.
#
compile:
	$(CD) wmux ; $(MAKE)
	$(CD) init ; $(MAKE)
	$(CD) hardcopy ; $(MAKE)

#
# Print all recently changed files.
#
printall:
	$(MAKE) print
	$(CD) wmux ; $(MAKE) print
	$(CD) init ; $(MAKE) print
	$(CD) hardcopy ; $(MAKE) print

print: $(FILES)
	$(PRINT) $?
	$(TOUCH) $@

#
# Remove all object and binary files.
#
cleanup:
	$(CD) wmux ; $(MAKE) cleanup
	$(CD) init ; $(MAKE) cleanup
	$(CD) hardcopy ; $(MAKE) cleanup

#
# Remove all 'print' files.
#
pcleanall:
	$(MAKE) pclean
	$(CD) wmux ; $(MAKE) pclean
	$(CD) init ; $(MAKE) pclean
	$(CD) hardcopy ; $(MAKE) pclean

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
	@$(CD) wmux ; $(MAKE) ckfiles
	@$(CD) init ; $(MAKE) ckfiles
	@$(CD) hardcopy ; $(MAKE) ckfiles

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
	$(CD) wmux ; $(MAKE) ascii
	$(CD) init ; $(MAKE) ascii
	$(CD) hardcopy ; $(MAKE) ascii

ascii:
	@$(CKASCII) $(FILES)
