// Modiriat Eghamatgaah.
#include <iostream>
#include <fstream>
#include <string>
#include <sstream>
#include <iomanip>
#include <limits>
#include <conio.h>
using namespace std;

const int Max_User = 50;
const int Max_Eghamatgaah = 20;
const int Max_Reservation = 20;

unsigned long long simplehash(const string str)
{
    unsigned long long hash = 5381;
    for (unsigned char c : str)
    {
        hash = hash * 33 + c;
    }
    return hash;
}

class Eghamatgaah
{
private:
    int id;
    string name;
    double price;
    int capacity;
    bool available;

public:
    Eghamatgaah() : id(0), name(""), price(0.0), capacity(0), available(true) {}
    Eghamatgaah(int i, const string n, double p, int cap, bool av = true)
        : id(i), name(n), price(p), capacity(cap), available(av) {}
    int getid() const { return id; }
    string getname() const { return name; }
    double getprice() const { return price; }
    int getcapacity() const { return capacity; }
    bool isavailable() const { return available; }
    void setavailable(bool av) { available = av; }
    void setname(const string n) { name = n; }
    void setprice(double p) { price = p; }
    void setcapacity(int c) { capacity = c; }
    void display() const
    {
        cout << left << setw(5) << id << setw(20) << name << setw(10) << price << setw(10) << capacity << (available ? "Available" : "Reserved") << endl;
    }
};

class EghamatgaahDatabase
{
private:
    Eghamatgaah egh[Max_Eghamatgaah];
    int count;

public:
    EghamatgaahDatabase() : count(0) {}
    void loadfromfile(const string filename)
    {
        ifstream infile(filename);
        if (!infile)
            return;
        count = 0;
        string line;
        while (getline(infile, line) && count < Max_Eghamatgaah)
        {
            if (line.empty())
                continue;
            stringstream ss(line);
            string idstr, name, pricestr, capstr, availstr;
            if (getline(ss, idstr, ':') && getline(ss, name, ':') &&
                getline(ss, pricestr, ':') && getline(ss, capstr, ':') &&
                getline(ss, availstr, ':'))
            {
                int id = stoi(idstr);
                double price = stod(pricestr);
                int cap = stoi(capstr);
                bool avail = (availstr == "1");
                egh[count] = Eghamatgaah(id, name, price, cap, avail);
                count++;
            }
        }
        infile.close();
    }
    void savetofile(const string filename)
    {
        ofstream out(filename);
        for (int i = 0; i < count; i++)
        {
            out << egh[i].getid() << ":" << egh[i].getname() << ":" << egh[i].getprice() << ":" << egh[i].getcapacity() << ":" << (egh[i].isavailable() ? "1" : "0") << endl;
        }
        out.close();
    }
    bool addEghamatgaah(const Eghamatgaah a)
    {
        if (count >= Max_Eghamatgaah)
            return false;
        egh[count++] = a;
        savetofile("Eghamatgaah.csv");
        return true;
    }
    void displayall() const
    {
        cout << left << setw(5) << "ID" << setw(20) << "Name" << setw(10) << "Price" << setw(10) << "Capacity" << "Status" << endl;
        cout << "---------------------------------------------------------" << endl;
        for (int i = 0; i < count; i++)
        {
            egh[i].display();
        }
    }
    Eghamatgaah *findbyid(int id)
    {
        for (int i = 0; i < count; i++)
        {
            if (egh[i].getid() == id)
                return &egh[i];
        }
        return nullptr;
    }
    bool updateEghamatgaah(int id, const string name, double price, int cap, bool avail)
    {
        Eghamatgaah *a = findbyid(id);
        if (!a)
            return false;
        a->setname(name);
        a->setprice(price);
        a->setcapacity(cap);
        a->setavailable(avail);
        savetofile("Eghamatgaah.csv");
        return true;
    }
    bool deleteEghamatgaah(int id)
    {
        int idx = -1;
        for (int i = 0; i < count; i++)
        {
            if (egh[i].getid() == id)
            {
                idx = i;
                break;
            }
        }
        if (idx == -1)
            return false;
        for (int i = idx; i < count - 1; i++)
        {
            egh[i] = egh[i + 1];
        }
        count--;
        savetofile("Eghamatgaah.csv");
        return true;
    }
    int getcount() const { return count; }
};

class Reservation
{
private:
    int reservationid;
    string username;
    int Eghamatgaahid;
    string date;

public:
    Reservation() : reservationid(0), username(""), Eghamatgaahid(0), date("") {}
    Reservation(int rid, const string user, int aid, const string dt) : reservationid(rid), username(user), Eghamatgaahid(aid), date(dt) {}
    int getReservationid() const { return reservationid; }
    string getUsername() const { return username; }
    int getEghamatgaahid() const { return Eghamatgaahid; }
    string getDate() const { return date; }
    void display() const
    {
        cout << left << setw(5) << reservationid << setw(15) << username << setw(5) << Eghamatgaahid << setw(12) << date << endl;
    }
};

class ReservationDatabase
{
private:
    Reservation res[Max_Reservation];
    int count;

public:
    ReservationDatabase() : count(0) {}
    void loadfromfile(const string filename)
    {
        ifstream infile(filename);
        if (!infile)
            return;
        count = 0;
        string line;
        while (getline(infile, line) && count < Max_Reservation)
        {
            if (line.empty())
                continue;
            stringstream ss(line);
            string ridstr, user, aidstr, date;
            if (getline(ss, ridstr, ':') && getline(ss, user, ':') && getline(ss, aidstr, ':') && getline(ss, date, ':'))
            {
                int rid = stoi(ridstr);
                int aid = stoi(aidstr);
                res[count++] = Reservation(rid, user, aid, date);
            }
        }
        infile.close();
    }
    void savetofile(const string filename)
    {
        ofstream out(filename);
        for (int i = 0; i < count; i++)
        {
            out << res[i].getReservationid() << ":" << res[i].getUsername() << ":" << res[i].getEghamatgaahid() << ":" << res[i].getDate() << endl;
        }
        out.close();
    }
    int generatenewid()
    {
        return (count == 0) ? 1 : res[count - 1].getReservationid() + 1;
    }
    bool addreservation(const string username, int eghid, const string date)
    {
        if (count >= Max_Reservation)
            return false;
        int newid = generatenewid();
        res[count++] = Reservation(newid, username, eghid, date);
        savetofile("Reservation.csv");
        return true;
    }
    void displaybyuser(const string username) const
    {
        cout << left << setw(5) << "ID" << setw(15) << "User" << setw(8) << "EghID" << setw(12) << "Date" << endl;
        cout << "----------------------------------------" << endl;
        for (int i = 0; i < count; i++)
        {
            if (res[i].getUsername() == username)
            {
                res[i].display();
            }
        }
    }
    void displayall() const
    {
        cout << left << setw(5) << "ID" << setw(15) << "User" << setw(5) << "AccID" << setw(12) << "Date" << endl;
        cout << "----------------------------------------" << endl;
        for (int i = 0; i < count; i++)
        {
            res[i].display();
        }
    }
    bool iseghamatgaahreserved(int eghid) const
    {
        for (int i = 0; i < count; i++)
        {
            if (res[i].getEghamatgaahid() == eghid)
                return true;
        }
        return false;
    }
};

class AdminCLS
{
private:
    string AdminUser;
    string AdminPass;

public:
    AdminCLS()
    {
        AdminUser = "admin";
        AdminPass = "admin123";
    }
    bool isAdmin(const string user, const string pass) const
    {
        return (user == AdminUser && pass == AdminPass);
    }
};

class UsersCLS
{
private:
    string username;
    string password;

public:
    UsersCLS() : username(""), password("") {}
    UsersCLS(const string user, const string pass) : username(user), password(pass) {}
    bool checkPassword(const string user, const string passinput) const
    {
        return (username == user && to_string(simplehash(passinput)) == password);
    }
    string getUsername() const { return username; }
};

class UserDatabase
{
private:
    UsersCLS users[Max_User];
    int count;

public:
    UserDatabase() : count(0) {}
    void loadFromFile(const string filename)
    {
        ifstream infile(filename);
        if (!infile)
        {
            return;
        }
        string line;
        while (getline(infile, line) && count < Max_User)
        {
            if (line.empty())
                continue;
            stringstream ss(line);
            string user, pass;
            if (getline(ss, user, ':') && getline(ss, pass, ':'))
            {
                users[count] = UsersCLS(user, pass);
                count++;
            }
        }
        infile.close();
    }
    bool addUser(const string username, const string password)
    {
        if (count >= Max_User)
        {
            return false;
        }
        string hashstr = to_string(simplehash(password));
        users[count] = UsersCLS(username, hashstr);
        count++;
        return true;
    }
    bool authenticate(const string username, const string password) const
    {
        for (int i = 0; i < count; i++)
        {
            if (users[i].checkPassword(username, password))
            {
                return true;
            }
        }
        return false;
    }
    bool exsists(const string username) const
    {
        for (int i = 0; i < count; i++)
        {
            if (users[i].getUsername() == username)
            {
                return true;
            }
        }
        return false;
    }
};

EghamatgaahDatabase eghDB;
ReservationDatabase resDB;
string currentUser = "";

void AdminMenu()
{
    system("cls");
    cout << "--Admin--" << endl;
    cout << "1-Add" << endl;
    cout << "2-Show All" << endl;
    cout << "3-Edit" << endl;
    cout << "4-Delete" << endl;
    cout << "5-Show Reservations" << endl;
    cout << "6-Exit" << endl;
}

void Adminsection()
{
    int key;
    do
    {
        AdminMenu();
        cin >> key;
        if (cin.fail())
        {
            cout << "Invalid input! Please enter a number." << endl;
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            system("pause");
            continue;
        }
        switch (key)
        {
        case 1:
        {
            int id, cap;
            string name;
            double price;
            cout << "Enter ID: ";
            cin >> id;
            cin.ignore();
            cout << "Enter Name: ";
            getline(cin, name);
            cout << "Enter Price: ";
            cin >> price;
            cout << "Enter Capacity: ";
            cin >> cap;
            if (eghDB.addEghamatgaah(Eghamatgaah(id, name, price, cap, true)))
                cout << "Added successfully!" << endl;
            else
                cout << "Database is full!" << endl;
            system("pause");
            break;
        }
        case 2:
        {
            system("cls");
            eghDB.displayall();
            system("pause");
            break;
        }
        case 3:
        {
            int id;
            cout << "Enter accommodation ID to edit: ";
            cin >> id;
            Eghamatgaah *a = eghDB.findbyid(id);
            if (!a)
            {
                cout << "Not found!" << endl;
                system("pause");
                break;
            }
            string name;
            double price;
            int cap;
            char availCh;
            cin.ignore();
            cout << "New name (current: " << a->getname() << "): ";
            getline(cin, name);
            cout << "New price: ";
            cin >> price;
            cout << "New capacity: ";
            cin >> cap;
            cout << "Available (y/n)? ";
            cin >> availCh;
            bool avail = (availCh == 'y' || availCh == 'Y');
            eghDB.updateEghamatgaah(id, name, price, cap, avail);
            cout << "Updated." << endl;
            system("pause");
            break;
        }
        case 4:
        {
            int id;
            cout << "Enter ID to Delete: ";
            cin >> id;
            if (eghDB.deleteEghamatgaah(id))
            {
                cout << "Deleted." << endl;
            }
            else
            {
                cout << "Not found." << endl;
            }
            system("pause");
            break;
        }
        case 5:
        {
            system("cls");
            resDB.displayall();
            system("pause");
            break;
        }
        case 6:
            break;
        default:
            cout << "Wrong Input!" << endl;
            system("pause");
            break;
        }
    } while (key != 6);
}

void UserMenu()
{
    system("cls");
    cout << "--User--" << endl;
    cout << "1-Show All" << endl;
    cout << "2-Reservation" << endl;
    cout << "3-My Reserve" << endl;
    cout << "4-Exit" << endl;
}

void UserSection()
{
    int key;
    do
    {
        UserMenu();
        cin >> key;
        if (cin.fail())
        {
            cout << "Invalid input! Please enter a number." << endl;
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            system("pause");
            continue;
        }
        switch (key)
        {
        case 1:
        {
            system("cls");
            eghDB.displayall();
            system("pause");
            break;
        }
        case 2:
        {
            int id;
            string date;
            cout << "Enter Eghamatgaah ID to reserve: ";
            cin >> id;
            Eghamatgaah *a = eghDB.findbyid(id);
            if (!a)
            {
                cout << "Not found" << endl;
                system("pause");
                break;
            }
            if (!a->isavailable())
            {
                cout << "Already reserved!" << endl;
                system("pause");
                break;
            }
            cout << "Enter date: ";
            cin >> date;
            resDB.addreservation(currentUser, id, date);
            a->setavailable(false);
            eghDB.savetofile("Eghamatgaah.csv");
            cout << "Reservation Successfuly! " << endl;
            system("pause");
            break;
        }
        case 3:
        {
            system("cls");
            resDB.displaybyuser(currentUser);
            system("pause");
            break;
        }
        case 4:
            break;
        default:
            cout << "Wrong Input!" << endl;
            system("pause");
            break;
        }
    } while (key != 4);
}

bool isduplicate(const string user)
{
    ifstream infile("Users.csv");
    string line;
    while (getline(infile, line))
    {
        stringstream ss(line);
        string existinguser;
        getline(ss, existinguser, ':');
        if (existinguser == user)
        {
            return true;
        }
    }
    return false;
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

void signin()
{
    string username, password, password2;
    cout << "Enter Usersname: ";
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    getline(cin, username);
    cout << "Enter Password: ";
    password = Hiddenpassword();
    cout << "Confrim Password: ";
    password2 = Hiddenpassword();
    if (password2 != password)
    {
        system("cls");
        cout << "Password is Wrong!" << endl;
        system("pause");
        return;
    }
    if (isduplicate(username))
    {
        system("cls");
        cout << "Username is Invalid!" << endl;
        system("pause");
        return;
    }
    ofstream file("Users.csv", ios::app);
    if (!file)
    {
        system("cls");
        cout << "something wrong in files!" << endl;
        system("pause");
        return;
    }
    file << username << ":" << simplehash(password) << endl;
    file.close();
}

int login(const UserDatabase db)
{
    string username, password;
    cout << "Enter Username: ";
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    getline(cin, username);
    cout << "Enter Password: ";
    password = Hiddenpassword();
    AdminCLS admin;
    if (admin.isAdmin(username, password))
    {
        currentUser = username;
        return 2;
    }
    if (username == "admin")
    {
        system("cls");
        cout << "Invalid admin password!" << endl;
        system("pause");
        return 0;
    }
    if (db.authenticate(username, password))
    {
        currentUser = username;
        return 1;
    }
    system("cls");
    cout << "Invalid username or password" << endl;
    system("pause");
    return 0;
}

int main()
{
    UserDatabase database;
    eghDB.loadfromfile("Eghamatgaah.csv");
    resDB.loadfromfile("Reservation.csv");
    int key;
    do
    {
        system("cls");
        cout << "1-Sign in" << endl;
        cout << "2-Login" << endl;
        cout << "3-Exit" << endl;
        if (!(cin >> key))
        {
            cout << "Invalid input! Please enter a number." << endl;
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            system("pause");
            continue;
        }
        switch (key)
        {
        case 1:
            signin();
            break;
        case 2:
            int type;
            database.loadFromFile("Users.csv");
            type = login(database);
            if (type == 2)
            {
                cout << "Welcome Admin!" << endl;
                Adminsection();
            }
            else if (type == 1)
            {
                cout << "Welcome User!" << endl;
                UserSection();
            }
            break;
        case 3:
            return 0;
            break;
        default:
            cout << "Wrong Input!" << endl;
            system("pause");
            break;
        }
    } while (true);
    return 0;
}
