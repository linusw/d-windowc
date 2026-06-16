#
# Makefile to compile, print, etc. the D-WindowC "toolkit" library.
#

I = ../include/dwinc

FILES = Makefile \
	$I/vg100io.h

TARGET = lib/obj.$(MACHINE)/libdwinc.a

CD = cd
MAKE = make
PRINT = print
TOUCH = touch
RM = rm -f
CKASCII = ../../ckascii/ckascii

#
# Compile.
#
compile:
	$(CD) win_stream ; $(MAKE) ARFLAGS=r
	$(CD) file_stream ; $(MAKE) ARFLAGS=r
	$(CD) win_string ; $(MAKE) ARFLAGS=r
	$(CD) win_fd ; $(MAKE) ARFLAGS=r
	$(CD) win_rqst ; $(MAKE) ARFLAGS=r
	$(CD) lib ; $(MAKE)
	$(CD) f77_interface ; $(MAKE) ARFLAGS=r

#
# Quick compile. May be used when the object libraries are not present.
#
qcompile:
	$(CD) win_stream ; $(MAKE) ARFLAGS=q
	$(CD) file_stream ; $(MAKE) ARFLAGS=q
	$(CD) win_string ; $(MAKE) ARFLAGS=q
	$(CD) win_fd ; $(MAKE) ARFLAGS=q
	$(CD) win_rqst ; $(MAKE) ARFLAGS=q
	$(CD) lib ; $(MAKE)
	$(CD) f77_interface ; $(MAKE) ARFLAGS=q

#
# Print all recently changed files.
#
printall:
	$(MAKE) print
	$(CD) win_stream ; $(MAKE) print
	$(CD) file_stream ; $(MAKE) print
	$(CD) win_string ; $(MAKE) print
	$(CD) win_fd ; $(MAKE) print
	$(CD) win_rqst ; $(MAKE) print
	$(CD) lib ; $(MAKE) print
	$(CD) f77_interface ; $(MAKE) printall

print: $(FILES)
	$(PRINT) $?
	$(TOUCH) $@

#
# Remove object files.
#
cleanup:
	$(MAKE) clean
	$(CD) lib ; $(MAKE) cleanup
	$(CD) f77_interface ; $(MAKE) cleanup

clean:
	$(RM) $(TARGET)

#
# Remove all 'print' files.
#
pcleanall:
	$(MAKE) pclean
	$(CD) win_stream ; $(MAKE) pclean
	$(CD) file_stream ; $(MAKE) pclean
	$(CD) win_string ; $(MAKE) pclean
	$(CD) win_fd ; $(MAKE) pclean
	$(CD) win_rqst ; $(MAKE) pclean
	$(CD) lib ; $(MAKE) pclean
	$(CD) f77_interface ; $(MAKE) pclean

pclean:
	$(RM) print

#
# Check that all files are present.
#
ckallfiles:
	@$(MAKE) ckfiles
	@$(CD) win_stream ; $(MAKE) ckfiles
	@$(CD) file_stream ; $(MAKE) ckfiles
	@$(CD) win_string ; $(MAKE) ckfiles
	@$(CD) win_fd ; $(MAKE) ckfiles
	@$(CD) win_rqst ; $(MAKE) ckfiles
	@$(CD) lib ; $(MAKE) ckfiles
	@$(CD) f77_interface ; $(MAKE) ckallfiles

.DEFAULT:
	@echo "\"$<\" is missing."

ckfiles: $(FILES)
	@echo "The \"`pwd`\" directory checked."

#
# Check all ASCII files.
#
allascii:
	$(MAKE) ascii
	$(CD) win_stream ; $(MAKE) ascii
	$(CD) file_stream ; $(MAKE) ascii
	$(CD) win_string ; $(MAKE) ascii
	$(CD) win_fd ; $(MAKE) ascii
	$(CD) win_rqst ; $(MAKE) ascii
	$(CD) lib ; $(MAKE) ascii
	$(CD) f77_interface ; $(MAKE) allascii

ascii:
	@$(CKASCII) $(FILES)
