#include <iostream>
#include "map.h"
#include "inventory.h"
#include "commands.h"
#include "quest.h"


using namespace std;

//GLOBALS
World w;
questManager manager;
Node* invHead = nullptr;
Node* invTail = nullptr;

int main() {
    cout << "Welcome to Find Something to do in Eastern Washington: The video game!" << endl;
    cout << "Enter 'help' for a list of commands" << endl;

    //3 here is the quest priority, 3 = main quest, 2 = side quest, 1 = optional quest
    int wsuQuest = manager.createQuest( "Fear and Loathing in WSU",  "placeholder descript", 3,  1);

    manager.acceptQuest(wsuQuest);

    while(true) {
        string cmd;
        getline(cin, cmd);
        parseCommand(cmd);
    }
}

//when the game starts, it looks like nothing happens, a startup message/help would be much needed here