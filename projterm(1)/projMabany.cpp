// Modiriat Ketabkhane.
#include <iostream>
#include <limits>
#include <string>
#include <fstream>
#include <sstream>
#include <algorithm>
#include <cctype>
#include <cstdlib>
#include <conio.h>
#include <ctime>
using namespace std;

struct Member
{
    int MemberID;
    string MemberFirstName;
    string MemberLastName;
    string MemberBirthYear;
    float MemberScore;
    string MemberShipYear;
    int BorrowedBookID;
    bool isBanned = false;
};
int Membercount = 0;
Member Members[20];

struct Book
{
    int BookID;
    string Bookname;
    string Author;
    string Year;
    string Publisher;
    float AVGScore;
    int ScoreCount;
    float Scoresum;
    float Price;
    bool isBorrowed;
    int BorrowedBy;
    time_t BorrowDate;
    time_t ReturnDate;
};
int bookcount = 0;
Book books[20];

void mainmenu()
{
    system("cls");
    cout << "--Admin--" << endl;
    cout << "1-Add Books" << endl;
    cout << "2-Show Books" << endl;
    cout << "3-Add Member" << endl;
    cout << "4-Show Member" << endl;
    cout << "5-Delete Book" << endl;
    cout << "6-Delete Member" << endl;
    cout << "7-Add to the Borrowed list" << endl;
    cout << "8-Show the Borrowed list" << endl;
    cout << "9-Delete Borrow" << endl;
    cout << "10-Add Score to Book" << endl;
    cout << "11-Score to Members" << endl;
    cout << "12-Searching for Book" << endl;
    cout << "13-Best Books" << endl;
    cout << "20-HELP" << endl;
    cout << "99-EXIT" << endl;
}

void SaveBook()
{
    ofstream file("books.csv");
    if (!file)
    {
        system("cls");
        cout << "Cannot save data!" << endl;
        system("pause");
        return;
    }
    for (int i = 0; i < bookcount; i++)
    {
        file << books[i].BookID << "|" << books[i].Bookname << "|";
        file << books[i].Author << "|" << books[i].Year << "|" << books[i].Publisher << "|";
        file << books[i].Price << "|";
        file << books[i].isBorrowed << "|" << books[i].BorrowedBy << "|" << books[i].ScoreCount << "|" << books[i].Scoresum << "|" << books[i].ReturnDate << endl;
    }
}

void LoadBook()
{
    ifstream file("books.csv");
    if (!file)
    {
        return;
    }
    string line, temp;
    bookcount = 0;

    while (getline(file, line))
    {
        if (bookcount >= 20)
        {
            break;
        }
        if (line.empty())
        {
            continue;
        }
        stringstream ss(line);
        try
        {
            getline(ss, temp, '|');
            books[bookcount].BookID = stoi(temp);
            getline(ss, books[bookcount].Bookname, '|');
            getline(ss, books[bookcount].Author, '|');
            getline(ss, books[bookcount].Year, '|');
            getline(ss, books[bookcount].Publisher, '|');
            getline(ss, temp, '|');
            books[bookcount].Price = stof(temp);
            getline(ss, temp, '|');
            books[bookcount].isBorrowed = (temp == "1");
            getline(ss, temp, '|');
            books[bookcount].BorrowedBy = stoi(temp);
            getline(ss, temp, '|');
            books[bookcount].ScoreCount = stoi(temp);
            getline(ss, temp, '|');
            books[bookcount].Scoresum = stof(temp);
            getline(ss, temp);
            books[bookcount].ReturnDate = stod(temp);

            if (books[bookcount].ScoreCount > 0)
            {
                books[bookcount].AVGScore =
                    books[bookcount].Scoresum / books[bookcount].ScoreCount;
            }
            else
            {
                books[bookcount].AVGScore = 0;
            }
            bookcount++;
        }
        catch (const std::exception &e)
        {
            continue;
        }
    }
}

void AddBook()
{
    float Score;
    system("cls");
    if (bookcount >= 20)
    {
        cout << "Book list is full! " << endl;
        system("pause");
        return;
    }
    cout << "pls enter Book ID: ";
    cin >> books[bookcount].BookID;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    cout << "pls enter Book name: ";
    getline(cin, books[bookcount].Bookname);

    cout << "pls enter Author: ";
    getline(cin, books[bookcount].Author);

    cout << "pls enter Year: ";
    cin >> books[bookcount].Year;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    cout << "pls enter Publisher: ";
    getline(cin, books[bookcount].Publisher);

    cout << "pls enter Score(0/10): ";
    cin >> Score;
    books[bookcount].ScoreCount = 1;
    books[bookcount].Scoresum = Score;
    books[bookcount].AVGScore = Score;
    cout << "pls enter Price: ";
    cin >> books[bookcount].Price;
    books[bookcount].isBorrowed = false;
    books[bookcount].BorrowedBy = -1;
    bookcount++;
}

void Showbook()
{
    system("cls");
    cout << "______________________________________________________________________________" << endl;
    cout << "|ID -- Name -- Author -- Year -- pulisher -- AVGScore -- Price -- isBorrowed?|" << endl;
    cout << "|____________________________________________________________________________|" << endl;
    for (int i = 0; i < bookcount; i++)
    {
        cout << books[i].BookID << " -- " << books[i].Bookname << " -- ";
        cout << books[i].Author << " -- " << books[i].Year << " -- " << books[i].Publisher << " -- ";
        cout << books[i].AVGScore << " -- " << books[i].Price << " -- ";
        cout << std::boolalpha << books[i].isBorrowed << std::noboolalpha << endl;
    }
    system("pause");
}

void SaveMember()
{
    ofstream file("members.csv");
    if (!file)
    {
        cout << "Cannot save data!" << endl;
        return;
    }
    for (int i = 0; i < Membercount; i++)
    {
        file << Members[i].MemberID << "|" << Members[i].MemberFirstName << "|";
        file << Members[i].MemberLastName << "|" << Members[i].MemberBirthYear << "|" << Members[i].MemberShipYear << "|";
        file << Members[i].MemberScore << "|";
        file << Members[i].BorrowedBookID << "|" << Members[i].isBanned << endl;
    }
}

void LoadMember()
{
    ifstream file("members.csv");
    if (!file)
    {
        return;
    }
    string line, temp;
    Membercount = 0;
    while (getline(file, line))
    {
        if (Membercount >= 20)
        {
            break;
        }
        if (line.empty())
        {
            continue;
        }
        stringstream ss(line);
        try
        {
            getline(ss, temp, '|');
            Members[Membercount].MemberID = stoi(temp);
            getline(ss, Members[Membercount].MemberFirstName, '|');
            getline(ss, Members[Membercount].MemberLastName, '|');
            getline(ss, Members[Membercount].MemberBirthYear, '|');
            getline(ss, Members[Membercount].MemberShipYear, '|');
            getline(ss, temp, '|');
            Members[Membercount].MemberScore = stof(temp);
            getline(ss, temp);
            Members[Membercount].BorrowedBookID = stoi(temp);
            getline(ss, temp, '|');
            Members[Membercount].isBanned = (temp == "1");

            Membercount++;
        }
        catch (const exception &)
        {
            continue;
        }
    }
}

void AddMember()
{
    if (Membercount >= 20)
    {
        cout << "Member list is full! " << endl;
        system("pause");
        return;
    }
    system("cls");
    cout << "pls enter Member ID: ";
    cin >> Members[Membercount].MemberID;
    cout << "pls enter first name: ";
    cin >> Members[Membercount].MemberFirstName;
    cout << "pls enter last name: ";
    cin >> Members[Membercount].MemberLastName;
    cout << "pls enter birth year: ";
    cin >> Members[Membercount].MemberBirthYear;
    cout << "pls enter score(0/10): ";
    cin >> Members[Membercount].MemberScore;
    cout << "pls enter ship year: ";
    cin >> Members[Membercount].MemberShipYear;
    Members[Membercount].BorrowedBookID = -1;
    Membercount++;
}

void ShowMember()
{
    system("cls");
    cout << "_______________________________________________________________________________" << endl;
    cout << "|ID -- FirstName -- LastName -- BirthYear -- ShipYear -- Score -- BorrowBookID|" << endl;
    cout << "|_____________________________________________________________________________|" << endl;
    for (int i = 0; i < Membercount; i++)
    {
        if (Members[i].isBanned == false)
        {
            cout << Members[i].MemberID << " -- " << Members[i].MemberFirstName << " -- ";
            cout << Members[i].MemberLastName << " -- " << Members[i].MemberBirthYear << " -- ";
            cout << Members[i].MemberShipYear << " -- " << Members[i].MemberScore << " -- ";
            if (Members[i].BorrowedBookID == -1)
                cout << "false" << endl;
            else
                cout << "true" << endl;
        }
        else
        {
            cout << "Member with ID (" << Members[i].MemberID << ") is Banned! " << endl;
        }
    }
    system("pause");
}

void DeleteBook()
{
    system("cls");
    int deletedBook;
    bool Succes = false;
    cout << "pls enter Book ID to Delete: ";
    cin >> deletedBook;
    for (int i = 0; i < bookcount; i++)
    {
        if (books[i].BookID == deletedBook)
        {
            if (books[i].isBorrowed)
            {
                cout << "Book is borrowed. cannot delete! " << endl;
                return;
            }
            for (int j = i; j < bookcount - 1; j++)
            {
                books[j] = books[j + 1];
            }
            bookcount--;
            Succes = true;
            cout << "book with ID " << deletedBook << " deleted!" << endl;
            break;
        }
    }
    if (Succes == false)
    {
        cout << "book with ID " << deletedBook << " not found!" << endl;
    }
    system("pause");
}

void DeleteMember()
{
    system("cls");
    int deletedmember;
    bool Succes = false;
    cout << "pls enter Member ID to delete: ";
    cin >> deletedmember;
    for (int i = 0; i < Membercount; i++)
    {
        if (Members[i].MemberID == deletedmember)
        {
            if (Members[i].BorrowedBookID != -1)
            {
                cout << "Member has borrowed a book. i cant delete! " << endl;
                system("pause");
                return;
            }
            for (int j = i; j < Membercount - 1; j++)
            {
                Members[j] = Members[j + 1];
            }
            Succes = true;
            cout << "Member with ID " << deletedmember << " deleted! " << endl;
            Membercount--;
            break;
        }
    }
    if (Succes == false)
    {
        cout << "Member with ID " << deletedmember << " not found! " << endl;
    }
    system("pause");
}

void AddBorrow()
{
    system("cls");
    int TbookedID, TMemberID;
    int IndexM = -1, IndexB = -1;
    bool MSucces = false, BSucces = false, IDfound = true;
    cout << "pls enter Book ID: " << endl;
    cin >> TbookedID;
    cout << "pls enter Member ID: " << endl;
    cin >> TMemberID;
    for (int i = 0; i < Membercount; i++)
    {
        if (Members[i].MemberID == TMemberID)
        {
            if (Members[i].isBanned == true)
            {
                cout << "this Member is BANN! " << endl;
                return;
            }
            if (Members[i].BorrowedBookID != -1)
            {
                cout << "this Member have Borrow! " << endl;
                return;
            }
            IndexM = i;
            MSucces = true;
            break;
        }
    }
    for (int i = 0; i < bookcount; i++)
    {
        if (books[i].BookID == TbookedID)
        {
            if (books[i].isBorrowed == false && books[i].BorrowedBy == -1)
            {
                IndexB = i;
                BSucces = true;
                break;
            }
            else
            {
                cout << "ur targer Book is Borrowed! " << endl;
                break;
            }
        }
    }
    if (MSucces == true && BSucces == true)
    {
        Members[IndexM].BorrowedBookID = TbookedID;
        books[IndexB].BorrowedBy = TMemberID;
        books[IndexB].isBorrowed = true;
        time_t now = time(0);
        books[IndexB].BorrowDate = now;
        books[IndexB].ReturnDate = now + 7 * 24 * 3600;
        cout << "Book with ID " << TbookedID << " Succesfully Borrowed to Member with ID " << TMemberID << endl;
        if (Members[IndexM].MemberScore < 10)
        {
            Members[IndexM].MemberScore += 0.5;
        }
    }
    else
    {
        cout << "ID not found! " << endl;
    }
    system("pause");
}

void ShowBorrow()
{
    system("cls");
    for (int i = 0; i < bookcount; i++)
    {
        for (int j = 0; j < Membercount; j++)
        {
            if (books[i].BookID == Members[j].BorrowedBookID && books[i].BorrowedBy == Members[j].MemberID)
            {
                cout << "Book with ID (" << books[i].BookID << ") is Borrowed to Member with ID (" << Members[j].MemberID << ") \t";
                time_t now = time(0);
                double diff = difftime(books[i].ReturnDate, now);
                if (diff > 0)
                {
                    int Dleft = diff / (24 * 3600);
                    cout << "You have " << Dleft << " days to return the book! " << endl;
                }
                else
                {
                    int Dleft = (-diff) / (24 * 3600);
                    cout << "ur time is done " << Dleft << " days late" << endl;
                }
            }
        }
    }
    system("pause");
}

void DeleteBorrow()
{
    system("cls");
    int TBook;
    bool Succes = false;
    cout << "pls enter Book ID for Remove Borrow: " << endl;
    cin >> TBook;
    for (int i = 0; i < bookcount; i++)
    {
        if (books[i].BookID == TBook)
        {
            if (!books[i].isBorrowed)
            {
                cout << "This book is not borrowed! " << endl;
                system("pause");
                return;
            }
            for (int j = 0; j < Membercount; j++)
            {
                if (books[i].BorrowedBy == Members[j].MemberID)
                {
                    books[i].BorrowedBy = -1;
                    Members[j].BorrowedBookID = -1;
                    books[i].isBorrowed = false;
                    cout << "Book with ID (" << TBook << ") Removed from Borrow list! " << endl;
                    Succes = true;
                    time_t now = time(0);
                    double diff = difftime(books[i].ReturnDate, now);
                    books[i].ReturnDate = -1;
                    books[i].BorrowDate = -1;
                    if (diff < 0)
                    {
                        int DPassed = (-diff) / (3600 * 24);
                        float reduceScore = DPassed * 0.5f;
                        Members[j].MemberScore -= reduceScore;
                        cout << "Member score has decreased by" << reduceScore << endl;
                    }
                    if (Members[j].MemberScore <= 0)
                    {
                        Members[j].MemberScore = 0;
                        cout << "Member whith ID " << Members[j].MemberID << " Banned from the library" << endl;
                        Members[j].isBanned = true;
                    }
                    break;
                }
            }
        }
    }
    if (Succes == false)
    {
        cout << "ID not found! " << endl;
    }
    system("pause");
}

void ScoreRatingB()
{
    system("cls");
    int TBook, BScore;
    bool Succes = false;
    cout << "pls Enter Book ID u want to score: " << endl;
    cin >> TBook;
    cout << "pls Enter Score(0/10): " << endl;
    cin >> BScore;
    for (int i = 0; i < bookcount; i++)
    {
        if (books[i].BookID == TBook && 0 <= BScore && BScore <= 10)
        {
            books[i].ScoreCount++;
            books[i].Scoresum += BScore;
            books[i].AVGScore = books[i].Scoresum / books[i].ScoreCount;
            cout << "Score of the book was recorded! " << endl;
            Succes = true;
            break;
        }
    }
    if (Succes == false)
    {
        cout << "ID not found! OR Score is Wrong! " << endl;
    }
    system("pause");
}

void ScoreRatingM()
{
    system("cls");
    int Score, TMember;
    bool Succes = false;
    cout << "pls Enter Member ID u want to score: " << endl;
    cin >> TMember;
    cout << "pls Enter Score(0/10): ";
    cin >> Score;
    for (int i = 0; i < Membercount; i++)
    {
        if (Members[i].MemberID == TMember)
        {
            if (Score < 0 || Score > 10)
            {
                cout << "Invalid Score! " << endl;
                return;
            }
            Members[i].MemberScore = Score;
            Succes = true;
            cout << "Score of the Member was Recorded! ";
            break;
        }
    }
    if (Succes == false)
    {
        cout << "ID not found! ";
    }
    system("pause");
}

void SearchMenu()
{
    system("cls");
    cout << "1-Search Book ID" << endl;
    cout << "2-Search Book name" << endl;
    cout << "3-Search Author" << endl;
    cout << "4-Search Score" << endl;
    cout << "5-EXIT" << endl;
}

void SearchBookID()
{
    system("cls");
    int TBook;
    bool Succes = false;
    cout << "Enter Book ID for searching!" << endl;
    cin >> TBook;
    cout << "______________________________________________________________________________" << endl;
    cout << "|ID -- Name -- Author -- Year -- pulisher -- AVGScore -- Price -- isBorrowed?|" << endl;
    cout << "|____________________________________________________________________________|" << endl;
    for (int i = 0; i < bookcount; i++)
    {
        if (TBook == books[i].BookID)
        {
            cout << books[i].BookID << " -- " << books[i].Bookname << " -- " << books[i].Author << " -- " << books[i].Year << " -- " << books[i].Publisher << " -- ";
            cout << books[i].AVGScore << " -- " << books[i].Price << " -- " << std::boolalpha << books[i].isBorrowed << endl;
            Succes = true;
        }
    }
    if (Succes == false)
    {
        cout << "ID not found! ";
    }
    system("pause");
}

string lowerandnospace(const string &str)
{
    string result;
    for (char c : str)
    {
        if (!isspace(c))
        {
            result += tolower(c);
        }
    }
    return result;
}

void SearchingBookName()
{
    system("cls");
    string TBook;
    bool Succes = false;
    cout << "Enter Book Name: " << endl;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    getline(cin, TBook);
    string input = lowerandnospace(TBook);
    cout << "______________________________________________________________________________" << endl;
    cout << "|ID -- Name -- Author -- Year -- pulisher -- AVGScore -- Price -- isBorrowed?|" << endl;
    cout << "|____________________________________________________________________________|" << endl;
    for (int i = 0; i < bookcount; i++)
    {
        string bookname = lowerandnospace(books[i].Bookname);
        if (bookname.find(input) != string::npos)
        {
            cout << books[i].BookID << " -- " << books[i].Bookname << " -- " << books[i].Author << " -- " << books[i].Year << " -- " << books[i].Publisher << " -- ";
            cout << books[i].AVGScore << " -- " << books[i].Price << " -- " << std::boolalpha << books[i].isBorrowed << endl;
            Succes = true;
        }
    }
    if (Succes == false)
    {
        cout << "Not found! ";
    }
    system("pause");
}

void SearchingBookAuthor()
{

    system("cls");
    string TAuthor;
    bool Succes = false;
    cout << "Enter Book Author: " << endl;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    getline(cin, TAuthor);
    string input = lowerandnospace(TAuthor);
    cout << "______________________________________________________________________________" << endl;
    cout << "|ID -- Name -- Author -- Year -- pulisher -- AVGScore -- Price -- isBorrowed?|" << endl;
    cout << "|____________________________________________________________________________|" << endl;
    for (int i = 0; i < bookcount; i++)
    {
        string author = lowerandnospace(books[i].Author);

        if (author.find(input) != string::npos)
        {
            cout << books[i].BookID << " -- " << books[i].Bookname << " -- " << books[i].Author << " -- " << books[i].Year << " -- " << books[i].Publisher << " -- ";
            cout << books[i].AVGScore << " -- " << books[i].Price << " -- " << std::boolalpha << books[i].isBorrowed << endl;
            Succes = true;
        }
    }
    if (Succes == false)
    {
        cout << "Not found! ";
    }
    system("pause");
}

void SearchingScore()
{
    system("cls");
    float minTScore, maxTScore;
    bool Succes = false;
    cout << "pls Enter ur Range" << endl;
    cout << "pls Enter min Score u want!: " << endl;
    cin >> minTScore;
    cout << "pls Enter max Score u want!: " << endl;
    cin >> maxTScore;
    if (minTScore > maxTScore)
    {
        swap(minTScore, maxTScore);
    }
    cout << "______________________________________________________________________________" << endl;
    cout << "|ID -- Name -- Author -- Year -- pulisher -- AVGScore -- Price -- isBorrowed?|" << endl;
    cout << "|____________________________________________________________________________|" << endl;
    for (int i = 0; i < bookcount; i++)
    {
        if (minTScore <= books[i].AVGScore && books[i].AVGScore <= maxTScore)
        {
            cout << books[i].BookID << " -- " << books[i].Bookname << " -- " << books[i].Author << " -- " << books[i].Year << " -- " << books[i].Publisher << " -- ";
            cout << books[i].AVGScore << " -- " << books[i].Price << " -- " << std::boolalpha << books[i].isBorrowed << endl;
            Succes = true;
        }
    }
    if (Succes == false)
    {
        cout << "Not found! " << endl;
    }
    system("pause");
}

void Searching()
{
    system("cls");
    int key;
    do
    {
        SearchMenu();
        cin >> key;
        switch (key)
        {
        case 1:
            SearchBookID();
            break;
        case 2:
            SearchingBookName();
            break;
        case 3:
            SearchingBookAuthor();
            break;
        case 4:
            SearchingScore();
            break;
        default:
            break;
        }
    } while (key != 5);
}

string Hiddenpassword()
{
    string password;
    char ch;
    while (true)
    {
        ch = _getch();
        if (ch == 13)
        {
            cout << endl;
            break;
        }
        else if (ch == 8)
        {
            if (!password.empty())
            {
                password.pop_back();
                cout << "\b \b";
            }
        }
        else if (ch == 0 || ch == -32)
        {
            _getch();
        }
        else
        {
            password.push_back(ch);
            cout << '*';
        }
    }
    return password;
}

bool Login()
{
    system("cls");
    ifstream file("password.txt");
    if (!file)
    {
        cout << "somthing wrong in files! " << endl;
        system("pause");
        return false;
    }
    string RPass, input;

    int TRY = 3;
    file >> RPass;
    while (TRY > 0)
    {
        cout << "Enter Password :";
        input = Hiddenpassword();
        TRY--;
        if (input == RPass)
        {
            cout << "U IN dude!" << endl;
            system("pause");
            return true;
        }
        cout << "Wrong! u have " << TRY << " try..." << endl;
        system("pause");
    }
    cout << "U out Bad boy! " << endl;
    return false;
}

void BestBooks()
{
    system("cls");
    cout << "BEST BOOKS" << endl;
    cout << "______________________________________________________________________________" << endl;
    cout << "|ID -- Name -- Author -- Year -- pulisher -- AVGScore -- Price -- isBorrowed?|" << endl;
    cout << "|____________________________________________________________________________|" << endl;
    for (int i = 0; i < bookcount; i++)
    {
        if (books[i].AVGScore >= 9)
        {
            cout << books[i].BookID << " -- " << books[i].Bookname << " -- ";
            cout << books[i].Author << " -- " << books[i].Year << " -- " << books[i].Publisher << " -- ";
            cout << books[i].AVGScore << " -- " << books[i].Price << " -- ";
            cout << std::boolalpha << books[i].isBorrowed << std::noboolalpha << endl;
        }
    }
    system("pause");
}

float ScoreRange()
{
    for (int i = 0; i < bookcount; i++)
    {
        if (books[i].AVGScore > 10)
        {
            books[i].AVGScore = 10;
        }
        else if (books[i].AVGScore < 0)
        {
            books[i].AVGScore = 0;
        }
    }
    for (int i = 0; i < Membercount; i++)
    {
        if (Members[i].MemberScore > 10)
        {
            Members[i].MemberScore = 10;
        }
        else if (Members[i].MemberScore < 0)
        {
            Members[i].MemberScore = 0;
        }
    }
}

void Help()
{
    system("cls");
    cout << "Hello World i'm LbAaO... " << endl;
    cout << "i'm student of Computer Enginear in SKU " << endl;
    cout << "its a Simple test Program for Library Managing with C++ " << endl;
    cout << "just enter number of Section u Want" << endl;
    cout << "i have too weakness in programing and English pls don't notice " << endl;
    cout << "injoy and thanks for ur TIME! " << endl;
    cout << "@lbaao" << endl;
    cout << "\n \n \n \n";
    system("pause");
}

void UserMenu()
{
    int key;
    do
    {
        system("cls");
        cout << "1-Show Books" << endl;
        cout << "2-Score to Books" << endl;
        cout << "3-Searching for Books" << endl;
        cout << "4-Best Books" << endl;
        cout << "5-Help" << endl;
        cout << "6-Exit" << endl;

        cin >> key;
        switch (key)
        {
        case 1:
            Showbook();
            break;
        case 2:
            ScoreRatingB();
            break;
        case 3:
            Searching();
            break;
        case 4:
            BestBooks();
            break;
        case 5:
            Help();
            break;
        default:
            break;
        }
    } while (key != 6);
}

int EnterMenu()
{
    int key;
    do
    {
        system("cls");
        cout << "Choose ur Rule: " << endl;
        cout << "1-Admin" << endl;
        cout << "2-User" << endl;
        cout << "3-Exit" << endl;
        cin >> key;
        switch (key)
        {
        case 3:
            return 3;
            break;
        case 2:
            UserMenu();
            break;
        default:
            break;
        }
    } while (key != 1);
}

int main()
{
    int key;
    LoadBook();
    LoadMember();
    if (EnterMenu() == 3)
    {
        return 0;
    }
    if (!Login())
    {
        return 0;
    }
    do
    {
        mainmenu();
        ScoreRange();
        cin >> key;
        switch (key)
        {
        case 1:
            AddBook();
            break;
        case 2:
            Showbook();
            break;
        case 3:
            AddMember();
            break;
        case 4:
            ShowMember();
            break;
        case 5:
            DeleteBook();
            break;
        case 6:
            DeleteMember();
            break;
        case 7:
            AddBorrow();
            break;
        case 8:
            ShowBorrow();
            break;
        case 9:
            DeleteBorrow();
            break;
        case 10:
            ScoreRatingB();
            break;
        case 11:
            ScoreRatingM();
            break;
        case 12:
            Searching();
            break;
        case 13:
            BestBooks();
            break;
        case 20:
            Help();
            break;
        default:
            break;
        }
    } while (key != 99);
    SaveBook();
    SaveMember();
    return 0;
}