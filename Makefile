main: obj/main.o obj/matrice.o obj/serpent.o obj/jeu.o obj/menu.o obj/sauvegarde.o
	mkdir -p bin
	gcc obj/main.o obj/matrice.o obj/serpent.o obj/jeu.o obj/menu.o obj/sauvegarde.o -o main

obj/main.o: src/main.c
	mkdir -p obj
	gcc -Wall -Iheader -c src/main.c -o obj/main.o

obj/matrice.o: src/matrice.c
	mkdir -p obj
	gcc -Wall -Iheader -c src/matrice.c -o obj/matrice.o

obj/serpent.o: src/serpent.c
	mkdir -p obj
	gcc -Wall -Iheader -c src/serpent.c -o obj/serpent.o

obj/jeu.o: src/jeu.c
	mkdir -p obj
	gcc -Wall -Iheader -c src/jeu.c -o obj/jeu.o

obj/menu.o: src/menu.c
	mkdir -p obj
	gcc -Wall -Iheader -c src/menu.c -o obj/menu.o

obj/sauvegarde.o: src/sauvegarde.c
	mkdir -p obj
	gcc -Wall -Iheader -c src/sauvegarde.c -o obj/sauvegarde.o

clean:
	rm -f obj/*.o main