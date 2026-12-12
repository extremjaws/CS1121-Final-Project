#pragma once
#include <iostream>
#include <cstring>
using namespace std;

struct Node
{
char* item;
Node* next;
Node* prev;
};

void addItem(Node*& head, Node*& tail, const char* name);

Node* searchItem(Node* head, const char* name);

void removeItem(Node*& head, Node*& tail, const char* name);

void showInventory(Node* head);

bool searchBool(Node*head, const char* name);