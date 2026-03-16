#include <iostream>
#include <fstream>
#include <cstring>

using namespace std;

struct Book
{
    int id;
    char title[50];
    char author[50];
    int quantity;
};

void addBook();
void viewBooks();
void searchBook();
void issueBook();
void returnBook();
void dashboard();
void login();

int main()
{
    login();
    return 0;
}

void login()
{
    string username, password;

    cout<<"=============================\n";
    cout<<" LIBRARY MANAGEMENT SYSTEM\n";
    cout<<"=============================\n";

    cout<<"Username: ";
    cin>>username;

    cout<<"Password: ";
    cin>>password;

    if(username=="admin" && password=="admin123")
    {
        cout<<"\nLogin Successful!\n";
        dashboard();
    }
    else
    {
        cout<<"\nInvalid Login\n";
    }
}

void dashboard()
{
    int choice;

    do
    {
        cout<<"\n=============================\n";
        cout<<"        DASHBOARD\n";
        cout<<"=============================\n";

        cout<<"1. Add Book\n";
        cout<<"2. View Books\n";
        cout<<"3. Search Book\n";
        cout<<"4. Issue Book\n";
        cout<<"5. Return Book\n";
        cout<<"6. Exit\n";

        cout<<"Enter Choice: ";
        cin>>choice;

        switch(choice)
        {
            case 1: addBook(); break;
            case 2: viewBooks(); break;
            case 3: searchBook(); break;
            case 4: issueBook(); break;
            case 5: returnBook(); break;
            case 6: cout<<"Exiting...\n"; break;
            default: cout<<"Invalid Option\n";
        }

    }while(choice!=6);
}

void addBook()
{
    Book b;

    cout<<"\nEnter Book ID: ";
    cin>>b.id;

    cout<<"Enter Title: ";
    cin>>b.title;

    cout<<"Enter Author: ";
    cin>>b.author;

    cout<<"Enter Quantity: ";
    cin>>b.quantity;

    ofstream file("books.dat", ios::binary | ios::app);

    file.write((char*)&b, sizeof(b));

    file.close();

    cout<<"Book Added Successfully\n";
}

void viewBooks()
{
    Book b;

    ifstream file("books.dat", ios::binary);

    cout<<"\nID\tTitle\tAuthor\tQty\n";

    while(file.read((char*)&b,sizeof(b)))
    {
        cout<<b.id<<"\t"<<b.title<<"\t"<<b.author<<"\t"<<b.quantity<<"\n";
    }

    file.close();
}

void searchBook()
{
    Book b;
    int id;
    bool found=false;

    cout<<"Enter Book ID: ";
    cin>>id;

    ifstream file("books.dat", ios::binary);

    while(file.read((char*)&b,sizeof(b)))
    {
        if(b.id == id)
        {
            cout<<"\nBook Found\n";
            cout<<"Title: "<<b.title<<"\n";
            cout<<"Author: "<<b.author<<"\n";
            cout<<"Quantity: "<<b.quantity<<"\n";

            found=true;
        }
    }

    file.close();

    if(!found)
        cout<<"Book Not Found\n";
}

void issueBook()
{
    Book b;
    int id;
    bool found=false;

    cout<<"Enter Book ID to Issue: ";
    cin>>id;

    fstream file("books.dat", ios::binary | ios::in | ios::out);

    while(file.read((char*)&b,sizeof(b)))
    {
        if(b.id==id && b.quantity>0)
        {
            b.quantity--;

            int pos = file.tellg();

            file.seekp(pos-sizeof(b));

            file.write((char*)&b,sizeof(b));

            cout<<"Book Issued Successfully\n";

            found=true;

            break;
        }
    }

    file.close();

    if(!found)
        cout<<"Book Not Available\n";
}

void returnBook()
{
    Book b;
    int id;
    bool found=false;

    cout<<"Enter Book ID to Return: ";
    cin>>id;

    fstream file("books.dat", ios::binary | ios::in | ios::out);

    while(file.read((char*)&b,sizeof(b)))
    {
        if(b.id==id)
        {
            b.quantity++;

            int pos = file.tellg();

            file.seekp(pos-sizeof(b));

            file.write((char*)&b,sizeof(b));

            cout<<"Book Returned Successfully\n";

            found=true;

            break;
        }
    }

    file.close();

    if(!found)
        cout<<"Invalid Book ID\n";
}