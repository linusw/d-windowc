#
# Makefile to administrate the D-WindowC window utility commands.
#

I = ../include/dwinc

FILES =	Makefile \
	$(CSRC)

CSRC =	tactivate.c \
	wopen.c \
	walter.c \
	whead.c \
	wicon.c \
	rmicon.c \
	wtop.c \
	wcolmap.c \
	wfontmap.c \
	wstat.c \
	wlog.c \
	wszrel.c \
	wfnkey.c \
	pwopen.c

TARGETS = obj.$(MACHINE)/tactivate \
	  obj.$(MACHINE)/wactivate \
	  obj.$(MACHINE)/wopen \
	  obj.$(MACHINE)/walter \
	  obj.$(MACHINE)/whead \
	  obj.$(MACHINE)/wicon \
	  obj.$(MACHINE)/rmicon \
	  obj.$(MACHINE)/wtop \
	  obj.$(MACHINE)/wcolmap \
	  obj.$(MACHINE)/wfontmap \
	  obj.$(MACHINE)/wstat \
	  obj.$(MACHINE)/wlog \
	  obj.$(MACHINE)/wszrel \
	  obj.$(MACHINE)/wfnkey \
	  obj.$(MACHINE)/pwopen


CC = $(CCOMP)
CFLAGS = $(ECFLAGS) -O -n -I$I
PRINT = print
TOUCH = touch
RM = rm -f
CKASCII = ../../ckascii/ckascii


.DEFAULT:
	@echo "\"$<\" is missing."


#
# Compile and link the window utility commands.
#
compile:	$(TARGETS)

obj.$(MACHINE)/tactivate:	tactivate.c \
				$I/dwincmac.h	
	$(CC) $(CFLAGS) tactivate.c -o $@

obj.$(MACHINE)/wactivate:	wopen.c \
				$I/dwinc.h \
				$I/dwincmac.h \
				$I/adm3a.h
	$(CC) $(CFLAGS) -DWACTIVATE wopen.c -o $@

obj.$(MACHINE)/wopen:		wopen.c \
				$I/dwinc.h \
				$I/dwincmac.h \
				$I/adm3a.h
	$(CC) $(CFLAGS) wopen.c -o $@

obj.$(MACHINE)/walter:		walter.c \
				$I/dwinc.h \
				$I/dwincmac.h
	$(CC) $(CFLAGS) walter.c -o $@

obj.$(MACHINE)/whead:		whead.c \
				$I/dwinc.h \
				$I/dwincmac.h	
	$(CC) $(CFLAGS) whead.c -o $@

obj.$(MACHINE)/wicon:		wicon.c \
				$I/dwinc.h \
				$I/dwincmac.h	
	$(CC) $(CFLAGS) wicon.c -o $@

obj.$(MACHINE)/rmicon:		rmicon.c \
				$I/dwincmac.h	
	$(CC) $(CFLAGS) rmicon.c -o $@

obj.$(MACHINE)/wtop:		wtop.c \
				$I/dwincmac.h	
	$(CC) $(CFLAGS) wtop.c -o $@

obj.$(MACHINE)/wcolmap:		wcolmap.c \
				$I/dwinc.h \
				$I/dwincmac.h	
	$(CC) $(CFLAGS) wcolmap.c -o $@

obj.$(MACHINE)/wfontmap:	wfontmap.c \
				$I/dwinc.h \
				$I/dwincmac.h	
	$(CC) $(CFLAGS) wfontmap.c -o $@

obj.$(MACHINE)/wstat:		wstat.c \
				$I/dwinc.h \
				$I/dwincmac.h	
	$(CC) $(CFLAGS) wstat.c -o $@

obj.$(MACHINE)/wlog:		wlog.c \
				$I/dwinc.h \
				$I/dwincmac.h
	$(CC) $(CFLAGS) wlog.c -o $@

obj.$(MACHINE)/wszrel:		wszrel.c \
				$I/dwincmac.h \
				$I/dwinc.h
	$(CC) $(CFLAGS) wszrel.c -o $@

obj.$(MACHINE)/wfnkey:		wfnkey.c \
				$I/dwincmac.h \
				$I/dwinc.h
	$(CC) $(CFLAGS) wfnkey.c -o $@

obj.$(MACHINE)/pwopen:		pwopen.c \
				$I/dwinc.h \
				$I/dwincmac.h	
	$(CC) -DPICTINT $(CFLAGS) pwopen.c -o $@

#
# Print all recently changed files.
#
print: $(FILES)
	$(PRINT) $?
	$(TOUCH) $@

#
# Remove all object files.
#
cleanup:
	$(RM) $(TARGETS)

#
# Remove the 'print' file.
#
pclean:
	$(RM) print

#
# Check that all files are present.
#
ckfiles: $(FILES)
	@echo "The \"`pwd`\" directory checked."

#
# Check ASCII files.
#
ascii:
	@$(CKASCII) $(FILES)
