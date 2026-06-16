#
# Makefile to administrate all the D-WindowC fonts.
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
	$(CD) abc1600 ; $(MAKE)

#
# Print all recently changed files.
#
printall:
	$(MAKE) print
	$(CD) abc1600 ; $(MAKE) print
	$(CD) x10r4 ; $(MAKE) print
	$(CD) new ; $(MAKE) print

print: $(FILES)
	$(PRINT) $?
	$(TOUCH) $@

#
# Remove all object files.
#
cleanup:
	$(CD) abc1600 ; $(MAKE) cleanup
	$(CD) x10r4 ; $(MAKE) cleanup

#
# Remove all 'print' files.
#
pcleanall:
	$(MAKE) pclean
	$(CD) abc1600 ; $(MAKE) pclean
	$(CD) x10r4 ; $(MAKE) pclean
	$(CD) new ; $(MAKE) pclean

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
	@$(CD) abc1600 ; $(MAKE) ckfiles
	@$(CD) x10r4 ; $(MAKE) ckfiles
	@$(CD) new ; $(MAKE) ckfiles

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
	$(CD) abc1600 ; $(MAKE) ascii
	$(CD) x10r4 ; $(MAKE) ascii
	$(CD) new ; $(MAKE) ascii

ascii:
	@$(CKASCII) $(FILES)
