CC = gcc
CFLAGS = -Wall -Wextra -std=gnu11

tournoi.exe : main.o arbre.o match.o competition.o sauvegarde.o affichage.o menu.o
	$(CC) -o tournoi.exe main.o arbre.o match.o competition.o sauvegarde.o affichage.o menu.o

main.o : main.c competition.h menu.h
	$(CC) $(CFLAGS) -c main.c

arbre.o : arbre.c arbre.h
	$(CC) $(CFLAGS) -c arbre.c

match.o : match.c match.h arbre.h
	$(CC) $(CFLAGS) -c match.c

competition.o : competition.c competition.h arbre.h match.h
	$(CC) $(CFLAGS) -c competition.c

sauvegarde.o : sauvegarde.c sauvegarde.h competition.h
	$(CC) $(CFLAGS) -c sauvegarde.c

affichage.o : affichage.c affichage.h competition.h
	$(CC) $(CFLAGS) -c affichage.c

menu.o : menu.c menu.h competition.h arbre.h match.h affichage.h sauvegarde.h
	$(CC) $(CFLAGS) -c menu.c

clean :
	rm -f *.o tournoi.exe
