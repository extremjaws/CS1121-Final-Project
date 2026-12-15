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

//Quests within Globals
int wsuQuest;
int republicQuest;
int ketFallQuest;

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

                republicQuest = manager.createQuest(
                    "Republic of Fun?",
                    "One of the friends hyped up Republic saying there "
                    "could be some stuff up to see. They could be lying "
                    "but boredom be damned, might as well go visit there!",
                    2,
                    1
                );

                manager.acceptQuest(ketFallQuest);

                ketFallQuest = manager.createQuest(
                    "Kettle Cornucopia",
                    "One of the friends searched up Kettle Falls saying there's "
                    "kettle corn to die for up there. Go up there and discover its"
                    "secrets!",
                    2,
                    1
                );                
            }
        }

if(w.getPlayerPosition() == sToLocation("ketFallQuest")){
    if(manager.updateProgress(wsuQuest, 1)){
        manager.updateDescription(
            ketFallQuests,
            "You got some kettle corn, it was certainly something else..., "
            "Mediocre kettle corn acquired."
                );
            }
    }
}
}
