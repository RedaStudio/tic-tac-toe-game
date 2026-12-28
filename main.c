#include <stdio.h>
#include <stdlib.h>
#include <conio.h>
#include <string.h>
#include <windows.h>
#include <mmsystem.h>

#include "XOFunC.h"
#include "FW.h"

int main()
{
    // Game variables
    int gameProcess;
    int selectedCase;
    int currentTurn = 1;
    int roundCounter = 0;
    int continueGame = 1;
    int totalRounds;
    int menuChoice;

    // Players scores
    int player1Wins = 0;
    int player1Losses = 0;
    int player2Wins = 0;
    int player2Losses = 0;

    // Players information
    char currentMark;
    char currentPlayer[20];
    char player1Mark;
    char player2Mark;

    char player1[20];
    char player2[20];

    // Game board
    char cases[10] = {' ', '1', '2', '3', '4', '5', '6', '7', '8', '9'};

    // Initialisation
    window(0, 10, 20, 60);
    system("TITLE TIC TAC TOE Game");

    Loading();

    // Main menu loop
    do
    {
        system("cls");

        // PlaySound(TEXT("PATH"), NULL, SND_ASYNC);

        menuChoice = MainMenu();

        if(menuChoice < 1 || menuChoice > 3)
        {
            MessageBox(0,
                       "Veuillez Entrer Un choix compris entre 1 et 3",
                       "Message D'Erreur",
                       16);
        }
        else
        {
            // Start a new game
            if(menuChoice == 1)
            {
                system("cls");

                roundCounter = 0;

                MainGame(player1, player2,
                          &player1Mark, &player2Mark,
                          &totalRounds);

                // Game rounds
                do
                {
                    // Current round
                    do
                    {
                      DisplayPlatform(cases,
                              player1, player2,
                              player1Mark, player2Mark,
                              player1Wins, player1Losses,
                              player2Wins, player2Losses);

                        // Determine current player
                        if(currentTurn % 2 == 0)
                            currentTurn = 2;
                        else
                            currentTurn = 1;

                        if(currentTurn == 1)
                        {
                            currentMark = player1Mark;
                            strcpy(currentPlayer, player1);
                        }
                        else
                        {
                            currentMark = player2Mark;
                            strcpy(currentPlayer, player2);
                        }

                        // Player move
                        printf("Le tour de %s, Saisi votre signe dans la case:",
                               currentPlayer);

                        scanf("%d", &selectedCase);

                        currentTurn = CheckMove(cases,
                                                 &currentTurn,
                                                 selectedCase,
                                                 currentMark);

                        // Check game result
                        gameProcess = CheckGameResult(cases);

                        currentTurn++;

                    } while(gameProcess == 10);

                    currentTurn--;

                    // Round winner
                    if(gameProcess == 1)
                    {
                        cases[selectedCase] = currentMark;

                        DisplayPlatform(cases,
                              player1, player2,
                              player1Mark, player2Mark,
                              player1Wins, player1Losses,
                              player2Wins, player2Losses);

                        if(currentTurn == 1)
                        {
                            player1Wins++;
                            player2Losses++;
                        }
                        else
                        {
                            player2Wins++;
                            player1Losses++;
                        }

                        DisplayPlatform(cases,
                              player1, player2,
                              player1Mark, player2Mark,
                              player1Wins, player1Losses,
                              player2Wins, player2Losses);

                        printf("\t\t\t");
                        textcolor(2);
                        cprintf("Bravo %s, vous avez gagner.\a",
                                currentPlayer);
                    }

                    // Draw
                    if(gameProcess == 0)
                    {
                        DisplayPlatform(cases,
                              player1, player2,
                              player1Mark, player2Mark,
                              player1Wins, player1Losses,
                              player2Wins, player2Losses);

                        printf("\t\t");
                        textcolor(6);
                        cprintf("C'est un match Null.");
                    }

                    printf("\n\n\t\tTaper sur un bouton pour continuer ...");
                    getch();

                    printf("\n\n");

                    InitializeBoard(cases, &currentTurn);

                    roundCounter++;

                } while(roundCounter != totalRounds);

                // Final game results
                DisplayPlatform(cases,
                      player1, player2,
                      player1Mark, player2Mark,
                      player1Wins, player1Losses,
                      player2Wins, player2Losses);

                printf("\t\t");
                textcolor(2);

                if(player1Wins > player2Wins)
                    cprintf("Le Vainquer est : %s !!!\a", player1);

                if(player1Wins < player2Wins)
                    cprintf("Le Vainquer est : %s !!!\a", player2);

                if(player1Wins == player2Wins)
                    cprintf("Ce Jeu est terminee par egalite.\a");

                printf("\n\n\t\tTaper sur un bouton pour retourner au Menu Principal ...");

                // Reset scores
                player1Wins = 0;
                player1Losses = 0;
                player2Wins = 0;
                player2Losses = 0;

                getch();
            }

            // Display game rules
            if(menuChoice == 2)
            {
                printf("\n\n");

                DisplayRules();

                getch();
            }

            // Exit game
            if(menuChoice == 3)
            {
                continueGame = Exit();
            }
        }

        clrscr();

    } while(continueGame == 1);

    return 0;
}

