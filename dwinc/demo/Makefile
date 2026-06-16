#
# Makefile to administrate the DWindowC window handler demo programs.
#

FILES =	Makefile

CD = cd
MAKE = make
PRINT = print
TOUCH = touch
RM = rm -f
CKASCII = ../../ckascii/ckascii


.DEFAULT:
	@echo "\"$<\" is missing."


#
# Compile and link the window demo programs.
#
compile:
	$(CD) lines ; $(MAKE)
	$(CD) panda ; $(MAKE)
	$(CD) hilbert ; $(MAKE)
	$(CD) sierpinski ; $(MAKE)
	$(CD) diab ; $(MAKE)
	$(CD) panel ; $(MAKE)
	$(CD) shuttle ; $(MAKE)

#
# Print all recently changed files.
#
printall:
	$(MAKE) print
	$(CD) lines ; $(MAKE) print
	$(CD) panda ; $(MAKE) print
	$(CD) hilbert ; $(MAKE) print
	$(CD) sierpinski ; $(MAKE) print
	$(CD) diab ; $(MAKE) print
	$(CD) panel ; $(MAKE) print
	$(CD) shuttle ; $(MAKE) print

print: $(FILES)
	$(PRINT) $?
	$(TOUCH) $@

#
# Remove all object files.
#
cleanup:
	$(CD) lines ; $(MAKE) cleanup
	$(CD) panda ; $(MAKE) cleanup
	$(CD) hilbert ; $(MAKE) cleanup
	$(CD) sierpinski ; $(MAKE) cleanup
	$(CD) diab ; $(MAKE) cleanup
	$(CD) panel ; $(MAKE) cleanup
	$(CD) shuttle ; $(MAKE) cleanup

#
# Remove the 'print' file.
#
pcleanall:
	$(MAKE) pclean
	$(CD) lines ; $(MAKE) pclean
	$(CD) panda ; $(MAKE) pclean
	$(CD) hilbert ; $(MAKE) pclean
	$(CD) sierpinski ; $(MAKE) pclean
	$(CD) diab ; $(MAKE) pclean
	$(CD) panel ; $(MAKE) pclean
	$(CD) shuttle ; $(MAKE) pclean

pclean:
	$(RM) print

#
# Check that all files are present.
#
ckallfiles:
	@$(MAKE) ckfiles
	@$(CD) lines ; $(MAKE) ckfiles
	@$(CD) panda ; $(MAKE) ckfiles
	@$(CD) hilbert ; $(MAKE) ckfiles
	@$(CD) sierpinski ; $(MAKE) ckfiles
	@$(CD) diab ; $(MAKE) ckfiles
	@$(CD) panel ; $(MAKE) ckfiles
	@$(CD) shuttle ; $(MAKE) ckfiles

ckfiles: $(FILES)
	@echo "The \"`pwd`\" directory checked."

#
# Check all ASCII files.
#
allascii:
	$(MAKE) ascii
	$(CD) lines ; $(MAKE) ascii
	$(CD) panda ; $(MAKE) ascii
	$(CD) hilbert ; $(MAKE) ascii
	$(CD) sierpinski ; $(MAKE) ascii
	$(CD) diab ; $(MAKE) ascii
	$(CD) panel ; $(MAKE) ascii
	$(CD) shuttle ; $(MAKE) ascii

ascii:
	@$(CKASCII) $(FILES)
