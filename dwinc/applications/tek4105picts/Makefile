#
# Makefile for the Tektronix 4105 picture files.
#

PRINT = print
TOUCH = touch
RM = rm -f
CKASCII = ../../../ckascii/ckascii

FILES =	Makefile \
	README

PICTS =	car \
	crops2d \
	crops3d \
	fillp \
	flymo \
	garfie \
	holcroft \
	honda \
	intro \
	lake.cd \
	molec \
	permian2 \
	permian3 \
	pie \
	sa \
	super \
	tiger.cd \
	unicorn \
	wizard \
	world

#
# Print all recently changed files.
#
print:	$(FILES)
	$(PRINT) $?
	$(TOUCH) $@

#
# Remove the 'print' file.
#
pclean:
	$(RM) print

#
# Check that files are present.
#
.DEFAULT:
	@echo "\"$<\" is missing."

ckfiles: $(FILES) $(PICTS)
	@echo "The \"`pwd`\" directory checked."

#
# Check ASCII files.
#
ascii:
	@$(CKASCII) $(FILES)
