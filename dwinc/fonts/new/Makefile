#
# Makefile to administrate the font files created by the font editor program
# for the D-WindowC window handler.
#

FILES =	Makefile \
	install

FONTFILES =	usa.03x07 \
		usa.04x07 \
		usa.05x09 \
		usa.06x11 \
		usa.07x13 \
		usa.08x14 \
		usa.09x16 \
		usa.10x18 \
		usa.12x21 \
		usa.14x26 \
		usa.16x28 \
		usa.18x32 \
		usa.20x36 \
		usa.24x43 \
		usa.28x50 \
		elite.usa \
		elite \
		highspeed.usa \
		highspeed \
		toshiba.usa \
		toshiba \
		greek2


PRINT = print
TOUCH = touch
RM = rm -f
CKASCII = ../../../ckascii/ckascii


.DEFAULT:
	@echo "\"$<\" is missing."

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
ckfiles: $(FILES) $(FONTFILES)
	@echo "The \"`pwd`\" directory checked."

#
# Check ASCII files.
#
ascii:
	@$(CKASCII) $(FILES)
