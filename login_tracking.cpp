#include"login_tracking.h"
#include"staff.h"
#include<fstream>
#include<sstream>
#include<string>
#include<windows.h>
#include<iomanip>
Queue *createQueue(){
    Queue *Q = new Queue;

    Q->size = 0;
    Q->rear = nullptr;
    Q->front = nullptr;

    return Q;
}
// put to aid with the login history, like delete or add by staff
void enqueue(Queue *q, SystemEntry *s){
    SystemEntry *newdata = new SystemEntry;

    newdata->actvity = s->actvity;
    newdata->ID = s->ID;
    newdata->clothes_size = s->clothes_size;
    newdata->material = s->material;
    newdata->price = s->price;
    newdata->product_name = s->product_name;
    newdata->Country = s->Country;
    newdata->next = nullptr;

    if (q->rear == nullptr)
        q->front = q->rear = newdata;
    else {
        q->rear->next = newdata;
        q->rear = newdata;
    }
    q->size++;
}
//function to put color
void color(int color_value){
    HANDLE H = GetStdHandle(STD_OUTPUT_HANDLE);
    SetConsoleTextAttribute(H, color_value);
}
    SystemEntry rows[500];
    int count = 0;
void sorting(){
    count=0;
    ifstream file("clothes.csv");
    if(!file){
        cout<<"File clothes.csv can't be opened. ERROR!!\n";
        return;
    }
    string line, header;
    getline(file, header); // get header
    while(getline(file, line)){
        stringstream ss(line);
        getline(ss, rows[count].ID, ',');
        getline(ss, rows[count].product_name, ',');
        getline(ss, rows[count].clothes_size, ',');
        getline(ss, rows[count].material, ',');
        getline(ss, rows[count].Country, ',');
        ss>>rows[count].price; ss.ignore();
        getline(ss, rows[count].category, ',');
        ss>>rows[count].currentStock; ss.ignore();
        count++;
    }
}
//no need to repeat the display layout in each sort
void printsort(){
    printheader();
    for(int i=0; i<count; i++){
        color(0x07);
        cout<<"_______________________________________________________________________________________________________________________\n";
        cout<<left<<setw(10)<<rows[i].ID<<"|"
            <<setw(20)<<rows[i].product_name<<"|"
            <<setw(10)<<rows[i].clothes_size<<"|"
            <<setw(15)<<rows[i].material<<"|"
            <<setw(20)<<rows[i].Country<<"| $"
            <<setw(10)<<rows[i].price<<"|"
            <<setw(15)<<rows[i].category<<"|"
            <<setw(10)<<rows[i].currentStock<<"|\n";
    }
}
void sortByType() {
    sorting();
    // use bubble sort by category, like type of cloths, sport...etc
    for(int i=0; i<count-1; i++){
        for(int j=0; j<count-i-1; j++){
            if(rows[j].category>rows[j+1].category){
                SystemEntry temp = rows[j];
                rows[j] =rows[j+1];
                rows[j+1] =temp;
            }
        }
    }
    color(0x0c);
    cout<<"\tFilter by type (alphabetical):"<<endl;
    printsort();
}
void sortByPrice() {

    sorting();
    //sorting by bubble sorting algorithm
    for (int i = 0;i<count-1; i++) {
        for (int j = 0; j<count-i-1; j++) {
            if (rows[j].price <rows[j+1].price) {
                SystemEntry temp = rows[j];
                rows[j] = rows[j+1];
                rows[j+1] = temp;
            }
        }
    }
    color(0x0c);
    cout<<"\tFilter by price (most -> least expensive):"<<endl;
    printsort();
}
//use this to return int, if not the code might arrange by dicionary list, like XS>L
int sizeRank(string size) {
    if (size == "XS") return 1;
    if (size == "S")  return 2;
    if (size == "M")  return 3;
    if (size == "L")  return 4;
    if (size == "XL") return 5;
    if (size == "XXL")return 6;
    if (size == "XXXL") return 7;
    else return 8;
}
void sortBySize() {

    sorting();
    for (int i = 0; i<count-1; i++) {
        for (int j = 0; j<count-i-1; j++) {
            if (sizeRank(rows[j].clothes_size)>sizeRank(rows[j+1].clothes_size)) {
                SystemEntry temp = rows[j];
                rows[j] = rows[j+1];
                rows[j+1] = temp;
            }
        }
    }   color(0x0c);
    cout<<"\tFilter by size (small XS -> big):"<<endl;
    printsort();
}

//pull the data into csv.file for Log history
void StaffActivity(Queue *q, SystemEntry *t){
    ofstream file("activity.csv",ios::app);
    if(file){
        file<<t->actvity<<","<<t->ID<<","<<t->product_name<<endl;
        enqueue(q,t);
    }
}
//display the activity if the cloth is added or deleted
void displayACTIVITYlog(Queue *q, SystemEntry *s){
    s = new SystemEntry;
    int hit=1;
    ifstream file("activity.csv");
    string read;
    cout<<endl<<"******** Activity LOG *********"<<endl;
    while(getline(file, read)){
    stringstream rr(read);
    getline(rr, s->actvity,',');
    getline(rr, s->ID,',');
    getline(rr, s->product_name,'\n');
    enqueue(q,s);
    cout<<left<<hit++<<" . "<<setw(7)<<s->actvity<<"|"<<s->ID<<" | "<<s->product_name<<endl;
}
}
//view program in costumerr perspective
void costumer(Queue *q, SystemEntry *s) {
int UserInput;
    while(1){
        color(0xB);
        cout<<"\n\n1. Filter By type of clothes "<<endl
            <<"2. Filter By size (Small to big) "<<endl
            <<"3. Filter by price ( most to least expensive )"<<endl
            <<"4. Exiting the program"<<endl<<endl;
        color(0xc);
        cout<<"Please enter your chice :";
        cin>>UserInput;
    if (UserInput== 1){
        color(0x9);
        sortByType();}
    else if (UserInput == 2) {
        color(0xD);
        sortBySize();}
    else if (UserInput ==3) {
            color(0xA);
            sortByPrice();}
    else if (UserInput == 4){
        cout<<"Exit the program."<<endl;
        break;
        }
    }
}
// view as staff
void Staff_login(Queue *q,SystemEntry *s){
int ID;
    cout<<"Input your ID here:";cin>>ID;
    while(1){
    if(ID==20240910||ID==20240911|| ID==20240244 ||  ID==20241015 ||  ID == 20241053){
        int choice;
        color(0x9);
        cout<<"\n\nWhat do you want:"
            <<"\n1.sort clothes by types\n"
            <<"2.Add cloths\n"
            <<"3.Delete cloths\n"
            <<"4.Activity log\n"
            <<"5.Sort by price\n"
            <<"6.Sort by size\n"
            <<"7.Display all\n"
            <<"8.Exit the program.\n";
        color(0x2);
        cout<<"Enter your choice here:";cin>>choice;
        if(choice==1) sortByType();
        else if(choice==2) addcloths(q,s);
        else if(choice==3) deletecloths(q,s);
        else if(choice==4) displayACTIVITYlog(q,s);
        else if(choice==5) sortByPrice();
        else if(choice==6) sortBySize();
        else if(choice==7) displayFile();
        else if(choice==8){
            cout<<"Exiting the program\n\n";
            break;
        }else{
            cout<<"Please enter the choice 1-4.\n";
            break;
        }
    }else{
        cout<<"Incorrect input, please re-enter.\n";
        break;
    }}
}
//asking for the input to login, whether as staff or costumer
void display(Queue *q,SystemEntry *s){
    int position;
    color(0x0a);
    cout<<setw(75)<<"================================"<<endl
        <<setw(75)<<"   WELCOME TO THE GROUP 2 SHOP\t"<<endl
        <<setw(75)<<"================================"<<endl<<endl;
    while(1){
    color(0x0b);
    cout<<setw(85)<<"*******  PLEASE ENTER 1 OR 2 TO CONTINUE  *******\n";
    color(0x0E);
    cout<<setw(52)<<"1. COSTUMER\n";
    color(0x0C);
    cout<<setw(49)<<"2. STAFF\n";
    color(0x01);
    cout<<setw(55)<<"3. Exiting....\n";
    color(0x07);
    cout<<setw(53)<<"ENTER THE CODE : ";cin>>position;

    if(position==1){
        color(0X0E);
        costumer(q,s);
        break;
    }else if(position==2){
        color(0x01);
        Staff_login(q,s);
        break;
    }
    else if (position == 3) break;
    else  cout<<"Please only enter 1-3. \n\n\n";

    }
}
