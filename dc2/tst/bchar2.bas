  10 ! bchar2.bas R1.02 Character definition example from
  20 ! appendix 4 in the DataColor II manual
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
 120 ! Send to DataColor II (and print test message)
 130 ! Form: 'CCCCWWZZZZDDDDDDDDDDDDDDDDDDDDD'
 140 DEF FNDc2%(File%,Cm$,Wi$,Pr$,Ms$)
 150   Pa$=NUM$(LEN(Pr$))
 160   IF LEN(Pa$)<4% Pa$=STRING$(4%-LEN(Pa$),48%)+Pa$
 170   Dcpar$=Cm$+Wi$+Pa$+Pr$
 180   IF Test1%=0% PUT #File%,Dcpar$
 190   IF Test% Z%=FNDisp%(Dcpar$,Ms$) ELSE SLEEP 3%
 200   RETURN 0%
 210 FNEND
 220 ! 
 230 ! Test. Show values output
 240 DEF FNDisp%(Pd$,Md$)
 250   ; Md$;TAB(12%);":";
 260   FOR I%=1% TO LEN(Pd$)
 270     C1%=ASCII(MID$(Pd$,I%,1%))
 280     C1$=NUM$(C1%)
 290     IF C1%>32% AND C1%<127% THEN
 300       ; CHR$(C1%) "   ";
 310     ELSE
 320       ; STRING$(3%-LEN(C1$),48%);C1$;" ";
 330     IFEND
 340     IF (I%/16%)*16%=I% ; : ; TAB(13%);
 350   NEXT I% : ;
 360   GET R$ ! Press any key to continue
 370   RETURN 0%
 380 FNEND
 390 ! 
 400 ! Create generator defining string
 410 ! Each byte is sent as two nibbles, biased
 420 DEF FNSymb$(X$)
 430   Px$="" : FOR I%=1% TO LEN(X$)
 440     A1%=ASCII(MID$(X$,I%,1%))
 450     Px$=Px$+CHR$((A1% AND 255%)/16%+32%,(A1% AND 15%)+32%)
 460   NEXT I%
 470   Cnt%=LEN(Px$)/2% : Px$=CHR$(Cnt%+32%)+Px$
 480   RETURN Px$
 490 FNEND
 500 ! 
 510 ! OPEN a DataColor II window
 520 Par$="30 30 300 200 0 0 300 200 1 0 0 2 0 2 0 0 "
 530 Par$=Par$+"3074 5 0 0 0 0 0 "
 540 ! Note the space which also shall be at the end
 550 Z%=FNDc2%(1%,"OPEN","00",Par$,"Open")
 560 ! 
 570 ! Read the returned window number
 580 IF Test1%=0% GET #1%,A$ COUNT 10% ELSE A$="OPEN990000"
 590 IF Test% ; "Returned from OPEN:" A$
 600 Win$=MID$(A$,5%,2%)
 610 IF Win$="--" THEN
 620   ; "Error creating window!"
 630   CLOSE : STOP
 640 IFEND
 650 ! 
 660 ! ***********************************************
 670 ! Print a text
 680 Par$=CHR$(10%)+"DataColor II Character test"
 690 Z%=FNDc2%(1%,"WRIT",Win$,Par$,"Text")
 700 ! 
 710 ! Define a character generator (no. 1) with max 96
 720 ! characters and the size of the character matrix
 730 ! 6,10. The step values are set to 8,15.
 740 ! 
 750 Par$=CHR$(193%,1%+32%,95%+32%,6%+32%,10%+32%,8%+32%,15%+32%)
 760 Z%=FNDc2%(1%,"WRIT",Win$,Par$,"GENDEF 1")
 770 ! 
 780 ! Define the Greek character BETA as symbol "B".
 790 A$=CHR$(30%,34%,34%,30%,34%,34%,30%,2%,2%,1%)
 800 Par$=CHR$(194%,1%+32%,ASCII("B"))+FNSymb$(A$)
 810 Z%=FNDc2%(1%,"WRIT",Win$,Par$,"Def B")
 820 ! 
 830 ! Example of the use. Write on screen
 840 ! 
 850 ! Posit to 50,50
 860 Par$=CHR$(200%,50%+32%,0%+32%,50%+32%,0%+32%)
 870 Z%=FNDc2%(1%,"WRIT",Win$,Par$,"POS 50,50")
 880 ! 
 890 ! Colour 7
 900 Par$=CHR$(162%,7%+32%)
 910 Z%=FNDc2%(1%,"WRIT",Win$,Par$,"Col 7")
 920 ! 
 930 ! Select character generator 1:
 940 Par$=CHR$(192%,1%+32%)
 950 Z%=FNDc2%(1%,"WRIT",Win$,Par$,"GEN 1")
 960 ! 
 970 ! Display the character:
 980 Z%=FNDc2%(1%,"WRIT",Win$,"B","PRINT B")
 990 ! 
1000 ! Select character generator 0 (=Normal ASCII)
1010 Par$=CHR$(192%,0%+32%)
1020 Z%=FNDc2%(1%,"WRIT",Win$,Par$,"GEN 0")
1030 ! 
1040 ! Display with normal ASCII "= Beta"
1050 Z%=FNDc2%(1%,"WRIT",Win$," = Beta","= Beta")
1060 ! 
1070 ! 
1080 ; "c = Clear,exit:";
1090 GET R$ : IF R$<>"C" AND R$<>"c" GOTO 1090
1100 ;
1110 Z%=FNDc2%(1%,"CLOS",Win$,"","Clear")
1120 CLOSE
1130 END
