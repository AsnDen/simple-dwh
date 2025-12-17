#include "menu.h"

int main()
{
    Menu menu;

    while( menu.isStarted() ) {
        menu.showMainMenu();
    }

    return 0;
}
