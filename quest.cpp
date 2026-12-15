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

void questManager::displayQuests(){
    if(allQuests.empty()){
        cout << "Placeholder text saying you've got no quests" << endl;
        return;
    }
    cout << left 
    << setw(5) << "ID"
    << setw(32) << "Quest name"
    << setw(12) << "Priority"
    << setw(12) << "Progress"
    << setw(12) << "Status"
    << endl;

    cout << string(73, '-') << endl;
    for(const auto& q : allQuests){
        string statusText;

        switch(q.status){
            case questStatus::Available:
            statusText = "Available";
            break;

            case questStatus::Active:
            statusText = "Active";
            break;

            case questStatus::Completed:
            statusText = "Completed";
            break;

            case questStatus::Failed:
            statusText = "Failed";
            break;
        }

        string progressText = to_string(q.progress) + "/" + to_string(q.objective);

        cout << left 
        << setw(5) << q.id
        << setw(32) << q.name
        << setw(12) << q.priority
        << setw(12) << progressText
        << setw(12) << statusText
        << endl;
    }
}

void questManager::displayTopQuests(){
    if(activeQuests.empty()){
        cout << "No active quests.";
        return;
    }

    const quest& q = activeQuests.top();
    string progressText = to_string(q.progress) + "/" + to_string(q.objective);
    cout << string(73, '-') << endl;

    cout << left
    << setw(5) << q.id
    << setw(32) << q.name
    << setw(12) << q.priority
    << setw(12) << progressText
    << setw(12) << "Active"
    << endl;

    cout << "Description: " << q.descriptions << endl;
}

void questManager::viewQuestDetails(int id){
    for(const auto& q : allQuests){
        if(q.id == id){
            cout << "\nQuest: " << q.name << endl;
            cout << "Description: " << q.descriptions << endl;
            cout << "Progress: " << q.progress << "/" << q.objective << endl;
            return;
        }
    }

    cout << "Quest not found" << endl;
}

void questManager::questMenu(){
    int choice;
    int id;

    do{
        cout << "\n========== QUEST MENU ==========\n";
        cout << "1. Open quest journal\n";
        cout << "2. Accept a quest\n";
        cout << "3. View highest-priority quest\n";
        cout << "4. View Quest details\n";
        cout << "0. Return to game\n";

        if(!(cin >> choice)){
            if(cin.eof() || cin.bad()){
                return;
            }

            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Please select a valid number" << endl;
            choice = -1;
            continue; 
        }

        switch(choice){
            case 0:
            break;

            case 1:
            displayQuests();
            break;

            case 2:
            cout << "Enter quest ID ";
            if(!(cin >> id)){
            if(cin.eof() || cin.bad()){
                return;
            }

            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Please select a valid quest ID" << endl;
            break; 
        };

            if(acceptQuest(id)){
                cout << "Quest accepted." << endl;
            }else{
                cout << "Invalid quest." << endl;
            }
            break;

            case 3:
            displayTopQuests();
            break;

            case 4:
            cout << "Enter the quest ID: " << endl;
            if(!(cin >> id)){
            if(cin.eof() || cin.bad()){
                return;
            }

            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Please select a valid quest ID" << endl;
            break; 
        }
            viewQuestDetails(id);
            break;

            default:
            cout << "Invalid choice detected.." << endl;
            break;
        }
    }while(choice != 0);
}

bool questManager::updateDescription(int id, string descriptions){
    for(auto& q : allQuests){
        if(q.id == id){
            q.descriptions = descriptions;
            rebuildQueue();
            return true;
        }
    }
    return false;
}

