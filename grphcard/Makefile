#
# Makefile to compile, print, etc. all things concerning the graphic card
# utility routines.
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
	$(CD) cmds ; $(MAKE)
	$(CD) lib ; $(MAKE)

#
# Compile everything needed by the standard window handler.
#
whcompile:
	$(CD) c ; $(MAKE)

#
# Print all recently changed files.
#
printall:
	$(MAKE) print
	$(CD) c ; $(MAKE) print
	$(CD) cmds ; $(MAKE) print
	$(CD) lib ; $(MAKE) print
	$(CD) doc ; $(MAKE) print

print: $(FILES)
	$(PRINT) $?
	$(TOUCH) $@

#
# Remove all object files.
#
cleanup:
	$(CD) c ; $(MAKE) cleanup
	$(CD) cmds ; $(MAKE) cleanup
	$(CD) lib ; $(MAKE) cleanup

#
# Remove all object files needed by the standard window handler.
#
whcleanup:
	$(CD) c ; $(MAKE) cleanup

#
# Remove all 'print' files.
#
pcleanall:
	$(MAKE) pclean
	$(CD) c ; $(MAKE) pclean
	$(CD) cmds ; $(MAKE) pclean
	$(CD) lib ; $(MAKE) pclean
	$(CD) doc ; $(MAKE) pclean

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
	@$(CD) cmds ; $(MAKE) ckfiles
	@$(CD) lib ; $(MAKE) ckfiles
	@$(CD) doc ; $(MAKE) ckfiles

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
	$(CD) cmds ; $(MAKE) ascii
	$(CD) lib ; $(MAKE) ascii
	$(CD) doc ; $(MAKE) ascii

ascii:
	@$(CKASCII) $(FILES)
