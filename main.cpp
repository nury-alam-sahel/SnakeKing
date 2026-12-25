#include "Game.h"

int main()
{
    srand((unsigned)time(0));
    Game game;
    while (true)
    {
        system("cls");
        cout << "\n  ===== Snake King =====\n\n"
             << "  1. Single Player (WASD ba Arrow)\n"
             << "  2. Two Player (P1: WASD, P2: Arrow)\n"
             << "  3. Exit\n\n  Choice: ";
        char choice = _getch();
        if (choice == '3')
            break;
        if (choice != '1' && choice != '2')
            continue;

        game.run(choice - '0');

        cout << "  'm' = menu, onno key = exit ";
        while (_kbhit())
            _getch();
        int key;
        do
        {
            key = _getch();
            if (key == 0 || key == 224)
            {
                _getch();
                key = 'w';
            } // arrow key ignore
        } while (key == 'w' || key == 'a' || key == 's' || key == 'd');
        if (tolower(key) != 'm')
            break;
    }
}
