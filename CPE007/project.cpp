#include <iostream>
#include <fstream>
#include <string>
#include <ctime>
#include <cstdlib>
#include <sys/stat.h>
using namespace std;

struct Employee {
    string name;
    string position;
    string empCode;
    float hourlyRate;
    float hoursWorked[6];
    bool wasLate;
};

Employee employees[50];
int empCount = 0;

// Function Declarations
void adminDashboard();
void employeeLog(string role);
string getSystemDateTime();
bool isLate(string currentTime);
void ensureFolderExists();

// Main Program
int main() {
    string position;

    ensureFolderExists();

    while (true) {
        cout << "\nEnter position (Admin, Manager, Employee): ";
        cin >> position;
        
        if (position == "Admin" || position == "admin") {
            adminDashboard();
        
        } else if (position == "Manager" || position == "manager" ||
                   position == "Employee" || position == "employee") {
            employeeLog(position);
        } else {
            cout << "Invalid position entered. Try again.\n";
        }
    }

    return 0;
}

// Ensure the 'records' folder exists
void ensureFolderExists() {
    mkdir("records");
}

// Get System Date & Time
string getSystemDateTime() {
    time_t now = time(0);
    char *dt = ctime(&now);
    return string(dt);
}

// Check if employee is late (after 8:00 AM)
bool isLate(string currentTime) {
    string timeStr = currentTime.substr(11, 5); // HH:MM
    int hour = atoi(timeStr.substr(0,2).c_str());
    int minute = atoi(timeStr.substr(3,2).c_str());

    if (hour > 8 || (hour == 8 && minute > 0))
        return true;
    return false;
}

// Admin Dashboard
void adminDashboard() {
    string username, password;
    int choice;

    while (true) {
        cout << "\nUsername: ";
        cin >> username;
        cout << "Password: ";
        cin >> password;

        if (username == "ryotheadmin" && password == "shin123") {
            cout << "\nWelcome to Admin Dashboard!\n";
            break;
        } else {
            cout << "Invalid credentials. Try again.\n";
            main();
        }
    }

    do {
        cout << "\n===== ADMIN MENU =====\n";
        cout << "[1] View Employee Records\n";
        cout << "[2] View Attendance Logs\n";
        cout << "[3] Weekly Salary Report\n";
        cout << "[4] Exit the Admin Dashboard\n";
        cout << "Enter choice: ";
        cin >> choice;

        switch (choice) {
            case 1: {
                cout << "\n--- Employee Records ---\n";
                if (empCount == 0) {
                    cout << "No employee records yet.\n";
                } else {
                    for (int i = 0; i < empCount; i++) {
                        cout << "Name: " << employees[i].name << endl;
                        cout << "Position: " << employees[i].position << endl;
                        cout << "Employee Code: " << employees[i].empCode << endl;
                        cout << "Late Today: " << (employees[i].wasLate ? "Yes" : "No") << endl; //? is_true : is_false
                        cout << "---------------------------\n";
                    }
                }
                break;
            }

            case 2: {
                cout << "\n--- Attendance Logs ---\n";
                ifstream file("records/attendance.txt");
                if (file.is_open()) {
                    string line;
                    while (getline(file, line)) {
                        cout << line << endl;
                    }
                    file.close();
                } else {
                    cout << "No attendance logs found.\n";
                }
                break;
            }

            case 3: {
                cout << "\n--- Weekly Salary Report ---\n";
                if (empCount == 0) {
                    cout << "No employees yet.\n";
                } else {
                    for (int i = 0; i < empCount; i++) {
                        float totalHours = 48; // 8 hrs/day * 6 days
                        float rate = (employees[i].position == "Manager" ? 250 : 150);
                        float salary = totalHours * rate;
                        float deduction = 0.0;

                        if (employees[i].wasLate) {
                            deduction = salary * 0.05;
                            salary -= deduction;
                        }

                        cout << "Name: " << employees[i].name
                             << " | Position: " << employees[i].position
                             << " | Weekly Salary: PHP" << salary
                             << " | Deduction (if late): PHP" << deduction << endl;
                    }
                }
                break;
            }

            case 4:
                cout << "Exiting the dashboard...\n";
                return;

            default:
                cout << "Invalid option. Try again.\n";
        }

    } while (choice != 4);
}

// Employee Log Function
void employeeLog(string role) {
    string name, empCode, confirm;
    int action;
    string dateTime = getSystemDateTime();

    cout << "\nDo you want to:\n[1] LOG IN\n[2] LOG OUT\nEnter choice: ";
    cin >> action;

    cout << "Are you sure? (Yes/No): ";
    cin >> confirm;

    if (confirm == "Yes" || confirm == "yes" || confirm == "Y" || confirm == "y") {
        cin.ignore();
        cout << "Enter your name: ";
        getline(cin, name);
        cout << "Enter your employee code: ";
        getline(cin, empCode);

        bool late = isLate(dateTime);

        // Record in system
        employees[empCount].name = name;
        employees[empCount].position = role;
        employees[empCount].empCode = empCode;
        employees[empCount].wasLate = late;
        empCount++;

        // Log attendance in file
        ofstream file("records/attendance.txt", ios::app);
        if (file.is_open()) {
            file << "Time: [" << dateTime.substr(0, dateTime.size() - 1) << "] | "
                 << "Name: " << name << " | " << " Role: " << role  << " | " << "Code: " << empCode << " | "
                 << (action == 1 ? (late ? "LOGGED IN - LATE\n" : "LOGGED IN - On Time\n")
                                  : "LOGGED OUT\n") << "----------------------------------------------\n";
            file.close();
        } else {
            cout << "Error writing attendance file.\n";
        }
        cout << "\nAttendance Recorded Successfully!" << endl;
        return;
  } 
}
