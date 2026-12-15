#include <iostream>
#include "map.h"
#include "inventory.h"
#include "commands.h"
#include "quest.h"


using namespace std;

//GLOBALS
World w;
questManager manager;
<<<<<<< HEAD
Node* invHead = nullptr;
Node* invTail = nullptr;
=======
int wsuQuest;
>>>>>>> 322b5512f5dbfedfb496a89c4cb452d46e7e9145

int main() {
    cout << "Welcome to Find Something to do in Eastern Washington: The video game!" << endl;
    cout << "Enter 'help' for a list of commands" << endl;

    //3 here is the quest priority, 3 = main quest, 2 = side quest, 1 = optional quest
    wsuQuest = manager.createQuest( "Fear and Loathing in WSU",  
        "Bored in Spokane, you hear of a party hosted by some friends down by Pullman. "
        "The allure of WSU parties await thee! Travel to Pullman to join the party", 
        3,  
        1);

    manager.acceptQuest(wsuQuest);

    

    while(true) {
        string cmd;
        getline(cin, cmd);
        parseCommand(cmd);

        if(w.getPlayerPosition() == sToLocation("Pullman")){
            if(manager.updateProgress(wsuQuest, 1)){
                manager.updateDescription(
                    wsuQuest,
                    "Turns out the invitation was two weeks old and everyone "
                    "is stressed out for finals. You get an ice cold energy "
                    "drink for your troubles."
                );
            }
        }


    }
}
