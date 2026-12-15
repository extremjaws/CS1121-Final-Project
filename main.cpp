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
int mlakeQuest;
int tcQuest;
int fQuest;

int state = 0;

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
            if (state == 0) {
                state++;
                addItem(invHead, invTail, "Energy Drink");
            }
        }

        if(w.getPlayerPosition() == sToLocation("Spokane") && searchBool(invHead, "Energy Drink")) {
            manager.completeQuest(ketFallQuest);
            mlakeQuest = manager.createQuest(
                "Moses",
            "You have a lot of student loans to repay. Go to Moses-Lake and use your staff to part the lake and find some treasure. "
            "I'm sure the pawn shop won't question a thing. ",
            3,
            1);
            manager.acceptQuest(mlakeQuest);
            removeItem(invHead, invTail, "Energy Drink");
        }

        if(w.getPlayerPosition() == sToLocation("Moses-Lake")) {
            if (state == 1) {
                state++;
                addItem(invHead,invTail, "Treasure");
                manager.completeQuest(mlakeQuest);

                tcQuest = manager.createQuest(
                    "Level Up",
                    "You could go sell this treasure, but you determine that you can make a career out of this. "
                    "You think I mean treasure hunting? Pfft. Nah. "
                    "Go to the Tri-Cities and buy yourself some cheats for your favorite video game.",
                    3,
                    1
                );
                manager.acceptQuest(tcQuest);
            }
        }

        if(w.getPlayerPosition() == sToLocation("Tri-Cities") && state == 2) {
            state++;
            addItem(invHead, invTail, "Valorant Cheat Client");
            manager.completeQuest(tcQuest);

            removeItem(invHead, invTail, "Treasure");

            fQuest = manager.createQuest("Endgame",
            "Your career is about to start. Head to the esports arena in Spokane-Valley and show off what you just bou--- I mean practiced for. ",
            3,
            1);
        }


        if(w.getPlayerPosition() == sToLocation("Kettle-Falls")){
            if(manager.updateProgress(wsuQuest, 1)){
                manager.updateDescription(
                    ketFallQuest,
                    "You got some kettle corn, it was certainly something else..., "
                    "Mediocre kettle corn acquired."
                        );
                    }
            }
        }
}
