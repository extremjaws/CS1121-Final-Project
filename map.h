#pragma once

#include <iostream>
#include <vector>
#include <string>
#include <climits>

using namespace std;

string towns[13] = {"Spokane", "Spokane Valley", "Deer Park", "Kettle Falls", "Republic", "Wilbur", "Moses Lake", "Ellensburg", "Yakima", "Tri-Cities", "Washtucna", "Pullman", "Oakesdale"};

class World {
    private:
        vector<vector<pair<int,int>>> map;
        vector<int> distances;
        vector<int> previous;
        vector<bool> visited;
        int pos;

        void connect(int v1, int v2, int w);
        int findSmallest();
        int dijkstra(int start);
        vector<int> reconstructPath(int start, int end);

    public:
        World();

        int getPlayerPosition();
        vector<int> pathfind(int start, int end);
};