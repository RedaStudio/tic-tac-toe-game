#ifndef XOFUNC_H
#define XOFUNC_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <conio.h>
#include <windows.h>


// PLAYER INFORMATION
void MainGame(char *player1, char *player2,
              char *player1Mark, char *player2Mark,
              int *totalRounds)
{
    char selectedPlayer[20];
    char playerCheck;
    int validPlayer = 0;

    printf("\n\n\t\t\t\t");
    textcolor(14);
    cprintf("///TIC TAC TOE GAME///");

    printf("\n\n");
    printf("\t\tEntrer Le Nom du joueur 1: ");

    fflush(stdin);
    gets(player1);

    // Enter player 2 name
    do
    {
        playerCheck = 0;

        printf("\t\tEntrer Le Nom du joueur 2: ");
        gets(player2);

        if(strcmp(player1, player2) == 0)
        {
            MessageBox(0,
                       "Entrer Un nom different au joueur 1",
                       "Message D'Erreur",
                       16);

            playerCheck = 1;
        }

    } while(playerCheck == 1);

    // Select X mark
    do
    {
        printf("\t\tQuel Joueur veut prendre le signe (X) \"Entrer Le nom\": ");
        gets(selectedPlayer);

        if(strcmp(player1, selectedPlayer) == 0)
        {
            *player1Mark = 'X';
            *player2Mark = 'O';

            validPlayer = 1;
        }
        else if(strcmp(player2, selectedPlayer) == 0)
        {
            *player1Mark = 'O';
            *player2Mark = 'X';

            validPlayer = 1;
        }
        else
        {
            printf("\t\tErreur, Le Nom Invalide.\n");
        }

    } while(validPlayer == 0);

    // Number of rounds
    do
    {
        printf("\t\tCombien de manche voulez-vous jouer: ");
        scanf("%d", totalRounds);

        if(*totalRounds <= 0)
            printf("\t\tVeuillez entrer un nombre positif.\n");

    } while(*totalRounds <= 0);
}


// GAME BOARD
void DisplayPlatform(char *cases,
                     char *player1, char *player2,
                     char player1Mark, char player2Mark,
                     int player1Wins, int player1Losses,
                     int player2Wins, int player2Losses)
{
    clrscr();

    printf("\n\n\t\t\t\t\t     ");

    textcolor(14);
    cprintf("/// TIC TAC TOE GAME ///");

    printf("\n\n\n\t\t\t");

    printf("Le Joueur 1 : %s (%c) \t\t\t Le joueur 2 : %s (%c)",
           player1, player1Mark, player2, player2Mark);

    printf("\n\n\n\t\t\t");

    printf("Win : %d | Lose : %d \t\t\t Win : %d | Lose : %d",
           player1Wins, player1Losses,
           player2Wins, player2Losses);

    printf("\n\n\n");

    printf("\t\t\t\t\t       ÚÄÄÄÄÄÂÄÄÄÄÄÂÄÄÄÄÄ¿\n");
    printf("\t\t\t\t\t       ³     ³     ³     ³\n");

    printf("\t\t\t\t\t       ³  %c  ³  %c  ³  %c  ³\n",
           cases[1], cases[2], cases[3]);

    printf("\t\t\t\t\t       ³     ³     ³     ³\n");
    printf("\t\t\t\t\t       ÃÄÄÄÄÄÅÄÄÄÄÄÅÄÄÄÄÄ´\n");
    printf("\t\t\t\t\t       ³     ³     ³     ³\n");

    printf("\t\t\t\t\t       ³  %c  ³  %c  ³  %c  ³\n",
           cases[4], cases[5], cases[6]);

    printf("\t\t\t\t\t       ³     ³     ³     ³\n");
    printf("\t\t\t\t\t       ÃÄÄÄÄÄÅÄÄÄÄÄÅÄÄÄÄÄ´\n");
    printf("\t\t\t\t\t       ³     ³     ³     ³\n");

    printf("\t\t\t\t\t       ³  %c  ³  %c  ³  %c  ³\n",
           cases[7], cases[8], cases[9]);

    printf("\t\t\t\t\t       ³     ³     ³     ³\n");
    printf("\t\t\t\t\t       ÀÄÄÄÄÄÁÄÄÄÄÄÁÄÄÄÄÄÙ\n");

    printf("\n\n\t\t\t\n\n");
}


// CHECK GAME RESULT
int CheckGameResult(char *cases)
{
    int i;

    int winningCases[8][3] = {
        {1, 2, 3},
        {4, 5, 6},
        {7, 8, 9},
        {1, 4, 7},
        {2, 5, 8},
        {3, 6, 9},
        {1, 5, 9},
        {3, 5, 7}
    };

    // Check winning combinations
    for(i = 0; i < 8; i++)
    {
        if(cases[winningCases[i][0]] ==
           cases[winningCases[i][1]] &&
           cases[winningCases[i][1]] ==
           cases[winningCases[i][2]])
        {
            return 1;
        }
    }

    // Check empty cases
    for(i = 1; i <= 9; i++)
    {
        if(cases[i] == i + '0')
            return 10;
    }

    // Draw
    return 0;
}


// INITIALIZE GAME BOARD
void InitializeBoard(char *cases, int *currentTurn)
{
    int i;

    for(i = 1; i <= 9; i++)
        cases[i] = i + '0';

    *currentTurn = 1;
}


// CHECK PLAYER MOVE
int CheckMove(char *cases, int *currentTurn,
              int selectedCase, char playerMark)
{
    if(selectedCase >= 1 && selectedCase <= 9)
    {
        if(cases[selectedCase] == selectedCase + '0')
        {
            cases[selectedCase] = playerMark;
        }
        else
        {
            MessageBox(0,
                       "Cette case est deja occupee.",
                       "Mouvement Impossible",
                       16);

            (*currentTurn)--;
            getch();
        }
    }
    else
    {
        MessageBox(0,
                   "Veuillez choisir une case entre 1 et 9.",
                   "Mouvement Impossible",
                   16);

        (*currentTurn)--;
        getch();
    }

    return *currentTurn;
}


// MAIN MENU
int MainMenu()
{
    int choice;

    printf("\n\n\n\t\t      ");

    textcolor(1);
    cprintf("        ////////////////TIC TAC TOE GAME////////////////");

    printf("\n\n");

    printf("\t\t\t\t  ÚÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄ¿\n");
    printf("\t\t\t");

    textcolor(6);
    cprintf("          ³ ///////////MENU PRINCIPAL//////////// ³");

    printf("\n");
    printf("\t\t\t\t  ÃÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄ´\n");
    printf("\t\t\t\t  ");

    textcolor(10);
    cprintf("³  [1] : JOUER                          ³");

    printf("\n\t\t\t\t  ");

    textcolor(9);
    cprintf("³  [2] : Regle Du Jeu                   ³");

    printf("\n\t\t\t\t  ");

    textcolor(13);
    cprintf("³  [3] : Quitter                        ³");

    printf("\n\t\t\t\t  ");
    printf("³                                       ³");

    printf("\n\t\t\t\t  ");
    printf("³               Votre Choix:            ³");

    printf("\n\t\t\t\t  ");
    printf("ÀÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÙ");

    printf("\n\t\t\t\t  \n");

    gotoxy(63, 13);
    scanf("%d", &choice);

    return choice;
}


// GAME RULES
void DisplayRules()
{
    printf("\n\n\t\t");

    textcolor(8);
    cprintf("Les regles du jeux:");

    printf("\n\n\n");

    printf("\tBienvenue Sur TIC TAC TOE GAME :\n");

    printf("\t\t\tVoici Les regles du ce jeu:\n\n");

    printf("\t\t- Saisi Votre Signe dans une case vide.\n");
    printf("\t\t- Les cases sont de 1 a 9.\n");
    printf("\t\t- Le premier joueur qui aligne ces trois signes gagne.\n\n");
}

#endif
