#
# Makefile to print all the documentation files for the D-WindowC window
# handler.
#

FILES =	Makefile \
	DWindowC.doc \
	DWindowC.panic \
	vg100.doc \
	adm3a.doc \
	tektronix.doc \
	libdwinc.doc \
	wsh.doc \
	wshpp.doc \
	tactivate.doc \
	wactivate.doc \
	wopen.doc \
	walter.doc \
	whead.doc \
	wicon.doc \
	rmicon.doc \
	wtop.doc \
	wcolmap.doc \
	wfontmap.doc \
	wstat.doc


PRINT = print
TOUCH = touch
RM = rm -f
CKASCII = ../../ckascii/ckascii


#
# Print all recently changed files.
#
print: $(FILES)
	$(PRINT) $?
	$(TOUCH) $@

#
# Remove the 'print' file.
#
pclean:
	$(RM) print

#
# Check that all files are present.
#
.DEFAULT:
	@echo "\"$<\" is missing."

ckfiles: $(FILES)
	@echo "The \"`pwd`\" directory checked."

#
# Check ASCII files.
#
ascii:
	@$(CKASCII) $(FILES)
