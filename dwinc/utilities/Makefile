#
# Makefile to compile, print, etc. the D-WindowC utility programs.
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
	$(CD) fonted ; $(MAKE)

#
# Print all recently changed files.
#
printall:
	$(MAKE) print
	$(CD) fonted ; $(MAKE) print

print: $(FILES)
	$(PRINT) $?
	$(TOUCH) $@

#
# Remove all object and binary files.
#
cleanup:
	$(CD) fonted ; $(MAKE) cleanup

#
# Remove all 'print' files.
#
pcleanall:
	$(MAKE) pclean
	$(CD) fonted ; $(MAKE) pclean

pclean:
	$(RM) print

#
# Check that all files are present.
#
ckallfiles:
	@$(MAKE) ckfiles
	@$(CD) fonted ; $(MAKE) ckfiles

.DEFAULT:
	@echo "\"$<\" is missing."

ckfiles: $(FILES)
	@echo "The \"`pwd`\" directory checked."

#
# Check all ASCII files.
#
allascii:
	$(MAKE) ascii
	$(CD) fonted ; $(MAKE) ascii

ascii:
	@$(CKASCII) $(FILES)
