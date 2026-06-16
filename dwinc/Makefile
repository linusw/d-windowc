#
# Makefile to compile, print, etc. all things concerning the DWindowC window
# handler.
#

FILES =	Makefile \
	Mods_since_1.0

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
	$(CD) hnd/c ; $(MAKE)
	$(CD) hnd/c ; $(MAKE) dcompile
	$(CD) hnd/c ; $(MAKE) pcompile
	$(CD) wsh ; $(MAKE)
	$(CD) lib ; $(MAKE)
	$(CD) cmds ; $(MAKE)
	$(CD) utilities ; $(MAKE)
	$(CD) dc2 ; $(MAKE)
	$(CD) applications ; $(MAKE)
	$(CD) demo ; $(MAKE)
	$(CD) fonts ; $(MAKE)
	$(CD) gfonts ; $(MAKE)

#
# Compile the standard window handler.
#
whcompile:
	$(CD) hnd/c ; $(MAKE)

#
# Print all recently changed files.
#
printall:
	$(MAKE) print
	$(CD) hnd/c ; $(MAKE) print
	$(CD) wsh ; $(MAKE) printall
	$(CD) lib ; $(MAKE) printall
	$(CD) cmds ; $(MAKE) print
	$(CD) utilities ; $(MAKE) printall
	$(CD) dc2 ; $(MAKE) printall
	$(CD) applications ; $(MAKE) printall
	$(CD) demo ; $(MAKE) printall
	$(CD) fonts ; $(MAKE) printall
	$(CD) gfonts ; $(MAKE) print
	$(CD) doc ; $(MAKE) print
	$(CD) examples ; $(MAKE) printall

print: $(FILES)
	$(PRINT) $?
	$(TOUCH) $@

#
# Remove all object files.
#
cleanup:
	$(CD) hnd/c ; $(MAKE) cleanup
	$(CD) wsh ; $(MAKE) cleanup
	$(CD) lib ; $(MAKE) cleanup
	$(CD) cmds ; $(MAKE) cleanup
	$(CD) utilities ; $(MAKE) cleanup
	$(CD) dc2 ; $(MAKE) cleanup
	$(CD) applications ; $(MAKE) cleanup
	$(CD) demo ; $(MAKE) cleanup
	$(CD) fonts ; $(MAKE) cleanup
	$(CD) gfonts ; $(MAKE) cleanup

#
# Remove all object files needed by the standard window handler.
#
whcleanup:
	$(CD) hnd/c ; $(MAKE) cleanup

#
# Remove all 'print' files.
#
pcleanall:
	$(MAKE) pclean
	$(CD) hnd/c ; $(MAKE) pclean
	$(CD) wsh ; $(MAKE) pcleanall
	$(CD) lib ; $(MAKE) pcleanall
	$(CD) cmds ; $(MAKE) pclean
	$(CD) utilities ; $(MAKE) pcleanall
	$(CD) dc2 ; $(MAKE) pcleanall
	$(CD) applications ; $(MAKE) pcleanall
	$(CD) demo ; $(MAKE) pcleanall
	$(CD) fonts ; $(MAKE) pcleanall
	$(CD) gfonts ; $(MAKE) pclean
	$(CD) doc ; $(MAKE) pclean
	$(CD) examples ; $(MAKE) pcleanall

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
	@$(CD) hnd/c ; $(MAKE) ckfiles
	@$(CD) wsh ; $(MAKE) ckallfiles
	@$(CD) lib ; $(MAKE) ckallfiles
	@$(CD) cmds ; $(MAKE) ckfiles
	@$(CD) utilities ; $(MAKE) ckallfiles
	@$(CD) dc2 ; $(MAKE) ckallfiles
	@$(CD) applications ; $(MAKE) ckallfiles
	@$(CD) demo ; $(MAKE) ckallfiles
	@$(CD) fonts ; $(MAKE) ckallfiles
	@$(CD) gfonts ; $(MAKE) ckfiles
	@$(CD) doc ; $(MAKE) ckfiles
	@$(CD) examples ; $(MAKE) ckallfiles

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
	$(CD) hnd/c ; $(MAKE) ascii
	$(CD) wsh ; $(MAKE) allascii
	$(CD) lib ; $(MAKE) allascii
	$(CD) cmds ; $(MAKE) ascii
	$(CD) utilities ; $(MAKE) allascii
	$(CD) dc2 ; $(MAKE) allascii
	$(CD) applications ; $(MAKE) allascii
	$(CD) demo ; $(MAKE) allascii
	$(CD) fonts ; $(MAKE) allascii
	$(CD) gfonts ; $(MAKE) ascii
	$(CD) doc ; $(MAKE) ascii
	$(CD) examples ; $(MAKE) allascii

ascii:
	@$(CKASCII) $(FILES)
