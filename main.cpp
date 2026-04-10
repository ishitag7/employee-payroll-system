
#include <iostream>
#include <fstream>
#include <vector>
#include <map>
#include <string>
#include <iomanip>
#include <sstream>
#include <algorithm>

using namespace std;
class Employee
{
private:
    int empID;
    string name;
    double basicPay;
    double otHours;

        static const double OT_RATE;

    double computeTax(double gross) const
    {
        if (gross <= 15000.0)
            return 0.0;
        if (gross <= 30000.0)
            return gross * 0.05;
        if (gross <= 60000.0)
            return gross * 0.10;
        return gross * 0.20;
    }

public:
    // ── Constructors ──────────────────────────
    Employee() : empID(0), basicPay(0.0), otHours(0.0) {}

    Employee(int id, const string &n, double bp, double ot)
        : empID(id), name(n), basicPay(bp), otHours(ot) {}

    // ── Getters ───────────────────────────────
    int getEmpID() const { return empID; }
    string getName() const { return name; }
    double getBasicPay() const { return basicPay; }
    double getOTHours() const { return otHours; }

    // ── Salary Calculation Functions ──────────

    // 1. Gross salary
    double calcGross() const
    {
        return basicPay + (otHours * OT_RATE);
    }

    // 2. Tax amount
    double calcTax() const
    {
        return computeTax(calcGross());
    }

    // 3. Net pay
    double calcNetPay() const
    {
        return calcGross() - calcTax();
    }

    // ── Setter for OT update ──────────────────
    void setOTHours(double ot) { otHours = ot; }

    // ── Display pay slip ──────────────────────
    void printPaySlip() const
    {
        double gross = calcGross();
        double tax = calcTax();
        double netPay = calcNetPay();

        cout << "\n";
        cout << "  ╔══════════════════════════════════════╗\n";
        cout << "  ║        MONTHLY PAY SLIP              ║\n";
        cout << "  ╠══════════════════════════════════════╣\n";
        cout << "  ║  Emp ID   : " << left << setw(25) << empID << "║\n";
        cout << "  ║  Name     : " << left << setw(25) << name << "║\n";
        cout << "  ╠══════════════════════════════════════╣\n";
        cout << "  ║  Basic Pay: " << right << setw(12) << fixed << setprecision(2) << basicPay << " INR        ║\n";
        cout << "  ║  OT Hours : " << right << setw(12) << otHours << " hrs        ║\n";
        cout << "  ║  OT Pay   : " << right << setw(12) << (otHours * OT_RATE) << " INR        ║\n";
        cout << "  ╠══════════════════════════════════════╣\n";
        cout << "  ║  Gross Pay: " << right << setw(12) << gross << " INR        ║\n";
        cout << "  ║  Tax      : " << right << setw(12) << tax << " INR        ║\n";
        cout << "  ╠══════════════════════════════════════╣\n";
        cout << "  ║  Net Pay  : " << right << setw(12) << netPay << " INR        ║\n";
        cout << "  ╚══════════════════════════════════════╝\n";
    }

    // ── Serialise to one CSV line ─────────────
    string toCSV() const
    {
        return to_string(empID) + "," + name + "," +
               to_string(basicPay) + "," + to_string(otHours);
    }

    // ── Deserialise from one CSV line ─────────
    static Employee fromCSV(const string &line)
    {
        istringstream ss(line);
        string token;
        int id;
        string nm;
        double bp, ot;

        getline(ss, token, ',');
        id = stoi(token);
        getline(ss, nm, ',');
        getline(ss, token, ',');
        bp = stod(token);
        getline(ss, token, ',');
        ot = stod(token);

        return Employee(id, nm, bp, ot);
    }
};

// Static member definition
const double Employee::OT_RATE = 150.0;

// ──────────────────────────────────────────────
//  CLASS 2: PayrollSystem
//  Manages a vector<Employee> + file I/O
// ──────────────────────────────────────────────
class PayrollSystem
{
private:
    vector<Employee> employees;
    string fileName;

    // Check if EmpID already exists
    bool idExists(int id) const
    {
        for (const auto &e : employees)
            if (e.getEmpID() == id)
                return true;
        return false;
    }

    // Find index of employee by ID, returns -1 if not found
    int findIndex(int id) const
    {
        for (int i = 0; i < (int)employees.size(); i++)
            if (employees[i].getEmpID() == id)
                return i;
        return -1;
    }

public:
    // Constructor: load existing data
    PayrollSystem(const string &file = "payroll.csv") : fileName(file)
    {
        loadFromFile();
    }

    // ── 1. Add employee ───────────────────────
    void addEmployee()
    {
        int id;
        string name;
        double basicPay, otHours;

        cout << "\n  --- Add New Employee ---\n";

        // Validate unique ID
        while (true)
        {
            cout << "  Enter Employee ID (positive integer): ";
            if (cin >> id && id > 0)
            {
                if (!idExists(id))
                    break;
                cout << "  ✖ ID already exists. Try another.\n";
            }
            else
            {
                cout << "  ✖ Invalid input. Enter a positive integer.\n";
                cin.clear();
                cin.ignore(1000, '\n');
            }
        }
        cin.ignore();

        cout << "  Enter Name: ";
        getline(cin, name);

        // Validate basic pay
        while (true)
        {
            cout << "  Enter Basic Pay (>= 0): ";
            if (cin >> basicPay && basicPay >= 0)
                break;
            cout << "  ✖ Invalid. Must be non-negative.\n";
            cin.clear();
            cin.ignore(1000, '\n');
        }

        // Validate OT hours
        while (true)
        {
            cout << "  Enter OT Hours (>= 0): ";
            if (cin >> otHours && otHours >= 0)
                break;
            cout << "  ✖ Invalid. Must be non-negative.\n";
            cin.clear();
            cin.ignore(1000, '\n');
        }

        employees.emplace_back(id, name, basicPay, otHours);
        saveToFile();
        cout << "  ✔ Employee added successfully!\n";
    }

    // ── 2. Update overtime ────────────────────
    void updateOvertime()
    {
        int id;
        cout << "\n  --- Update Overtime ---\n";
        cout << "  Enter Employee ID: ";
        if (!(cin >> id))
        {
            cin.clear();
            cin.ignore(1000, '\n');
            return;
        }

        int idx = findIndex(id);
        if (idx == -1)
        {
            cout << "  ✖ Employee not found.\n";
            return;
        }

        double newOT;
        while (true)
        {
            cout << "  Enter new OT Hours (>= 0): ";
            if (cin >> newOT && newOT >= 0)
                break;
            cout << "  ✖ Invalid. Must be non-negative.\n";
            cin.clear();
            cin.ignore(1000, '\n');
        }

        employees[idx].setOTHours(newOT);
        saveToFile();
        cout << "  ✔ OT updated for " << employees[idx].getName() << ".\n";
    }

    // ── 3. Generate pay slip ──────────────────
    void generatePaySlip() const
    {
        int id;
        cout << "\n  Enter Employee ID for Pay Slip: ";
        if (!(cin >> id))
        {
            cin.clear();
            cin.ignore(1000, '\n');
            return;
        }

        int idx = findIndex(id);
        if (idx == -1)
        {
            cout << "  ✖ Employee not found.\n";
            return;
        }

        employees[idx].printPaySlip();
    }

    // ── 4. Total salary payout ────────────────
    void totalSalaryPayout() const
    {
        if (employees.empty())
        {
            cout << "  No employees on record.\n";
            return;
        }

        double total = 0.0;
        for (const auto &e : employees)
            total += e.calcNetPay();

        cout << "\n  ══════════════════════════════\n";
        cout << "  Total Monthly Payout: INR " << fixed << setprecision(2) << total << "\n";
        cout << "  No. of Employees    : " << employees.size() << "\n";
        cout << "  ══════════════════════════════\n";
    }

    // ── 5. Highest paid employee ──────────────
    void highestPaidEmployee() const
    {
        if (employees.empty())
        {
            cout << "  No employees on record.\n";
            return;
        }

        const Employee *best = &employees[0];
        for (const auto &e : employees)
            if (e.calcNetPay() > best->calcNetPay())
                best = &e;

        cout << "\n  ══════════════════════════════\n";
        cout << "  Highest Paid Employee\n";
        cout << "  ══════════════════════════════\n";
        best->printPaySlip();
    }

    // ── 6. List all employees (brief) ─────────
    void listEmployees() const
    {
        if (employees.empty())
        {
            cout << "  No employees on record.\n";
            return;
        }

        cout << "\n  " << left << setw(8) << "ID"
             << setw(20) << "Name"
             << setw(14) << "Basic Pay"
             << setw(12) << "OT Hrs"
             << setw(14) << "Net Pay" << "\n";
        cout << "  " << string(68, '-') << "\n";
        for (const auto &e : employees)
        {
            cout << "  " << left << setw(8) << e.getEmpID()
                 << setw(20) << e.getName()
                 << setw(14) << fixed << setprecision(2) << e.getBasicPay()
                 << setw(12) << e.getOTHours()
                 << setw(14) << e.calcNetPay() << "\n";
        }
    }

    // ── File Handling ──────────────────────────

    // Save all employees to CSV
    void saveToFile() const
    {
        ofstream ofs(fileName);
        if (!ofs)
        {
            cerr << "  ✖ Cannot open file for writing.\n";
            return;
        }
        for (const auto &e : employees)
            ofs << e.toCSV() << "\n";
        ofs.close();
    }

    // Load employees from CSV
    void loadFromFile()
    {
        ifstream ifs(fileName);
        if (!ifs)
            return; // file may not exist yet
        string line;
        while (getline(ifs, line))
        {
            if (!line.empty())
            {
                try
                {
                    employees.push_back(Employee::fromCSV(line));
                }
                catch (...)
                {
                    // Skip malformed lines
                }
            }
        }
        ifs.close();
    }
};

// ──────────────────────────────────────────────
//  MAIN – Menu-Driven Interface
// ──────────────────────────────────────────────
int main()
{
    PayrollSystem payroll("payroll.csv");

    int choice;
    do
    {
        cout << "\n";
        cout << "  ╔══════════════════════════════════════╗\n";
        cout << "  ║   EMPLOYEE PAYROLL MANAGEMENT SYSTEM ║\n";
        cout << "  ╠══════════════════════════════════════╣\n";
        cout << "  ║  1. Add Employee                     ║\n";
        cout << "  ║  2. Update Overtime Hours            ║\n";
        cout << "  ║  3. Generate Pay Slip (by ID)        ║\n";
        cout << "  ║  4. Total Monthly Salary Payout      ║\n";
        cout << "  ║  5. Highest Paid Employee            ║\n";
        cout << "  ║  6. List All Employees               ║\n";
        cout << "  ║  0. Exit                             ║\n";
        cout << "  ╚══════════════════════════════════════╝\n";
        cout << "  Enter choice: ";

        if (!(cin >> choice))
        {
            cout << "  ✖ Invalid input. Enter a number.\n";
            cin.clear();
            cin.ignore(1000, '\n');
            choice = -1;
            continue;
        }

        switch (choice)
        {
        case 1:
            payroll.addEmployee();
            break;
        case 2:
            payroll.updateOvertime();
            break;
        case 3:
            payroll.generatePaySlip();
            break;
        case 4:
            payroll.totalSalaryPayout();
            break;
        case 5:
            payroll.highestPaidEmployee();
            break;
        case 6:
            payroll.listEmployees();
            break;
        case 0:
            cout << "  Goodbye!\n";
            break;
        default:
            cout << "  ✖ Invalid option. Try again.\n";
        }
    } while (choice != 0);

    return 0;
}
