C
C This file contains contains constant declarations for the F77 language
C interface for the D-WindowC window handler.
C

C
C Maximal number of windows.
C
      INTEGER MAXWIN
      PARAMETER (MAXWIN = 16)

C
C The width and height of the screen.
C
C The width of the screen.
      INTEGER WSCRN
      PARAMETER (WSCRN = 1024)
C The height of the screen.
      INTEGER HSCRN
      PARAMETER (HSCRN = 768)

C
C Different terminal types.
C
C VG100 (ANSI/VT100).
      INTEGER VG100
      PARAMETER (VG100 = 0)
C VG200 (ANSI/VT200).
      INTEGER VG200
      PARAMETER (VG200 = 1)
C Tektronix 4105.
      INTEGER T4105
      PARAMETER (T4105 = 2)
C Tektronix 4010
      INTEGER T4010
      PARAMETER (T4010 = 3)
C Lear Siegler ADM-3A.
      INTEGER ADM3A
      PARAMETER (ADM3A = 4)
C Code for last terminal.
      INTEGER MAXTRM
      PARAMETER (MAXTRM = 4)

C
C Different border types. The constants which looks like XXXXBD where X
C is either S or D stands for a combination of Single and Double lines
C borders. The first letter is the left side, the second the right side, the
C third the upper side, and the fourth the lower side.
C
C No border.
      INTEGER NOBORD
      PARAMETER (NOBORD = 0)
C Single line border.
      INTEGER SLBORD
      PARAMETER (SLBORD = 1)
C Double lines border.
      INTEGER DLBORD
      PARAMETER (DLBORD = 2)
C
      INTEGER DSSSBD
      PARAMETER (DSSSBD = 3)
      INTEGER SDSSBD
      PARAMETER (SDSSBD = 4)
      INTEGER SSDSBD
      PARAMETER (SSDSBD = 5)
      INTEGER SSSDBD
      PARAMETER (SSSDBD = 6)
      INTEGER DDSSBD
      PARAMETER (DDSSBD = 7)
      INTEGER DSDSBD
      PARAMETER (DSDSBD = 8)
      INTEGER DSSDBD
      PARAMETER (DSSDBD = 9)
      INTEGER SDDSBD
      PARAMETER (SDDSBD = 10)
      INTEGER SDSDBD
      PARAMETER (SDSDBD = 11)
      INTEGER SSDDBD
      PARAMETER (SSDDBD = 12)
      INTEGER DDDSBD
      PARAMETER (DDDSBD = 13)
      INTEGER DDSDBD
      PARAMETER (DDSDBD = 14)
      INTEGER DSDDBD
      PARAMETER (DSDDBD = 15)
      INTEGER SDDDBD
      PARAMETER (SDDDBD = 16)

C
C The width of single line and double lines borders.
C
C Single line border.
      INTEGER SLBW
      PARAMETER (SLBW = 3)
C Double lines border.
      INTEGER DLBW
      PARAMETER (DLBW = 21)

C
C Border boxes flags.
C
C Horizontal scroll boxes present.
      INTEGER BXHSCR
      PARAMETER (BXHSCR = 1)
C Vertical scroll boxes present.
      INTEGER BXVSCR
      PARAMETER (BXVSCR = 2)
C Close box present.
      INTEGER BXCLOS
      PARAMETER (BXCLOS = 4)
C Size box present.
      INTEGER BXSIZE
      PARAMETER (BXSIZE = 8)
C Move box present.
      INTEGER BXMOVE
      PARAMETER (BXMOVE = 16)

C
C Window flags.
C
C Window overlapped flag.
      INTEGER WOVRLP
      PARAMETER (WOVRLP = 1)
C Save bitmap of window.
      INTEGER WSBMAP
      PARAMETER (WSBMAP = 2)
C Save text contents of window.
      INTEGER WSTEXT
      PARAMETER (WSTEXT = 4)
C Size in units of symbol boxes.
      INTEGER WTXTSZ
      PARAMETER (WTXTSZ = 8)
C Window locked on level 0.
      INTEGER WLOCK
      PARAMETER (WLOCK = 16)
C Window must not be overlapped.
      INTEGER WNOVER
      PARAMETER (WNOVER = 32)
C The window must not be moved or change size.
      INTEGER WNOMOV
      PARAMETER (WNOMOV = 64)
C The whole virtual screen must be visible.
      INTEGER WASCR
      PARAMETER (WASCR = 128)
C Special window.
      INTEGER WSPEC
      PARAMETER (WSPEC = 256)
C Ignore keyboard input.
      INTEGER WIKYBD
      PARAMETER (WIKYBD = 512)
C Invert by exchange fore- and back-ground colours.
      INTEGER WIEXBF
      PARAMETER (WIEXBF = 1024)
C Symbol cursor on.
      INTEGER WCURON
      PARAMETER (WCURON = 2048)
C Symbol cursor blink on.
      INTEGER WBLNON
      PARAMETER (WBLNON = 4096)

C
C Size of and index into the integer array used when creating a window.
C
C The size of the array.
      INTEGER WDSIZE
      PARAMETER (WDSIZE = 23)
C X coordinate of lower left corner of virtual screen.
      INTEGER WDVXOR
      PARAMETER (WDVXOR = 1)
C Y coordinate of lower left corner of virtual screen.
      INTEGER WDVYOR
      PARAMETER (WDVYOR = 2)
C Width of the virtual screen.
      INTEGER WDVXSZ
      PARAMETER (WDVXSZ = 3)
C Height of the virtual screen.
      INTEGER WDVYSZ
      PARAMETER (WDVYSZ = 4)
C X coordinate of the lower left corner of the window.
      INTEGER WDWXOR
      PARAMETER (WDWXOR = 5)
C Y coordinate of the lower left corner of the window.
      INTEGER WDWYOR
      PARAMETER (WDWYOR = 6)
C Width of the window.
      INTEGER WDWXSZ
      PARAMETER (WDWXSZ = 7)
C Height of the window.
      INTEGER WDWYSZ
      PARAMETER (WDWYSZ = 8)
C Border background colour.
      INTEGER WDBBCL
      PARAMETER (WDBBCL = 9)
C Border foreground colour.
      INTEGER WDBFCL
      PARAMETER (WDBFCL = 10)
C Window background colour.
      INTEGER WDWBCL
      PARAMETER (WDWBCL = 11)
C Window foreground colour.
      INTEGER WDWFCL
      PARAMETER (WDWFCL = 12)
C Invert mask.
      INTEGER WDIMSK
      PARAMETER (WDIMSK = 13)
C Border type.
      INTEGER WDBORD
      PARAMETER (WDBORD = 14)
C Initial symbol (font) generator.
      INTEGER WDSYMB
      PARAMETER (WDSYMB = 15)
C Border boxes.
      INTEGER WDBOX
      PARAMETER (WDBOX = 16)
C Window flags.
      INTEGER WDFLAG
      PARAMETER (WDFLAG = 17)
C Terminal type.
      INTEGER WDTTYP
      PARAMETER (WDTTYP = 18)
C Terminal flags.
      INTEGER WDTFLG
      PARAMETER (WDTFLG = 19)
C Close box signal.
      INTEGER WDCLSG
      PARAMETER (WDCLSG = 20)
C Window change signal.
      INTEGER WDCHSG
      PARAMETER (WDCHSG = 21)
C Move to top level signal.
      INTEGER WDTSG
      PARAMETER (WDTSG = 22)
C Move from top level signal.
      INTEGER WDNTSG
      PARAMETER (WDNTSG = 23)

C
C Flags used when setting up an icon.
C
C Send when left button pressed.
      INTEGER IBEGIN
      PARAMETER (IBEGIN = 1)
C Send when left button released.
      INTEGER IEND
      PARAMETER (IEND = 2)
C Invert by exchanging fore- and back-ground coulours.
      INTEGER IIEXBF
      PARAMETER (IIEXBF = 4)
C Send when enter area.
      INTEGER IENTER
      PARAMETER (IENTER = 8)
C Send when leave area.
      INTEGER ILEAVE
      PARAMETER (ILEAVE = 16)
C Only send if pending read request.
      INTEGER IRQST
      PARAMETER (IRQST = 32)
C Check if fulfilled on set up.
      INTEGER ISETCK
      PARAMETER (ISETCK = 64)
C Send only if level zero.
      INTEGER ILZERO
      PARAMETER (ILZERO = 128)
C Size in units of symbol boxes.
      INTEGER ITXTSZ
      PARAMETER (ITXTSZ = 256)

C
C Max. length of icon report sequence.
C
      INTEGER ISQLEN
      PARAMETER (ISQLEN = 16)

C
C Max. length of window header.
C
      INTEGER HDRSIZ
      PARAMETER (HDRSIZ = 48)

C
C Flags used to set up a window header.
C
C Invert header.
      INTEGER HINVHD
      PARAMETER (HINVHD = 1)
C Invert top header.
      INTEGER HINVTP
      PARAMETER (HINVTP = 2)

C
C The size of the colour map table.
C
      INTEGER CMAPSZ
      PARAMETER (CMAPSZ = 256)

C
C The size of the font map table.
C
      INTEGER FMAPSZ
      PARAMETER (FMAPSZ = 2 * 256)
C
C Highest allowed font number (the lowest is 0).
C
      INTEGER FMAXNO
      PARAMETER (FMAXNO = 9999)

C
C Error codes.
C
C No more entry left.
      INTEGER VNOENT
      PARAMETER (VNOENT = -1)
C Illegal parameter.
      INTEGER VILPAR
      PARAMETER (VILPAR = -2)
C Virtual screen is too small.
      INTEGER VSMALL
      PARAMETER (VSMALL = -3)
C Failed because of locked or non-lapable window.
      INTEGER VLORO
      PARAMETER (VLORO = -4)
C The whole virtual screen must be visible.
      INTEGER VASCR
      PARAMETER (VASCR = -5)
C Out of memory.
      INTEGER VNOMEM
      PARAMETER (VNOMEM = -6)
C Symbol (font) generator is not defined.
      INTEGER VNOSYM
      PARAMETER (VNOSYM = -7)
C Window is not open.
      INTEGER VNOOPN
      PARAMETER (VNOOPN = -8)
C Special window.
      INTEGER VSPEC
      PARAMETER (VSPEC = -9)
C Window must not be moved or change size.
      INTEGER VNOMOV
      PARAMETER (VNOMOV = -10)
C Icon is put on another icon.
      INTEGER VONIC
      PARAMETER (VONIC = -11)
C Still used.
      INTEGER VUSED
      PARAMETER (VUSED = -12)
C Not defined.
      INTEGER VNODEF
      PARAMETER (VNODEF = -13)
C Does not fit.
      INTEGER VFIT
      PARAMETER (VFIT = -14)
C The window is already created.
      INTEGER VALRCR
      PARAMETER (VALRCR = -15)
C The window has not been created yet.
      INTEGER VNOTCR
      PARAMETER (VNOTCR = -16)
