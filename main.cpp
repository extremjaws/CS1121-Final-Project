#include <iostream>
#include "player.h"
#include "map.h"
#include "Inventory.h"
#include "commands.h"
#include "quest.h"

using namespace std;

//GLOBALS
World w;
questManager manager;

int main() {
    while(true) {
        string cmd;
        getline(cin, cmd);
        parseCommand(cmd);
    }
}

//when the game starts, it looks like nothing happens, a startup message/help would be much needed here