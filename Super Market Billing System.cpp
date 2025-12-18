#include<iostream>
#include<fstream>
#include<sstream>
#include<windows.h>
using namespace std;

// Base Class
class Person {
protected:
    string name;
public:
    Person(string n="Unknown") : name(n) {}
    string getName() { return name; }
    void setName(string n) { name = n; }
};

// Derived Class (Customer)
class Customer : public Person {
    int customerID;
public:
    Customer(int id = 0, string n = "Unknown") : Person(n), customerID(id) {}

    void setID(int id)
	{ customerID = id; }
    int getID()
	{ return customerID; }
};

// Bill Class
class Bill {
private:
    string Item;
    int Rate, Quantity;
public:
    Bill():Item(""), Rate(0), Quantity(0) {}

    void setItem(string item){ Item=item; }
    void setRate(int rate){ Rate=rate; }
    void setQuantity(int quant){ Quantity = quant; }

    string getItem(){ return Item; }
    int getQuant(){ return Quantity; }
    int getRate(){ return Rate; }
};

// ***************** STOCK CLASS *******************
class Stock {
private:
    string item;
    int rate, quantity;

public:
    Stock():item(""), rate(0), quantity(0) {}

    void setItem(string i){ item = i; }
    void setRate(int r){ rate = r; }
    void setQuantity(int q){ quantity = q; }

    string getItem(){ return item; }
    int getRate(){ return rate; }
    int getQuantity(){ return quantity; }
};

// ******************** ADD ITEM FUNCTION **********************
void addItem(Bill b){
    bool close = false;

    while(!close){
        int choice;
        cout<<"\t1.Add."<<endl;
        cout<<"\t2.close."<<endl;
        cout<<"\tEnter choice:";
        cin>>choice;

        if(choice==1){
            system("cls");
            string item;
            int rate, quant;

            cout<<"\tEnter Item Name :";
            cin>>item;
            b.setItem(item);

            cout<<"\t Rate OF Item :";
            cin>>rate;
            b.setRate(rate);

            cout<<"\t Quantity Of Item :";
            cin>>quant;
            b.setQuantity(quant);

            ofstream out("C:/Users/User/Desktop/Bill_Items.txt", ios::app);
            if(!out){
                cout<<"\tError : File cant Open !"<<endl;
            }
            else{
                out<<"\t"<<b.getItem()<<" : "<<b.getRate()<<" : "<<b.getQuant()<<endl<<endl;
            }
            out.close();

            cout<<"\t Item Added Successfully";
            Sleep(3000);
        }

        else if(choice == 2){
            system("cls");
            close = true;
            cout<<"\tBack to Main Menu!"<<endl;
            Sleep(3000);
        }
    }
}

// ****************** PRINT BILL FOR A CUSTOMER ***************************
void printBill(Customer c){
    system("cls");

    string billPath = "C:/Users/User/Desktop/Bill_" + to_string(c.getID()) + ".txt";

    int count = 0;
    bool close = false;

    while(!close){
        system("cls");
        int choice;
        cout<<"\tCustomer Name: "<<c.getName()<<"  |  ID: "<<c.getID()<<endl;
        cout<<"\t1. Add Bill Item."<<endl;
        cout<<"\t2. Close & Print Bill."<<endl;
        cout<<"\tEnter Choice:";
        cin>>choice;

        if(choice==1){
            string item;
            int quant;

            cout<<"\tEnter Item:";
            cin>>item;

            cout<<"\tEnter Quantity:";
            cin>>quant;

            ifstream in("C:/Users/User/Desktop/Bill_Items.txt");
            ofstream outtemp("C:/Users/User/Desktop/Temp.txt");
            ofstream custBill(billPath, ios::app);

            string line;
            bool found = false;

            while(getline(in, line)){
                stringstream ss;
                ss<<line;

                string itemname;
                int itemrate, itemquant;
                char delimiter;

                ss >> itemname >> delimiter >> itemrate >> delimiter >> itemquant;

                if(item == itemname){
                    found = true;

                    if(quant <= itemquant){
                        int amount = itemrate * quant;
                        count += amount;

                        cout<<"\t Item | Rate | Qty | Amount"<<endl;
                        cout<<"\t "<<itemname<< " " <<itemrate<< " " <<quant<< " " <<amount<<endl;

                        custBill<<itemname<<" : "<<itemrate<<" : "<<quant<<" : "<<amount<<endl;

                        int newQuant = itemquant - quant;
                        outtemp<<itemname<<" : "<<itemrate<<" : "<<newQuant<<endl;
                        Sleep(3000);
                    }
                    else{
                        cout<<"\tNot enough Quantity!"<<endl;
                        outtemp<<itemname<<" : "<<itemrate<<" : "<<itemquant<<endl;
                    }
                }
                else{
                    outtemp<<line<<endl;
                }
            }

            if(!found){
                cout<<"\t Item not Available!"<<endl;
            }

            in.close();
            outtemp.close();
            custBill.close();

            remove("C:/Users/User/Desktop/Bill_Items.txt");
            rename("C:/Users/User/Desktop/Temp.txt", "C:/Users/User/Desktop/Bill_Items.txt");
        }

        else if(choice == 2){
            close = true;
            cout<<"\tCounting Total Bill..."<<endl;
        }

        Sleep(3000);
    }

    system("cls");
    ofstream custBill("C:/Users/User/Desktop/Bill_" + to_string(c.getID()) + ".txt", ios::app);

    custBill<<"\n********************************\n";
    custBill<<"Customer Name : "<<c.getName()<<endl;
    custBill<<"Customer ID   : "<<c.getID()<<endl;
    custBill<<"Total Bill    : "<<count<<endl;
    custBill<<"**********************************\n";

    custBill.close();
    cout<<"\n\n\tTotal Bill for "<<c.getName()<<" (ID "<<c.getID()<<") = "<<count<<endl<<endl;
    cout<<"\tThanks For Shopping!"<<endl;
    Sleep(5000);
}

// ******************* STOCK MENU **********************
void stockMenu(){
    bool back = false;

    while(!back){
        system("cls");
        cout<<"\t******** STOCK MENU ********"<<endl;
        cout<<"\t1. Add Stock"<<endl;
        cout<<"\t2. Show Stock"<<endl;
        cout<<"\t3. Back"<<endl;

        int choice;
        cout<<"\tEnter choice:";
        cin>>choice;

        if(choice == 1){
            system("cls");
            Stock s;
            string item;
            int rate, quant;

            cout<<"\tEnter Stock Item Name:";
            cin>>item;
            s.setItem(item);

            cout<<"\tEnter Rate:";
            cin>>rate;
            s.setRate(rate);

            cout<<"\tEnter Quantity:";
            cin>>quant;
            s.setQuantity(quant);

            ofstream out("C:/Users/User/Desktop/Stock.txt", ios::app);
            out<<s.getItem()<<" : "<<s.getRate()<<" : "<<s.getQuantity()<<endl;
            out.close();

            cout<<"\tStock Added Successfully!"<<endl;
            Sleep(2000);
        }

        else if(choice == 2){
            system("cls");
            ifstream in("C:/Users/User/Desktop/Stock.txt");
            string line;

            cout<<"\t***** CURRENT STOCK *****"<<endl<<endl;

            while(getline(in, line)){
                stringstream ss(line);

                string item;
                int rate, quant;
                char d;

                ss >> item >> d >> rate >> d >> quant;

                cout<<"Item: "<<item<<" | Rate: "<<rate<<" | Qty: "<<quant<<endl;
            }
            in.close();
            system("pause");
        }

        else if(choice == 3){
            back = true;
        }
    }
}

// ******************** MAIN PROGRAM ********************
int main(){
    Bill b;
    bool exit = false;

    while(!exit){
        system("cls");
        int val;

        cout<<"\tWelcome To Super Market Billing System"<<endl;	
        cout<<"\t*************************************"<<endl;
        cout<<"\t*************Main Menu***************"<<endl;
        cout<<"\t1.Add Item."<<endl;
        cout<<"\t2.Print Bill (Customer)."<<endl;
        cout<<"\t3.Stock"<<endl;     
        cout<<"\t4.Exit"<<endl;
        cout<<"\tEnter choice:";
        cin>>val;	

        if(val==1){
            system("cls");
            addItem(b);
            Sleep(3000);
        }

        else if(val==2){
            int id;
            string cname;

            cout<<"\tEnter Customer ID: ";
            cin>>id;

            cout<<"\tEnter Customer Name: ";
            cin>>cname;

            Customer c(id, cname);
            printBill(c);
        }

        else if(val==3){
            stockMenu();
        }

        else if(val==4){
            exit = true;
            cout<<"\tGood Luck!"<<endl;
            Sleep(3000);
        }
    }
}