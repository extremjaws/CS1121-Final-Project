#include <map>
#include <string>
#include <sstream>
#include <iostream>
#include <vector>
#include "commands.h"
#include "map.h"

using namespace std;

map<string, void(*)(vector<string>&)> commands = {
    //{"move", movePlayer},
    //{"quests", getQuests},
    //{"inventory", getInventory},
    {"path", printPath},
    {"exit", quit}
    //{"help", printHelp}
};

void parseCommand(string &cmd) { //Used example code from https://www.geeksforgeeks.org/cpp/split-string-by-space-into-vector-in-cpp-stl/
    vector<string> tokens;
    string s;
    stringstream ss(cmd);
    while(getline(ss,cmd,' ')) tokens.push_back(cmd);

    /*for(int i = 0; i < tokens.size(); i++) {
        for(int j = 0; j < tokens[i].size(); i++) {
            tokens[i][j] = tolower(tokens[i][j]);
        }
    }*/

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
        start = sToLocation(args[1]);
        end = sToLocation(args[2]);
    }

    w.printPath(w.pathfind(start, end));
}

void quit(vector<string>& args) {
    exit(EXIT_SUCCESS);
}