#
# palset 
# Johan Lagerros
#

CFLAGS= -O -I../../include/dwinc

palset: pal.o palset.o
	cc -o palset pal.o palset.o

pal.o: pal.c pal.h

palset.o: palset.c pal.h
