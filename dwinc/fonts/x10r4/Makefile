#
# Makefile to administrate the X Window font files for the D-WindowC window
# handler.
#

FILES =	Makefile \
	install \
	xwincnv.c

FONTFILES =	6x10 \
		6x13 \
		8x13 \
		9x15 \
		accord \
		accordb \
		cmi5 \
		cmr7 \
		cmsy7 \
		cor \
		ctl25 \
		cyr30 \
		delgat \
		dotx1 \
		doty4 \
		doty5 \
		germ35 \
		helv10 \
		helv10b \
		helv12 \
		helv12b \
		helv12i \
		ice34 \
		kata30 \
		kilter \
		kilter10 \
		kilter28 \
		kilter28b \
		kilterb \
		kiltercrn \
		kilterd \
		kilterdb \
		micr25 \
		nil2 \
		nonb44 \
		noni44 \
		oldeng \
		rune32 \
		sbdi40 \
		sbdr40 \
		timrom10 \
		timrom10b \
		timrom10i \
		timrom12 \
		timrom12b \
		timrom12i \
		vstadoc \
		vtbold \
		vtdwidth \
		vtsingle


PRINT = print
TOUCH = touch
RM = rm -f
CKASCII = ../../../ckascii/ckascii


.DEFAULT:
	@echo "\"$<\" is missing."

#
# Compile the X Window font conversion program.
#
xwincnv: xwincnv.c
	$(CC) -O xwincnv.c -o $@

#
# Print all recently changed files.
#
print: $(FILES)
	$(PRINT) $?
	$(TOUCH) $@

#
# Clean up.
#
cleanup:
	$(RM) xwincnv

#
# Remove the 'print' file.
#
pclean:
	$(RM) print

#
# Check that all files are present.
#
ckfiles: $(FILES) $(FONTFILES)
	@echo "The \"`pwd`\" directory checked."

#
# Check ASCII files.
#
ascii:
	@$(CKASCII) $(FILES)
