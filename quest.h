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
