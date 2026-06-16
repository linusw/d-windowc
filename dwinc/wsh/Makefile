#
# Makefile to compile, print, etc. the Window Shell and related programs.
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
	$(CD) wsh ; $(MAKE)
	$(CD) wshpp ; $(MAKE)
	$(CD) wsh_menu ; $(MAKE)

#
# Print all recently changed files.
#
printall:
	$(MAKE) print
	$(CD) wsh ; $(MAKE) print
	$(CD) wshpp ; $(MAKE) print
	$(CD) wsh_menu ; $(MAKE) print

print: $(FILES)
	$(PRINT) $?
	$(TOUCH) $@

#
# Remove all object and binary files.
#
cleanup:
	$(CD) wsh ; $(MAKE) cleanup
	$(CD) wshpp ; $(MAKE) cleanup
	$(CD) wsh_menu ; $(MAKE) cleanup

#
# Remove all 'print' files.
#
pcleanall:
	$(MAKE) pclean
	$(CD) wsh ; $(MAKE) pclean
	$(CD) wshpp ; $(MAKE) pclean
	$(CD) wsh_menu ; $(MAKE) pclean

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
	@$(CD) wsh ; $(MAKE) ckfiles
	@$(CD) wshpp ; $(MAKE) ckfiles
	@$(CD) wsh_menu ; $(MAKE) ckfiles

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
	$(CD) wsh ; $(MAKE) ascii
	$(CD) wshpp ; $(MAKE) ascii
	$(CD) wsh_menu ; $(MAKE) ascii

ascii:
	@$(CKASCII) $(FILES)
