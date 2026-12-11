#include "quest.h"
#include <iostream>
#include <iomanip>
#include <queue>
#include <limits>
using namespace std;

int questManager::createQuest(string name, string descriptions, int priority, int objective){
    quest newQuest;

    newQuest.id = nextId++;
    newQuest.name = name;
    newQuest.descriptions = descriptions;
    newQuest.priority = priority;
    newQuest.progress = 0;
    newQuest.objective = objective;
    newQuest.status = questStatus::Available;

    allQuests.push_back(newQuest);
    return newQuest.id;
}

void questManager::rebuildQueue(){
    while(!activeQuests.empty()){
        activeQuests.pop();
    }

    for(const auto& q : allQuests){
        if(q.status == questStatus::Active){
            activeQuests.push(q);
        }
    }
}

bool questManager::acceptQuest(int id){
    for(auto& q : allQuests){
        if(q.id == id && q.status == questStatus::Available){
            q.status = questStatus::Active;
            rebuildQueue();
            return true;
        }
    }
    return false;
}

bool questManager::completeQuest(int id){
    for(auto& q : allQuests){
        if(q.id == id && q.status == questStatus::Active){
            q.status = questStatus::Completed;
            q.progress = q.objective;
            rebuildQueue();
            return true;
        }
    }
    return false;
}

bool questManager::failQuest(int id){
    for(auto& q : allQuests){
        if(q.id == id && q.status == questStatus::Active){
            q.status = questStatus::Failed;
            rebuildQueue();
            return true;
        }
    }
    return false;
}

bool questManager::updateProgress(int id, int amount){
    if(amount <= 0){
        return false;
    }
    for(auto& q : allQuests){
        if(q.id == id && q.status == questStatus::Active){
            q.progress += amount;
            if(q.progress >= q.objective){
                return completeQuest(id);
            }
            rebuildQueue();
            return true;
        }
    }
    return false;
}

