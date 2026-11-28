#include"staff.h"
#include"login_tracking.h"
#include<fstream>
#include<string>
#include<sstream>
#include<iomanip>
    SystemEntry clothes[500];
    int row=0;

//ReadFile is to open our file  and read without write.
void ReadFile(){
    string line,header;
    row =0;
    ifstream file("clothes.csv");

    if(!file) {
        cout<<"File  can't be opened. ERROR!!\n";
        return;
    }
    getline(file,header); //it for get header in our file
    while(getline(file,line)){
            stringstream ss(line);  // get each line, and cut it by','
                getline(ss,clothes[row].ID, ',');
                getline(ss,clothes[row].product_name,',');
                getline(ss,clothes[row].clothes_size,',');
                getline(ss,clothes[row].material,',');
                getline(ss,clothes[row].Country,',');
                ss>>clothes[row].price; ss.ignore();
                getline(ss,clothes[row].category, ',');
                ss>>clothes[row].currentStock; ss.ignore();
                row++;
    }
}
//no need to write head for each time
void printheader(){
    color(0xe);
    cout<<left<<setw(10)<<"ID"<<"|"
        <<setw(20)<<"Product Name"<<"|"
        <<setw(10)<<"Size"<<"|"
        <<setw(15)<<"Material"<<"|"
        <<setw(20)<<"Country"<<"| $"
        <<setw(10)<<"Price"<<"|"
        <<setw(15)<<"Category"<<"|"
        <<setw(10)<<"Stock"<<"|"<<endl;
}
//get file from ReadFile function and print it out
void displayFile(){
    ReadFile();
    printheader();

    for (int i=0; i <row; i++){
        color(0xE);
        cout<<"_______________________________________________________________________________________________________________________"<<endl;
        cout<<left<<setw(10)<<clothes[i].ID<<"|"
            <<setw(20)<<clothes[i].product_name<<"|"
            <<setw(10)<<clothes[i].clothes_size<<"|"
            <<setw(15)<<clothes[i].material<<"|"
            <<setw(20)<<clothes[i].Country<<"| $"
            <<setw(10)<<clothes[i].price<<"|"
            <<setw(15)<<clothes[i].category<<"|"
            <<setw(10)<<clothes[i].currentStock<<"|"<<endl;
    }
}
//type of clothes menu, we'll get it to print as menu
void categoryMenu(SystemEntry *s){
    cout<<"\n**************************\n"
        <<"Type of the cloths:\n"
        <<"1. Sport\n"
        <<"2. Free Style\n"
        <<"3. Gen Z\n"
        <<"4. Formal\n"
        <<"5. Sleep Wear\n"
        <<"Input type of the cloths here:";
    cin>>s->input;
    cin.ignore();
    if(s->input ==1)s->category="Sport";
    else if(s->input ==2)s->category="Free Style";
    else if(s->input ==3)s->category="Gen Z";
    else if(s->input ==4)s->category="Formal";
    else if(s->input ==5)s->category="Sleep Wear";

}
//to get the input for the data
void clothMenu(SystemEntry *s){
    int newstock;
    cout<<"Enter the product ID : "; getline(cin, s->ID,'\n');
    cout<<"Enter the product name: "; getline(cin,s->product_name,'\n');
    cout<<"Enter Size of cloth: "; getline(cin,s->clothes_size,'\n');
    cout<<"Enter Material of cloth: "; getline(cin,s->material,'\n');
    cout<<"Enter the country malnufacturing it : "; getline(cin,s->Country,'\n');
    cout<<"Enter Price of product: "; cin>>s->price;cin.ignore();
    cout<<"Enter the new stock : ";cin>>newstock;cin.ignore();
    s->currentStock =newstock;

}
// to see if the cloth already exist, if it does, add to the same product, and add the stock up, and change the price
void UpdateCloth(SystemEntry *s){
    ifstream infile("clothes.csv");
    ofstream temp("temp.csv");
    string line;
    bool found =false;

    // get the header
    if(getline(infile, line)) temp<<line<<endl;
    while(getline(infile, line)){
        stringstream ss(line);
            SystemEntry exist;
            getline(ss,exist.ID,',');
            getline(ss,exist.product_name,',');
            getline(ss,exist.clothes_size,',');
            getline(ss,exist.material,',');
            getline(ss,exist.Country,',');
            ss>>exist.price; ss.ignore();
            getline(ss, exist.category,',');
            ss>>exist.currentStock; ss.ignore();
    // see if name, id, and make in country are the same then, modify the stock and price
        if((exist.product_name ==s->product_name) && (exist.ID ==s->ID) && (exist.Country==s->Country)){
            exist.currentStock+=s->currentStock;
            exist.price = s->price;
            found = true;
        }
        //when read from clothes.csv write into temp cuz it's in while loop
        temp<<exist.ID<<","<<exist.product_name<<","<<exist.clothes_size<<","
            <<exist.material<<","<<exist.Country<<","<<exist.price<<","
            <<exist.category<<","<<exist.currentStock<<endl;
     }
     // if not have the same product, just add it normall;y at the end without overwrite it
    if(!found){
        ofstream write("temp.csv",ios::app);
        write<<s->ID<<","<<s->product_name<<","<<s->clothes_size<<","
             <<s->material<<","<<s->Country<<","<<s->price<<","
             <<s->category<<","<<s->currentStock<<endl;
    }
    infile.close();
    temp.close();
    remove("clothes.csv");
    if(rename("temp.csv", "clothes.csv") == 0) cout << "The cloth has been deleted successfully!\n";
    else cout << "Error renaming file.\n";

}
//print out all the data in file by type
void checkcloths(SystemEntry *s){
    printheader();
    categoryMenu(s);   // ask user for category
    ReadFile();

    string category;
    color(0x0E);
   for(int i=0; i<row; i++){
     if(clothes[i].category == category){
        cout<<"_____________________________________________________________________________________________________________________________\n";
        cout<<left<<setw(10)<<clothes[i].ID<<"|"
            <<setw(20)<<clothes[i].product_name<<"|"
            <<setw(10)<<clothes[i].clothes_size<<"|"
            <<setw(15)<<clothes[i].material<<"|"
            <<setw(20)<<clothes[i].Country<<"| $"
            <<setw(10)<<clothes[i].price<<"|"
            <<setw(15)<<clothes[i].category<<"|"
            <<setw(10)<<clothes[i].currentStock<<"|\n";

    }
}
}
//for staff to add clothes, by write to file with a name is called,
void addcloths(Queue *q, SystemEntry *s){
    cin.ignore();
    categoryMenu(s);
        clothMenu(s);
        UpdateCloth(s);
        color(0xC);
        cout<<"The cloth has been added to the system successfully!!\n";

        s->actvity = "ADDED";
        StaffActivity(q,s);

}
//delete the cloth by getting the name from staff, store in a temporary file,
//verify the if the data there, delete.  pull the file in temp file back.
void deletecloths(Queue *q, SystemEntry *s){
      string productName;
      cin.ignore();
        cout<<"Enter the product name to delete :";
        getline(cin, productName);
        int number;
        cout<<"Enter the quantity to delete from stock : ", cin>>number;

        ifstream file("clothes.csv");
        if(!file){
            cout<<"File can't be opened. ERROR!!\n";
            return;
        }
        //move file to a temporay file
        ofstream tempFile("temp.csv");
        bool deletation = 0;
        string line;
        //get header
        if(getline(file,line)) tempFile<<line<<endl;
        while(getline(file, line)){
            stringstream ss(line);
            getline(ss, s->ID, ',');
            getline(ss, s->product_name,',');
            getline(ss, s->clothes_size,',');
            getline(ss, s->material, ',');
            getline(ss, s->Country,',');
            ss>>s->price; ss.ignore();
            getline(ss, s->category, ',');
            ss>>s->currentStock; ss.ignore();

         if(s->product_name ==productName){
            deletation = true;
            if(s->currentStock > number){
                s->currentStock -= number;   //cut numnber from stock

                tempFile<<s->ID<<","<<s->product_name<<","
                    <<s->clothes_size<<","<<s->material<<","
                    <<s->Country << ","<<s->price<<","
                    <<s->category<<","<<s->currentStock<<endl;
            }
            else{
                s->actvity = "DELETE";
                StaffActivity(q, s);
            }
        }
        else tempFile<<line<<endl;
    }
    file.close();
    tempFile.close();
    remove("clothes.csv");
    rename("temp.csv","clothes.csv");
    //in case cloth can't be delete
    if(deletation) cout<<"Stock updated successfully!\n";
    else  cout<<"Product not found!\n";
}

