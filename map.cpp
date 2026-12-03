#include "map.h"
#include <climits>

using namespace std;

World::World() : distances(6,INT_MAX), previous(6,-1), visited(6, false) {
    connect(0,1,1); towns++;
    connect(0,2,2); towns++;
    connect(2,3,3); towns++;
    connect(3,4,2); towns++;
    connect(4,5,6); towns++;
    connect(5,0,10); towns++;
    connect(5,6,5); towns++;
    connect(6,7,4); towns++;
    connect(7,8,2); towns++;
    connect(8,9,4); towns++;
    connect(8,10,8); towns++;
    connect(9,10,3); towns++;
    connect(10,11,4); towns++;
    connect(11,12,2); towns++;
    connect(12,0,3); towns++;

    
}

void World::connect(int v1, int v2, int w) {
    map[v1].push_back({v2, w});
}

void World::resetDijkstra() {
    distances.clear();
    previous.clear();
    visited.clear();
    for(int i = 0; i < towns; i++) {
        distances.push_back(INT_MAX);
        previous.push_back(-1);
        visited.push_back(false);
    }
}

int World::findSmallest() {
    int smallest = INT_MAX;
    int index = -1;
    for(int i = 0; i < towns; i++) {
        if(distances[i] < smallest && !visited[i]) {
            smallest = distances[i];
            index = i;
        }
    }
    return index;
}

void World::dijkstra(int start) {
    distances[start] = 0;
    for(int c = 0; c < towns; c++) {
        int u = findSmallest();
        if(u==-1) break;
        visited[u] = true;
        for(int n = 0; n < map[u].size(); n++) {
            int node = map[u][n].first;
            int weight = map[u][n].second;
            if(map[u][n].second > 0 && !visited[map[u][n].first]) {
                int nd = distances[u] + weight;
                if(nd < distances[node]) {
                    distances[node] = nd;
                    previous[node] = u;
                }
            }
        }
    }
}

vector<int> World::reconstructPath(int start, int end) {
    int i = end;
    vector<int> ret;
    ret.push_back(end);
    while(true) {
        if(i == start || i < 0) break;
        ret.push_back(i);
        i = previous[i];
    }
    ret.push_back(start);
    return ret;
}

vector<int> World::pathfind(int start, int end) {
    resetDijkstra();
    dijkstra(start);
    return reconstructPath(start, end);
}

void World::movePlayer(int np) {
    pos = np;
}

int World::getPlayerPosition() {
    return pos;
}