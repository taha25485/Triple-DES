# A simple Makefile

mycipher: Main.o generatekeys.o encrypt.o decrypt.o 
	gcc -w -o mycipher Main.o generatekeys.o encrypt.o decrypt.o   

generatekeys.o: generatekeys.c ExternalVar.h
	gcc -w -O -c generatekeys.c

encrypt.o: encrypt.c ExternalVar.h
	gcc -w -O -c encrypt.c

decrypt.o: decrypt.c ExternalVar.h
	gcc -w -O -c decrypt.c

Main.o: Main.c ExternalVar.h
	gcc -w -O -c Main.c

clean:
	rm -f Main.o generatekeys.o encrypt.o decrypt.o 
