#
# Makefile to compile, print, etc. all things concerning the graphic part
# if ISG90.
#

FILES =	Makefile \
	README \
	Comp.m68010 \
	Comp.m68020 \
	Comp.m68030 \
	Comp.ns32 \
	Env.m68010 \
	Env.m68020 \
	Env.m68030 \
	Env.ns32

CD = cd
MAKE = make
PRINT = print
TOUCH = touch
RM = rm -f
CKASCII = ./ckascii/ckascii

#
# Compile.
#
compile:
	$(CD) ckascii ; $(MAKE)
	$(CD) comlib ; $(MAKE)
	$(CD) grphcard ; $(MAKE)
	$(CD) mmr ; $(MAKE)
	$(CD) tvdi ; $(MAKE)
	$(CD) wdi ; $(MAKE)
	$(CD) bmdump ; $(MAKE)
	$(CD) dppl ; $(MAKE)
	$(CD) dwinc ; $(MAKE)
	$(CD) loghnd ; $(MAKE)
	$(CD) install ; $(MAKE)

#
# Just compile the things necessary for the standard window handler.
#
whcompile:
	$(CD) grphcard ; $(MAKE) whcompile
	$(CD) mmr ; $(MAKE) whcompile
	$(CD) wdi ; $(MAKE) whcompile
	$(CD) dwinc ; $(MAKE) whcompile

#
# Print all recently changed files.
#
printall:
	$(MAKE) print
	$(CD) ckascii ; $(MAKE) print
	$(CD) comlib ; $(MAKE) print
	$(CD) grphcard ; $(MAKE) printall
	$(CD) mmr ; $(MAKE) printall
	$(CD) tvdi ; $(MAKE) printall
	$(CD) wdi ; $(MAKE) printall
	$(CD) bmdump ; $(MAKE) printall
	$(CD) dppl ; $(MAKE) printall
	$(CD) dwinc ; $(MAKE) printall
	$(CD) loghnd ; $(MAKE) print
	$(CD) doc ; $(MAKE) print
	$(CD) install ; $(MAKE) printall

print: $(FILES)
	$(PRINT) $?
	$(TOUCH) $@

#
# Remove all object files.
#
cleanup:
	$(CD) ckascii ; $(MAKE) cleanup
	$(CD) comlib ; $(MAKE) cleanup
	$(CD) grphcard ; $(MAKE) cleanup
	$(CD) mmr ; $(MAKE) cleanup
	$(CD) tvdi ; $(MAKE) cleanup
	$(CD) wdi ; $(MAKE) cleanup
	$(CD) bmdump ; $(MAKE) cleanup
	$(CD) dppl ; $(MAKE) cleanup
	$(CD) dwinc ; $(MAKE) cleanup
	$(CD) loghnd ; $(MAKE) cleanup
	$(CD) install ; $(MAKE) cleanup

#
# Remove all object files used by the standard window handler.
#
whcleanup:
	$(CD) grphcard ; $(MAKE) whcleanup
	$(CD) mmr ; $(MAKE) whcleanup
	$(CD) wdi ; $(MAKE) whcleanup
	$(CD) dwinc ; $(MAKE) whcleanup

#
# Remove all 'print' files.
#
pcleanall:
	$(MAKE) pclean
	$(CD) ckascii ; $(MAKE) pclean
	$(CD) comlib ; $(MAKE) pclean
	$(CD) grphcard ; $(MAKE) pcleanall
	$(CD) mmr ; $(MAKE) pcleanall
	$(CD) tvdi ; $(MAKE) pcleanall
	$(CD) wdi ; $(MAKE) pcleanall
	$(CD) bmdump ; $(MAKE) pcleanall
	$(CD) dppl ; $(MAKE) pcleanall
	$(CD) dwinc ; $(MAKE) pcleanall
	$(CD) loghnd ; $(MAKE) pcleanall
	$(CD) doc ; $(MAKE) pclean
	$(CD) install ; $(MAKE) pcleanall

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
	@$(CD) ckascii ; $(MAKE) ckfiles
	@$(CD) comlib ; $(MAKE) ckfiles
	@$(CD) grphcard ; $(MAKE) ckallfiles
	@$(CD) mmr ; $(MAKE) ckallfiles
	@$(CD) tvdi ; $(MAKE) ckallfiles
	@$(CD) wdi ; $(MAKE) ckallfiles
	@$(CD) bmdump ; $(MAKE) ckallfiles
	@$(CD) dppl ; $(MAKE) ckallfiles
	@$(CD) dwinc ; $(MAKE) ckallfiles
	@$(CD) loghnd ; $(MAKE) ckfiles
	@$(CD) doc ; $(MAKE) ckfiles
	@$(CD) install ; $(MAKE) ckallfiles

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
	$(CD) ckascii ; $(MAKE) ascii
	$(CD) comlib ; $(MAKE) ascii
	$(CD) grphcard ; $(MAKE) allascii
	$(CD) mmr ; $(MAKE) allascii
	$(CD) tvdi ; $(MAKE) allascii
	$(CD) wdi ; $(MAKE) allascii
	$(CD) bmdump ; $(MAKE) allascii
	$(CD) dppl ; $(MAKE) allascii
	$(CD) dwinc ; $(MAKE) allascii
	$(CD) loghnd ; $(MAKE) ascii
	$(CD) doc ; $(MAKE) ascii
	$(CD) install ; $(MAKE) allascii

#
# Check ASCII files.
#
ascii:
	@$(CKASCII) $(FILES)
