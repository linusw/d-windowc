      PROGRAM DWINC
C
C     Program to test the D-WindowC F77 library interface.
C
      INTEGER FD
      INTEGER NEWWIN
C
      FD = NEWWIN(0)
      IF (FD .LT. 0) THEN
          WRITE (*,*) 'Failed to create window.'
          STOP
      END IF
      STOP
      END
C
C     This function opens and creates a new window.
C     It returns the file descriptor for the window, or -1 if error.
C
      INTEGER FUNCTION NEWWIN(X)
      INTEGER X
C
      INCLUDE '../inc/dwinc.inc'
C
      INTEGER FD
      INTEGER ENO
      INTEGER WDAT(WDSIZE)
      INTEGER FDOPEN
      INTEGER WCREAT
C
      FD = FDOPEN('/dev/dwh0', ENO)
      WDAT(WDVXOR) = 500
      WDAT(WDVYOR) = 300
      WDAT(WDVXSZ) = 100
      WDAT(WDVYSZ) = 100
      WDAT(WDWXOR) = 0
      WDAT(WDWYOR) = 0
      WDAT(WDWXSZ) = 100
      WDAT(WDWYSZ) = 100
      WDAT(WDBBCL) = 1
      WDAT(WDBFCL) = 0
      WDAT(WDWBCL) = 1
      WDAT(WDWFCL) = 0
      WDAT(WDIMSK) = 0
      WDAT(WDBORD) = DLBORD
      WDAT(WDSYMB) = 0
      WDAT(WDBOX) = BXHSCR + BXVSCR + BXSIZE + BXMOVE
      WDAT(WDFLAG) = WSTEXT + WIEXBF + WCURON
      WDAT(WDTTYP) = VG100
      WDAT(WDTFLG) = 0
      WDAT(WDCLSG) = 0
      WDAT(WDCHSG) = 0
      WDAT(WDTSG) = 0
      WDAT(WDNTSG) = 0
      IF (WCREAT(FD, WDAT, ENO) .NE. 0) THEN
          FD = -1
      END IF
      NEWWIN = FD
      RETURN
      END
