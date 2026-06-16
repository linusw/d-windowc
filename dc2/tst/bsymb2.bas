  10 ! bsymb2.bas R1.02 Symbol definition example from
  20 ! Appenix 3 in the DataColor II manual
  30 ! (In D-Basic V for DS90)
  40 INTEGER : EXTEND
  50 Test%=1% ! Set non-zero for test messages
  60 Test1%=0% ! Set non-zero avoid DataColor outputs
  70 DIM Par$=100%,Dcpar$=100%
  80 ! 
  90 Outfile$="/dev/lp"
 100 IF Test1%=0% OPEN Outfile$ AS FILE 1% MODE 2%+2%^16%
 105 SYSTEM ("stty -parenb cs8 -opost -istrip -h clocal ixon raw 9600 </dev/lp")
 110 ! 
 120 ! ********************************************
 130 ! Define functions
 140 ! 
 150 ! Send to DataColor II (and print test message)
 160 ! Form: 'CCCCWWZZZZDDDDDDDDDDDDDDDDDDDDD'
 170 DEF FNDc2%(File%,Cm$,Wi$,Pr$,Ms$)
 180   Pa$=NUM$(LEN(Pr$))
 190   IF LEN(Pa$)<4% Pa$=STRING$(4%-LEN(Pa$),48%)+Pa$
 200   Dcpar$=Cm$+Wi$+Pa$+Pr$
 210   IF Test1%=0% PUT #File%,Dcpar$
 220   IF Test% Z%=FNDisp%(Dcpar$,Ms$) ELSE SLEEP 3%
 230   RETURN 0%
 240 FNEND
 250 ! 
 260 ! Test. Show values output
 270 DEF FNDisp%(Pd$,Md$)
 280   ; Md$;TAB(12%);":";
 290   FOR I%=1% TO LEN(Pd$)
 300     C1%=ASCII(MID$(Dcpar$,I%,1%))
 310     C1$=NUM$(C1%)
 320     IF C1%>32% AND C1%<127% THEN
 330       ; CHR$(C1%) "   ";
 340     ELSE
 350       ; STRING$(3%-LEN(C1$),48%);C1$;" ";
 360     IFEND
 370     IF (I%/16%)*16%=I% ; : ; TAB(13%);
 380   NEXT I% : ;
 390   GET R$ ! Press any key to continue
 400   RETURN 0%
 410 FNEND
 420 ! 
 430 ! Create generator defining string
 440 ! Each byte is sent as two nibbles, biased
 450 DEF FNSymb$(X$)
 460   Px$="" : FOR I%=1% TO LEN(X$)
 470     A1%=ASCII(MID$(X$,I%,1%))
 480     Px$=Px$+CHR$((A1% AND 255%)/16%+32%,(A1% AND 15%)+32%)
 490   NEXT I%
 500   Cnt%=LEN(Px$)/2% : Px$=CHR$(Cnt%+32%)+Px$
 510   RETURN Px$
 520 FNEND
 530 ! 
 540 ! *******************************************
 550 ! OPEN a DataColor II window
 560 Par$="90 90 640 512 0 0 640 512 1 0 0 2 0 2 0 0 "
 570 Par$=Par$+"3074 5 0 0 0 0 0 "
 580 ! Note the space which also shall be at the end
 590 Z%=FNDc2%(1%,"OPEN","00",Par$,"Open")
 600 ! 
 610 ! Read the returned window number
 620 IF Test1%=0% GET #1%,A$ COUNT 10% ELSE A$="OPEN990000"
 630 IF Test% ; "Returned from OPEN:" A$
 640 Win$=MID$(A$,5%,2%)
 650 IF Win$="--" THEN
 660   ; "Error creating window!"
 670   CLOSE : STOP
 680 IFEND
 690 ! 
 700 ! ********************************************
 710 ! Print a text
 720 Par$=CHR$(10%)+"DataColor II Symbol test"
 730 Z%=FNDc2%(1%,"WRIT",Win$,Par$,"Text")
 740 ! 
 750 ! ******************************************
 760 ! Define symbols in DataColor II
 770 ! 
 780 ! Define a symbol generator (no.16) with max
 790 ! 96 symbols, and with Xstep=8, Ystep=15
 800 ! 
 810 Par$=CHR$(193%,16%+32%,95%+32%,8%+32%,15%+32%,8%+32%,15%+32%)
 820 Z%=FNDc2%(1%,"WRIT",Win$,Par$,"GENDEF 16")
 830 ! 
 840 ! Define a symbol for a container, which
 850 ! shall be addressed with the character "U"
 860 ! in this symbol generator.
 870 ! 
 880 A$=CHR$(210%,203%,1%,204%,50%,202%,50%)
 890 A$=A$+CHR$(233%,15%,0%,-60%,204%,50%,255%)
 900 Par$=CHR$(194%,16%+32%,ASCII("U"))+FNSymb$(A$)
 910 Z%=FNDc2%(1%,"WRIT",Win$,Par$,"Def U")
 920 ! 
 930 ! Define a symbol,which fills the bottom of
 940 ! the container above.
 950 ! The symbol shall be addressed as the
 960 ! character "u".
 970 ! 
 980 A$=CHR$(211%,205%,28%,203%,2%,202%,1%,212%,232%,255%)
 990 Par$=CHR$(194%,16%+32%,ASCII("u"))+FNSymb$(A$)
1000 Z%=FNDc2%(1%,"WRIT",Win$,Par$,"Def u")
1010 ! 
1020 ! Define a symbol,which fills one part of the
1030 ! cylinder, 5 steps high, and move the
1040 ! position 5 steps up to prepare for the next
1050 ! command. The symbol shall be addressed as
1060 ! the character "+".
1070 ! 
1080 A$=CHR$(212%,242%,28%,5%,211%,207%,28%,254%,0%,5%,255%)
1090 Par$=CHR$(194%,16%+32%,ASCII("+"))+FNSymb$(A$)
1100 Z%=FNDc2%(1%,"WRIT",Win$,Par$,"Def +")
1110 ! 
1120 ! Define a symbol, which removes the colour
1130 ! from the container in one slice, 5 steps
1140 ! high, and moves the position down at the
1150 ! same time. The symbol shall be addressed as
1160 ! the character "-".
1170 ! 
1180 A$=CHR$(208%,242%,28%,-5%,211%,207%,28%,254%,0%,-5%,255%)
1190 Par$=CHR$(194%,16%+32%,ASCII("-"))+FNSymb$(A$)
1200 Z%=FNDc2%(1%,"WRIT",Win$,Par$,"Def -")
1210 ! 
1220 ! **************************************
1230 ! Example displaying the symbols
1240 ! 
1250 ! Example of the use of the above container
1260 ! symbols. The container shall be at the
1270 ! position 100,100 on the screen and
1280 ! filled from the bottom and up and
1290 ! then emptied, as any keys are pressed.
1300 ! 
1310 ! Posit to the absolute position 100,100:
1320 Par$=CHR$(200%,36%+32%,1%+32%,36%+32%,1%+32%)
1330 Z%=FNDc2%(1%,"WRIT",Win$,Par$,"POS 100,100")
1340 ! 
1350 ! Select symbol generator 16
1360 Par$=CHR$(192%,16%+32%)
1370 Z%=FNDc2%(1%,"WRIT",Win$,Par$,"GEN 16")
1380 ! 
1390 ! Draw the U-shape with bottom and two layers
1400 Z%=FNDc2%(1%,"WRIT",Win$,"U","U")
1410 Z%=FNDc2%(1%,"WRIT",Win$,"u","u")
1420 Z%=FNDc2%(1%,"WRIT",Win$,"+","+")
1430 Z%=FNDc2%(1%,"WRIT",Win$,"+","+")
1440 ! 
1450 ! Fill the container 20 steps more (=4 layers)
1460 Z%=FNDc2%(1%,"WRIT",Win$,"++++","4 up ++++")
1470 ! 
1480 ! Lower the container level
1490 Z%=FNDc2%(1%,"WRIT",Win$,"---","3 down ---")
1500 Z%=FNDc2%(1%,"WRIT",Win$,"-","- down")
1510 Z%=FNDc2%(1%,"WRIT",Win$,"-","- down")
1520 Z%=FNDc2%(1%,"WRIT",Win$,"-","- down")
1530 ! 
1540 ; "c = Clear,exit:";
1550 GET R$ : IF R$<>"C" AND R$<>"c" GOTO 1550
1560 ;
1570 Z%=FNDc2%(1%,"CLOS",Win$,"","Clear")
1580 CLOSE
1590 END
