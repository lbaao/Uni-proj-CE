// system khat toolid!
#include <iostream>
#include <iomanip>
#include <limits>
using namespace std;

class machine
{
private:
    int bits[16];
    int getbit(int d, int u) const
    {
        int value = 0;
        int weight = 1;
        for (int i = d; i <= u; i++)
        {
            value += bits[i] * weight;
            weight *= 2;
        }
        return value;
    }

public:
    machine()
    {
        for (int i = 0; i < 16; i++)
        {
            bits[i] = 0;
        }
    };
    void store(int number)
    {
        int i = 0;
        while (number > 0 && i < 16)
        {
            bits[i] = number % 2;
            number = number / 2;
            i++;
        }
    }

    int getID() const { return getbit(0, 2); }
    int getinspected() const { return getbit(3, 3); }
    int gettemp() const { return getbit(4, 4); }
    int getavail() const { return getbit(5, 5); }
    int getsupervisor() const { return getbit(6, 6); }
    int getprior() const { return getbit(7, 8); }
    int getstatus() const { return getbit(9, 10); }
    int getamerstop() const { return getbit(11, 11); }
    int getsecur() const { return getbit(12, 12); }
    int getpower() const { return getbit(13, 13); }
    int gettype() const { return getbit(14, 15); }

    void info() const
    {
        const char *type[] = {"Production Line", "Robotic Hand", "Cutting machine", "Packaging machine"};
        const char *status[] = {"No need", "Routine", "Vital", "Highest Level"};
        const char *prior[] = {"Low", "normal", "high", "highest level"};
        const int w = 26;
        cout << left;
        cout << setw(w) << "Machine ID:" << getID() << endl;
        cout << setw(w) << "Get Inspected:" << (getinspected() ? "yes" : "no") << endl;
        cout << setw(w) << "Normal Temp:" << (gettemp() ? "yes" : "no") << endl;
        cout << setw(w) << "Availability of materials:" << (getavail() ? "yes" : "no") << endl;
        cout << setw(w) << "Supervisor:" << (getsupervisor() ? "yes" : "no") << endl;
        cout << setw(w) << "Priority:" << prior[getprior()] << endl;
        cout << setw(w) << "Status:" << status[getstatus()] << endl;
        cout << setw(w) << "Emergency:" << (getamerstop() ? "yes" : "no") << endl;
        cout << setw(w) << "Security Gaurd:" << (getsecur() ? "yes" : "no") << endl;
        cout << setw(w) << "Power Status:" << (getpower() ? "yes" : "no") << endl;
        cout << setw(w) << "Type of Machine:" << type[gettype()] << endl;
    }
    void printBinary() const
    {
        cout << "Binary:";
        for (int i = 15; i >= 0; i--)
            cout << bits[i];
        cout << endl;
    }
    bool RUN() const
    {
        bool ok = true;

        if (getpower() != 1)
        {
            cout << "Power is off." << endl;
            ok = false;
        }
        if (getsecur() != 1)
        {
            cout << "Security guard is open." << endl;
            ok = false;
        }
        if (getamerstop() != 0)
        {
            cout << "Emergency stop is active." << endl;
            ok = false;
        }
        if (getstatus() != 0 && getstatus() != 1)
        {
            cout << "Maintenance level is vital or highest." << endl;
            ok = false;
        }
        if (getsupervisor() != 1)
        {
            cout << "Supervisor is absent." << endl;
            ok = false;
        }
        if (gettemp() != 1)
        {
            cout << "Temperature is not normal." << endl;
            ok = false;
        }
        if (getavail() != 1)
        {
            cout << "Raw materials are not available." << endl;
            ok = false;
        }

        if (ok)
        {
            cout << "Machine is active." << endl;
            return true;
        }
        else
        {
            cout << "Machine is NOT active." << endl;
            return false;
        }
    }
    void PRIORITY_ACCESS()
    {
        if (getprior() != 0 && getprior() != 1)
        {
            cout << "PRIORITY ACCESS is ON" << endl;
        }
    }
    void MAINTENANCE_WARNING()
    {
        if (getstatus() != 0)
        {
            cout << "MAINTENANCE WARNING is ON" << endl;
        }
    }
    void CRITICAL_MAINTENANCE()
    {
        if (getstatus() == 3)
        {
            cout << "Priority Status is highest LEVEL...do something!" << endl;
        }
    }
    void PRODUCT_RELEASE()
    {
        if (getinspected() == 1)
        {
            cout << "this Product Released..." << endl;
        }
    }
};

int main()
{
    int number;
    while (true)
    {
        cout << "Enter a number (0-65535): ";
        cin >> number;
        if (cin.fail())
        {
            cin.clear();
            char c;
            while (cin.get(c) && c != '\n')
            {
                cout << "Invalid input! Try again..." << endl;
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
            }
        }
        else if (number < 0 || number > 65535)
            cout << "out of range! TRY again." << endl;
        else
        {
            break;
        }
    }
    machine m;
    m.store(number);
    cout << endl;
    m.printBinary();
    cout << endl;
    m.info();
    if (m.RUN())
    {
        m.PRIORITY_ACCESS();
        m.PRODUCT_RELEASE();
    }
    m.MAINTENANCE_WARNING();
    m.CRITICAL_MAINTENANCE();
    return 0;
}