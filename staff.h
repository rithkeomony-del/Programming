#ifndef STAFF_H
#define STAFF_H
#include<iostream>
using namespace std;
struct SystemEntry{
    string ID, product_name, clothes_size, material, Country, category;
    int currentStock;
    float price;
    string actvity;


    int input;
    SystemEntry *next;
};
struct Queue{
    int size;
    SystemEntry *front;
    SystemEntry *rear;
};
void ReadFile();
void printheader();
void displayFile();
void categoryMenu(SystemEntry *s);
void clothMenu(SystemEntry *s);
void UpdateCloth(SystemEntry *s);
void checkcloths();
void addcloths(Queue *q, SystemEntry *s);
void deletecloths(Queue *q, SystemEntry *s);
#endif
