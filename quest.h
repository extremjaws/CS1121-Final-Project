#pragma once
#include <queue>
#include <string>
#include <vector>

//handles the status of quest
enum class questStatus{
    Available,
    Active,
    Completed,
    Failed
};

//The struct for establishing quests
struct quest {
    int id;
    std::string name;
    std::string descriptions;
    int priority;
    int progress;
    int objective;
    questStatus status;
};

//compares quest priority
struct questCompare {
    bool operator()(const quest& a, const quest& b) const {
            return a.priority < b.priority
    }
}

class questManager {
    private:
    std::vector<quest> allQuests;
    std::priority_queue<quest, std::vector<quests>, questCompare> activeQuests;
    int nextId = 1;

    public:
    //TODO: implement functions here
}