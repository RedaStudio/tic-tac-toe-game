#include <dos.h>

#include <dos.h>


// LOADING SCREEN
void Loading()
{
    int counter;
    int position = 42;
    int displayFrame = 1;

    printf("\n\n\n\n\n\t\t\t\t\t\t\tLOADING\n\n\n");

    for(counter = 4; counter < 43; counter++)
    {
        if(counter % 9 == 0)
            sleep(2);

        textbackground(4);

        // Display loading frame
        if(displayFrame == 1)
        {
  printf("\t\t\t\t\t");printf("ÚÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄ¿\n");
  printf("\t\t\t\t\t");printf("³                                       ³\n");
  printf("\t\t\t\t\t");printf("ÀÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÙ\n");
  displayFrame = 0;
  sleep(3);
        }
        // Loading animation
        gotoxy(position, 10);
        textcolor(4);cprintf("°");
        position++;
  }
  printf("\n\n\n\n");
  printf("\t\t\t\t\t\t\tTapez une bouton pour continuer ....");
  getch();
  sleep(3);
  textbackground(0);
  clrscr();
}

int Exit()
{
    int response;

    response = MessageBox(
        0,
        "Voulez-Vous Quitter L'application ?",
        "Confirmation du Sortie",
        4
    );

    if(response == 6)
    {
        printf("\n\n\t\t\t\t\t");

        textcolor(10);
        cprintf("Au Revoir !!!!!! :) :)");

        Sleep(900);

        printf("\n\t\t\t\t Taper une bouton Pour Quitter .....");

        getch();

        return 0;
    }

    return 1;
}



