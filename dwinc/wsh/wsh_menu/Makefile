#
# Makefile for the window shell menu files.
#

H = ../h
I = ../../include

FILES =	Makefile \
	simple.wsh \
	diab.wsh \
	unixexb.wsh \
	pan.wsh \
	telelogic.wsh \
	bad.wsh

TARGETS = simple \
	  diab \
	  unixexb \
	  pan \
	  telelogic \
	  bad

PRINT = print
TOUCH = touch
WSHPP = ../wshpp/obj.$(HOSTMACHINE)/wshpp
RM = rm -f
CKASCII = ../../../ckascii/ckascii


#
# Compile the menus.
#
menucompile: $(TARGETS)

simple:	simple.wsh \
	$(WSHPP)
	$(WSHPP) -q $@.wsh -o $@

diab:	diab.wsh \
	$(WSHPP)
	$(WSHPP) -q $@.wsh -o $@

unixexb: unixexb.wsh \
	 $(WSHPP)
	$(WSHPP) -q $@.wsh -o $@

pan:	pan.wsh \
	$(WSHPP)
	$(WSHPP) -q $@.wsh -o $@

telelogic: telelogic.wsh \
	   $(WSHPP)
	$(WSHPP) -q $@.wsh -o $@

bad:	bad.wsh \
	$(WSHPP)
	$(WSHPP) -q $@.wsh -o $@

#
# Remove all binary files.
#
cleanup:
	$(RM) $(TARGETS)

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
# Check that files are present.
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
