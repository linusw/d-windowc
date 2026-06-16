#
# Makefile to administrate all the D-WindowC examples.
#

FILES =	Makefile

CD = cd
MAKE = make
PRINT = print
TOUCH = touch
RM = rm -f
CKASCII = ../../ckascii/ckascii

#
# Print all recently changed files.
#
printall:
	$(MAKE) print
	$(CD) c ; $(MAKE) print

print: $(FILES)
	$(PRINT) $?
	$(TOUCH) $@

#
# Remove all 'print' files.
#
pcleanall:
	$(MAKE) pclean
	$(CD) c ; $(MAKE) pclean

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
	@$(CD) c ; $(MAKE) ckfiles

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
	$(CD) c ; $(MAKE) ascii

ascii:
	@$(CKASCII) $(FILES)
