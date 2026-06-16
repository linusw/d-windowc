#
# Makefile to administrate all the installation files and related files.
#

FILES =	Makefile \
	etc/profile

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
	$(CD) fud ; $(MAKE)

#
# Print all recently changed files.
#
printall:
	$(MAKE) print
	$(CD) fud ; $(MAKE) print
	$(CD) vmehr1 ; $(MAKE) print
	$(CD) dwinc ; $(MAKE) print
	$(CD) dc2 ; $(MAKE) print

print: $(FILES)
	$(PRINT) $?
	$(TOUCH) $@

#
# Remove all binary files.
#
cleanup:
	$(CD) fud ; $(MAKE) cleanup

#
# Remove the 'print' file.
#
pcleanall:
	$(MAKE) pclean
	$(CD) fud ; $(MAKE) pclean
	$(CD) vmehr1 ; $(MAKE) pclean
	$(CD) dwinc ; $(MAKE) pclean
	$(CD) dc2 ; $(MAKE) pclean

pclean:
	$(RM) print

#
# Check that all files are present.
#
ckallfiles:
	@$(MAKE) ckfiles
	@$(CD) fud ; $(MAKE) ckfiles
	@$(CD) vmehr1 ; $(MAKE) ckfiles
	@$(CD) dwinc ; $(MAKE) ckfiles
	@$(CD) dc2 ; $(MAKE) ckfiles

.DEFAULT:
	@echo "\"$<\" is missing."

ckfiles: $(FILES)
	@echo "The \"`pwd`\" directory checked."

#
# Check all ASCII files.
#
allascii:
	$(MAKE) ascii
	$(CD) fud ; $(MAKE) ascii
	$(CD) vmehr1 ; $(MAKE) ascii
	$(CD) dwinc ; $(MAKE) ascii
	$(CD) dc2 ; $(MAKE) ascii

ascii:
	@$(CKASCII) $(FILES)
