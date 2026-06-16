#
# Makefile to administrate the part of the D-WindowC library containing
# VG100 window stream routines.
#

ARFLAGS = r

FILES =	Makefile \
	Makecc1 \
	Makecc2 \
	$(CSRC) \
	winstream.h

CSRC =	wwopen.c \
	wastream.c \
	wustream.c \
	wwinon.c \
	wwinoff.c \
	wwincreat.c \
	wwinalter.c \
	wwinlevel.c \
	wwinstat.c \
	wwinhead.c \
	wwinicon.c \
	wwinrmic.c \
	wwinrm1ic.c \
	wwinflgs.c \
	wwinmpnt.c \
	wwintest.c \
	wwincnt.c \
	wwinchbg.c \
	wwinccmt.c \
	wwincfmt.c \
	wwinrstor.c \
	wwinwpal.c \
	wwinrpal.c \
	wwinksig.c \
	wwinhtst.c \
	wwinelog.c \
	wwindlog.c \
	wwinszrel.c \
	wwinfnkey.c \
	wbox1.c \
	wbox2.c \
	wlarrw.c \
	wrarrw.c \
	wdarrw.c \
	wuarrw.c \
	wltarrw.c \
	wrtarrw.c \
	wdtarrw.c \
	wutarrw.c \
	wcuu.c \
	wcud.c \
	wcuf.c \
	wcub.c \
	wcup.c \
	wil.c \
	wdl.c \
	wech.c \
	wstbm.c \
	wcnl.c \
	wcpl.c \
	wcha.c \
	wcht.c \
	wed.c \
	wel.c \
	wctc.c \
	wcbt.c \
	wvpa.c \
	wtbc.c \
	wsm.c \
	wrm.c \
	wsgr.c \
	wdsr.c \
	wsterm.c \
	wrdmous.c \
	wrd2mous.c \
	wrdkmous.c \
	wrd2kmous.c \
	wrdfsz.c \
	wrd2fsz.c \
	wrdhca.c \
	wrd2hca.c \
	wmove.c \
	wpoint.c \
	wline.c \
	wfill.c \
	wcircle.c \
	warc.c \
	wellipse.c \
	wfcircle.c \
	wpaint.c \
	wepaint.c \
	wclip.c \
	wonhc.c \
	woffhc.c \
	wdefptn.c \
	wpalette.c \
	wscbgfg.c \
	wssbgfg.c \
	wstcur.c \
	wclrall.c \
	wsgopm.c \
	wpsm.c \
	wprm.c \
	wgorg.c \
	wfgen.c \
	wpdsr.c \
	wmvacur.c \
	wmrep.c \
	wsbgrc.c \
	wmvmous.c \
	wcrdmod.c \
	witoa.c \
	wputstr.c \
	wputchr.c \
	wputc.c \
	wgetchr.c \
	wgetc.c \
	wungetc.c \
	wempty.c \
	wflush.c \
	werror.c \
	wfileno.c \
	wpattern.c \
	wcolor.c

PRINT = print
TOUCH = touch
RM = rm -f
CKASCII = ../../../ckascii/ckascii


#
# Compile the library.
#
compile:
	@$(MAKE) -f Makecc1 "ARFLAGS=$(ARFLAGS)"
	@$(MAKE) -f Makecc2 "ARFLAGS=$(ARFLAGS)"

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
ckfiles: $(FILES)
	@echo "The \"`pwd`\" directory checked."

#
# Check ASCII files.
#
ascii:
	@$(CKASCII) $(FILES)
