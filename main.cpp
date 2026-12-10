#include <iostream>
#include "player.h"
#include "map.h"
#include "Inventory.h"
#include "commands.h"

using namespace std;

//GLOBALS
World w;

int main() {
    while(true) {
        string cmd;
        getline(cin, cmd);
        parseCommand(cmd);
    }
}
