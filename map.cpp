#include "map.h"

using namespace std;

World::World() : distances(6,INT_MAX), previous(6,-1), visited(6, false) {
    connect(0,1,1);
    connect(0,2,2);
    connect(2,3,3);
    connect(3,4,2);
    connect(4,5,6);
    connect(5,0,10);
    connect(5,6,5);
    connect(6,7,4);
    connect(7,8,2);
    connect(8,9,4);
    connect(8,10,8);
    connect(9,10,3);
    connect(10,11,4);
    connect(11,12,2);
    connect(12,0,3);
}

void World::connect(int v1, int v2, int w) {
    map[v1].push_back({v2, w});
}