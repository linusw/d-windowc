#
# Makefile to compile, print, etc. all things concerning the graphic card
# utility routines.
#

I = include

FILES =	Makefile \
	$I/bmapdump.h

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
	$(CD) lib ; $(MAKE)
	$(CD) cmds ; $(MAKE)
	$(CD) filters ; $(MAKE)

#
# Print all recently changed files.
#
printall:
	$(MAKE) print
	$(CD) lib ; $(MAKE) print
	$(CD) cmds ; $(MAKE) print
	$(CD) filters ; $(MAKE) print

print: $(FILES)
	$(PRINT) $?
	$(TOUCH) $@

#
# Remove all object files.
#
cleanup:
	$(CD) lib ; $(MAKE) cleanup
	$(CD) cmds ; $(MAKE) cleanup
	$(CD) filters ; $(MAKE) cleanup

#
# Remove all 'print' files.
#
pcleanall:
	$(MAKE) pclean
	$(CD) lib ; $(MAKE) pclean
	$(CD) cmds ; $(MAKE) pclean
	$(CD) filters ; $(MAKE) pclean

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
	@$(CD) lib ; $(MAKE) ckfiles
	@$(CD) cmds ; $(MAKE) ckfiles
	@$(CD) filters ; $(MAKE) ckfiles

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
	$(CD) lib ; $(MAKE) ascii
	$(CD) cmds ; $(MAKE) ascii
	$(CD) filters ; $(MAKE) ascii

ascii:
	@$(CKASCII) $(FILES)
