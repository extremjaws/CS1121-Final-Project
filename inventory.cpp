#include <iostream>
#include <cstring>
using namespace std;

struct Node
{
char* item;
Node* next;
Node* prev;
};

void addItem(Node*& head, Node*& tail, const char* name) {
Node* newNode = new Node;
newNode->item = new char[strlen(name) + 1]; //Allocate memory

strcpy(newNode->item, name);//Copy Name

newNode->next = nullptr;//Initialize
newNode->prev = nullptr;

//If its empty set the new node as the head and tail
if (head == nullptr) {
head = newNode;
tail = newNode;
}
//Otherwise connect the new node to the old tail node and update the tail
else {
tail->next = newNode;
newNode->prev = tail;
tail = newNode;
}
}

Node* searchItem(Node* head, const char* name){
Node* current = head;

while (current != nullptr) {
    if(strcmp(current->item, name) == 0){
        return current;
    }

    current = current->next;
}
return nullptr;
}

void removeItem(Node*& head, Node*& tail, const char* name){
Node* current = searchItem(head, name);

//Check for item
if (current == nullptr) {
    cout << "Item not Found" << endl;
    return;
}
//Update the previous node
if (current->prev != nullptr) {
current->prev->next = current->next;
}
else {
    head = current->next;
}
//Update
if(current->next != nullptr) {
    current->next->prev = current->prev;
}
else {
    tail = current->prev;
}

//Cleanup
delete[] current->item;
delete current;

cout << "Item Removed from Inventory!" << endl;
}

void showInventory(Node* head) {
Node* current = head;
cout << "Inventory:" << endl;
while (current != nullptr){
    cout << current->item << endl;
    current = current->next;
}

}

int main() {
Node* head = nullptr;
Node* tail = nullptr;

//Add Test
addItem(head, tail, "Cougar Gold Cheese");
addItem(head, tail, "Endless Boredom");
addItem(head, tail, "Shrimp Pasta");

showInventory(head);


//Search test
Node* found = searchItem(head, "Shrimp Pasta");

if(found != nullptr){
cout << "Found: " << found->item << endl;}
else{
    cout << "Item not found!" << endl;
}

//Remove Test
removeItem(head, tail, "Cougar Gold Cheese");

showInventory(head);
return 0;
}