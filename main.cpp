#include <iostream>
#include "player.h"
#include "map.h"
#include "Inventory.h"
int main() {
    World testWorld;
    testWorld.printPath(testWorld.pathfind(0,8));
    testWorld.printPath(testWorld.pathfind(7,0));
    testWorld.printPath(testWorld.pathfind(6,5));
}
