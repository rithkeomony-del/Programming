#ifndef LOGIN_TRACKING_H
#define LOGIN_TRACKING_H

#include"staff.h"

Queue *createQueue();
void enqueue(Queue *q, SystemEntry *s);
void color(int color_value);
void sorting();
void printsort();
void sortByType();
void sortByPrice();
int sizeRank(string size);
void sortBySize();
void StaffActivity(Queue *q, SystemEntry *t);
void displayACTIVITYlog(Queue *q, SystemEntry *s);
void costumer(Queue *q, SystemEntry *s) ;
void Staff_login(Queue *q,SystemEntry *s);
void display(Queue *q,SystemEntry *s);

#endif
