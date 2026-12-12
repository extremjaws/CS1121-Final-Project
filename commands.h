#pragma once
#include <iostream>
#include <vector>

using namespace std;

void parseCommand(string &cmd);

void movePlayer(vector<string>& args);

void backtrackPlayer(vector<string>& args);

void getQuests(vector<string>& args);

void getInventory(vector<string>& args);

void printPath(vector<string>& args);

void printHelp(vector<string>& args);

void quit(vector<string>& args);

void printLocation(vector<string>& args);
