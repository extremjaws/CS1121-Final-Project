#include <map>
#include <string>
#include <sstream>
#include <iostream>
#include <vector>
#include <limits>
#include <algorithm>
#include "commands.h"
#include "map.h"
#include "quest.h"
#include "inventory.h"

using namespace std;

map<string, void(*)(vector<string>&)> commands = {
    {"move", movePlayer},
    {"backtrack", backtrackPlayer},
    {"quests", getQuests},
    {"inventory", getInventory},
    {"path", printPath},
    {"exit", quit},
    {"location", printLocation},
    {"help", printHelp}
};

void parseCommand(string &cmd) { //Used example code from https://www.geeksforgeeks.org/cpp/split-string-by-space-into-vector-in-cpp-stl/
    if(cmd == "") return; 
    vector<string> tokens;
    string s;
    stringstream ss(cmd);
    while(getline(ss,cmd,' ')) tokens.push_back(cmd);

    /*for(int i = 0; i < tokens.size(); i++) {
        for(int j = 0; j < tokens[i].size(); i++) {
            tokens[i][j] = tolower(tokens[i][j]);
        }
    }*/

    transform(tokens[0].begin(), tokens[0].end(), tokens[0].begin(), ::tolower);

    if(commands[tokens[0]]) { // Example from https://www.geeksforgeeks.org/cpp/cpp-map-of-functions/
        commands[tokens[0]](tokens);
    } else {
        cout << "Command not found. " << endl;
    }
}

void printPath(vector<string>& args) {
    int start = 0;
    int end = 0;
    extern World w;
    if (args.size() >= 2) {
        start = w.getPlayerPosition();
        end = sToLocation(args[1]);
    } else {
        cout << "Usage: path <location>" << endl;
        return;
    }

    w.printPath(w.pathfind(start, end));
}

void getInventory(vector<string>& args) {
    extern Node* invHead;
    showInventory(invHead);
}

void movePlayer(vector<string>& args) {
    if (args.size() < 2) {
        cout << "Usage: move <location>" << endl;
        return;
    }

    extern World w;
    int loc = sToLocation(args[1]);
    if (loc == -1) {
        cout << "Invalid location!" << endl;
        return;
    }
    w.movePlayer(loc);
}

void backtrackPlayer(vector<string>&) {
    extern World w;
    if (w.backtrackPlayer()) {
        cout << "Backtracked to " << locToString(w.getPlayerPosition()) << "." << endl;
    } else {
        cout << "No previous town to backtrack to." << endl;
    }
}

void printLocation(vector<string>& args) {
    extern World w;
    string locName = locToString(w.getPlayerPosition());
    if(locName == "") {
        cout << "Error: Player has an invalid position!" << endl; 
    }
    cout << "Player is at: " << locName << endl;
}

void quit(vector<string>& args) {
    exit(EXIT_SUCCESS);
}

void getQuests(vector<string>& args){
    extern questManager manager;
    manager.questMenu();

    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

void printHelp(vector<string>& args) {
    cout << "move <location>: Moves the player to another location" << endl;
    cout << "backtrack: Returns to the previous town" << endl;
    cout << "quests: Prints quests" << endl;
    cout << "location: Prints your current location" << endl;
    cout << "inventory: Prints all items in your inventory" << endl;
    cout << "path <location>: Prints the shortest possible path to a given location" << endl;
    cout << "exit: Leaves the game" << endl;
}
