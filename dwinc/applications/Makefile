#
# Makefile to compile, print, etc. all the application programs which have
# been ported to run under the D-WindowC window handler.
#

FILES =	README \
	Makefile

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
	$(CD) lemming ; $(MAKE)

#
# Print all recently changed files.
#
printall:
	$(MAKE) print
	$(CD) lemming ; $(MAKE) print
	$(CD) tek4105picts ; $(MAKE) print

print: $(FILES)
	$(PRINT) $?
	$(TOUCH) $@

#
# Remove all object and binary files.
#
cleanup:
	$(CD) lemming ; $(MAKE) cleanup

#
# Remove all 'print' files.
#
pcleanall:
	$(MAKE) pclean
	$(CD) lemming ; $(MAKE) pclean
	$(CD) tek4105picts ; $(MAKE) pclean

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
	@$(CD) lemming ; $(MAKE) ckfiles
	@$(CD) tek4105picts ; $(MAKE) ckfiles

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
	$(CD) lemming ; $(MAKE) ascii
	$(CD) tek4105picts ; $(MAKE) ascii

ascii:
	@$(CKASCII) $(FILES)
