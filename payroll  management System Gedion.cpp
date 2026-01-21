/**
 * Project: Payroll Management System (Enhanced)
 * Student Level: 1st Year Computer Science
 *
 * ==========================================
 * Functional Requirements:
 * ==========================================
 * 1. Add a new employee with full details.
 * 2. Display all employees in a formatted table.
 * 3. Search employee by ID.
 * 4. Search employee by partial/full name.
 * 5. Update employee details (salary/allowances).
 * 6. Delete employee by ID.
 * 7. Display employee payslip.
 * 8. Export employee payslip to a separate file.
 * 9. Exit the system.
 *
 * ==========================================
 * Non-Functional Requirements:
 * ==========================================
 * 1. Persistent storage using a text file.
 * 2. Input validation for numeric fields.
 * 3. Menu-driven interface (user-friendly).
 * 4. Handles names with spaces and string IDs.
 * 5. Correct formatting of output (money, tables).
 * 6. Efficient storage using dynamic vectors.
 */

#include <iostream>
#include <vector>
#include <fstream>
#include <iomanip>
#include <string>
#include <algorithm> // for transform (case-insensitive search)
#include <limits> // Required for numeric_limits

using namespace std;

// ==========================================
// 1. STRUCTURE
// ==========================================
struct Employee {
    string id;                 // Employee ID (letters & numbers)
    string fullname;           // Employee full name
    double basicSalary=0;        // Base salary
    double houseAllowance=0;     // Housing allowance
    double transportAllowance=0; // Transport allowance
    double grossSalary=0;        // Total salary before deductions
    double taxableIncome=0;      // Salary subject to tax
    double tax=0;                // Tax amount
    double pension=0;            // Pension contribution (7% of basic)
    double netSalary=0;          // Final take-home salary
};

// Vector to store employees dynamically
vector<Employee> employees;

// ==========================================
// 2. CALCULATION FUNCTIONS
// ==========================================
double calculateTax(double income) {
    double tax = 0.0;
    if (income >= 0 && income <= 600) tax = 0;
    else if (income <= 1650) tax = (income * 0.10) - 60;
    else if (income <= 3200) tax = (income * 0.15) - 142.5;
    else if (income <= 5250) tax = (income * 0.20) - 302.5;
    else if (income <= 7800) tax = (income * 0.25) - 565;
    else if (income <= 10900) tax = (income * 0.30) - 955;
    else tax = (income * 0.35) - 1500;
    return tax < 0 ? 0 : tax;
}

// Calculate all salary details
void calculateDetails(Employee& emp) {
    emp.pension = emp.basicSalary * 0.07;
    emp.grossSalary = emp.basicSalary + emp.houseAllowance + emp.transportAllowance;
    emp.taxableIncome = emp.grossSalary - emp.pension;
    emp.tax = calculateTax(emp.taxableIncome);
    emp.netSalary = emp.grossSalary - (emp.pension + emp.tax);
}

// ==========================================
// 3. FILE HANDLING
// ==========================================
void saveToFile() {
    ofstream outFile("data.txt");
    if (!outFile) {
        cout << "Error: Cannot save file!\n";
        return;
    }
    for (const auto& emp : employees) {
        outFile << emp.id << "|"
            << emp.fullname << "|"
            << emp.basicSalary << "|"
            << emp.houseAllowance << "|"
            << emp.transportAllowance << endl;
    }
    outFile.close();
}

void loadFromFile() {
    ifstream inFile("data.txt");
    if (!inFile) return;

    string line;
    while (getline(inFile, line)) {
        Employee emp;
        size_t pos = 0;
        vector<string> parts;
        while ((pos = line.find('|')) != string::npos) {
            parts.push_back(line.substr(0, pos));
            line.erase(0, pos + 1);
        }
        parts.push_back(line);

        if (parts.size() == 5) {
            emp.id = parts[0];
            emp.fullname = parts[1];
            emp.basicSalary = stod(parts[2]);
            emp.houseAllowance = stod(parts[3]);
            emp.transportAllowance = stod(parts[4]);
            calculateDetails(emp);
            employees.push_back(emp);
        }
    }
    inFile.close();
}

// ==========================================
// 4. EMPLOYEE MANAGEMENT FUNCTIONS
// ==========================================
void addEmployee() {
    Employee emp;
    cout << "\n--- Enter Employee Details ---\n";
    cout << "ID (letters & numbers): ";
    getline(cin >> ws, emp.id);
    cout << "Full Name: ";
    getline(cin >> ws, emp.fullname);
    cout << "Basic Salary: ";
    cin >> emp.basicSalary;
    cout << "House Allowance: ";
    cin >> emp.houseAllowance;
    cout << "Transport Allowance: ";
    cin >> emp.transportAllowance;

    calculateDetails(emp);
    employees.push_back(emp);
    cout << "Employee Added Successfully!\n";
    saveToFile();
}

void displayAll() {
    if (employees.empty()) {
        cout << "No records found.\n";
        return;
    }

    cout << "\n==================== ALL EMPLOYEES ====================\n";
    cout << left << setw(10) << "ID"
        << setw(25) << "Full Name"
        << setw(12) << "Basic"
        << setw(12) << "Gross"
        << setw(12) << "Tax"
        << setw(12) << "Net Pay" << endl;
    cout << "-----------------------------------------------------------------\n";
    cout << fixed << setprecision(2);

    for (const auto& emp : employees) {
        cout << left
            << setw(10) << emp.id
            << setw(25) << emp.fullname
            << setw(12) << emp.basicSalary
            << setw(12) << emp.grossSalary
            << setw(12) << emp.tax
            << setw(12) << emp.netSalary
            << endl;
    }
    cout << "=================================================================\n";
}

// Search by ID
void searchEmployeeByID() {
    string searchId;
    cout << "Enter ID to search: ";
    getline(cin >> ws, searchId);

    bool found = false;
    for (const auto& emp : employees) {
        if (emp.id == searchId) {
            found = true;
            cout << "\n--- PAYSLIP FOUND ---\n";
            cout << "Full Name: " << emp.fullname << endl;
            cout << "Basic Salary: " << emp.basicSalary << endl;
            cout << "Pension (7%): " << emp.pension << endl;
            cout << "Tax: " << emp.tax << endl;
            cout << "Net Salary: " << emp.netSalary << endl;
            break;
        }
    }
    if (!found) cout << "Employee with ID " << searchId << " not found.\n";
}

// Partial search by full name
void searchEmployeeByName() {
    string searchName;
    cout << "Enter full/partial name to search: ";
    getline(cin >> ws, searchName);

    // Convert search string to lowercase for case-insensitive search
    transform(searchName.begin(), searchName.end(), searchName.begin(), ::tolower);

    bool found = false;
    for (const auto& emp : employees) {
        string nameLower = emp.fullname;
        transform(nameLower.begin(), nameLower.end(), nameLower.begin(), ::tolower);

        if (nameLower.find(searchName) != string::npos) {
            found = true;
            cout << "\nID: " << emp.id
                << ", Name: " << emp.fullname
                << ", Net Salary: " << emp.netSalary << endl;
        }
    }
    if (!found) cout << "No employees matching \"" << searchName << "\" found.\n";
}

// Update employee
void updateEmployee() {
    string searchId;
    cout << "Enter ID to update: ";
    getline(cin >> ws, searchId);

    for (auto& emp : employees) {
        if (emp.id == searchId) {
            cout << "Updating employee: " << emp.fullname << endl;
            cout << "New Basic Salary: ";
            cin >> emp.basicSalary;
            cout << "New House Allowance: ";
            cin >> emp.houseAllowance;
            cout << "New Transport Allowance: ";
            cin >> emp.transportAllowance;
            calculateDetails(emp);
            cout << "Employee updated successfully.\n";
            saveToFile();
            return;
        }
    }
    cout << "Employee with ID " << searchId << " not found.\n";
}

// Delete employee
void deleteEmployee() {
    string searchId;
    cout << "Enter ID to delete: ";
    getline(cin >> ws, searchId);

    for (size_t i = 0; i < employees.size(); i++) {
        if (employees[i].id == searchId) {
            employees.erase(employees.begin() + i);
            cout << "Employee deleted successfully.\n";
            saveToFile();
            return;
        }
    }
    cout << "Employee with ID " << searchId << " not found.\n";
}

// Display payslip
void displayPayslip() {
    string searchId;
    cout << "Enter ID to view payslip: ";
    getline(cin >> ws, searchId);

    for (const auto& emp : employees) {
        if (emp.id == searchId) {
            cout << "\n======= PAYSLIP =======\n";
            cout << "ID: " << emp.id << endl;
            cout << "Full Name: " << emp.fullname << endl;
            cout << "Basic Salary: " << emp.basicSalary << endl;
            cout << "House Allowance: " << emp.houseAllowance << endl;
            cout << "Transport Allowance: " << emp.transportAllowance << endl;
            cout << "Gross Salary: " << emp.grossSalary << endl;
            cout << "Pension (7%): " << emp.pension << endl;
            cout << "Tax: " << emp.tax << endl;
            cout << "Net Salary: " << emp.netSalary << endl;
            cout << "======================\n";
            return;
        }
    }
    cout << "Employee with ID " << searchId << " not found.\n";
}

// Export payslip to file
void exportPayslip() {
    string searchId;
    cout << "Enter ID to export payslip: ";
    getline(cin >> ws, searchId);

    for (const auto& emp : employees) {
        if (emp.id == searchId) {
            string filename = emp.id + "_payslip.txt";
            ofstream outFile(filename);
            if (!outFile) {
                cout << "Error: Cannot create file.\n";
                return;
            }
            outFile << "======= PAYSLIP =======\n";
            outFile << "ID: " << emp.id << endl;
            outFile << "Full Name: " << emp.fullname << endl;
            outFile << "Basic Salary: " << emp.basicSalary << endl;
            outFile << "House Allowance: " << emp.houseAllowance << endl;
            outFile << "Transport Allowance: " << emp.transportAllowance << endl;
            outFile << "Gross Salary: " << emp.grossSalary << endl;
            outFile << "Pension (7%): " << emp.pension << endl;
            outFile << "Tax: " << emp.tax << endl;
            outFile << "Net Salary: " << emp.netSalary << endl;
            outFile << "======================\n";
            outFile.close();
            cout << "Payslip exported to file: " << filename << endl;
            return;
        }
    }
    cout << "Employee with ID " << searchId << " not found.\n";
}

// ==========================================
// 5. LOGIN MANAGEMENT (NEW SECTION)
// ==========================================

const string ADMIN_USER = "admin";
const string ADMIN_PASS = "password123"; // Use a simple default password for this demo

// Function to handle numeric input validation for the login attempts counter
int getValidNumericInput() {
    int value;
    while (!(cin >> value)) {
        cout << "Invalid input! Please enter only a number: ";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
    // Consume the rest of the line after valid number input
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    return value;
}


bool adminLogin() {
    string username, password;
    int attempts = 0;
    const int MAX_ATTEMPTS = 3;

    // --- ADDED: The Welcome Banner ---
    cout << "\n=========================================\n";
    cout << "       PAYROLL MANAGEMENT SYSTEM         \n";
    cout << "=========================================\n";

    while (attempts < MAX_ATTEMPTS) {
        cout << "\n--- Administrator Login ---\n";
        cout << "Username: ";
        // Use getline to ensure we capture the whole input cleanly
        getline(cin, username);
        cout << "Password: ";
        getline(cin, password);

        if (username == ADMIN_USER && password == ADMIN_PASS) {
            cout << "\nLogin successful! Welcome, Administrator.\n";
            return true;
        }
        else {
            attempts++;
            cout << "\nInvalid username or password. "
                << (MAX_ATTEMPTS - attempts) << " attempts remaining.\n";
        }
    }

    cout << "\nToo many failed login attempts. Exiting system.\n";
    return false; // Login failed after max attempts
}



// ==========================================
// 5. MAIN FUNCTION
// You need a main() function to run the program. 
// This is where we call the new adminLogin() function. 
// If the login is successful, the menu system proceeds.
// ==========================================
int main() 

{
    loadFromFile();// Load data on startup
    // Check if the administrator can log in
    if (adminLogin()) {
        int choice;
        // The menu do-while loop from your original prompt goes here


        do {
            cout << "\n======= PAYROLL MANAGEMENT SYSTEM =======\n";
            cout << "1. Add Employee\n";
            cout << "2. Display All Employees\n";
            cout << "3. Search Employee by ID\n";
            cout << "4. Search Employee by Name\n";
            cout << "5. Update Employee Details\n";
            cout << "6. Delete Employee\n";
            cout << "7. Display Employee Payslip\n";
            cout << "8. Export Employee Payslip to File\n";
            cout << "9. Exit\n";
            cout << "Enter your choice: ";
            //cin >> choice;  // if we use this line, invalid input like "hello" will cause infinite loop
             // --- Start of Input Validation Logic ---

          // Keep asking until a valid integer in the range 1-9 is entered
            while (!(cin >> choice) || choice < 1 || choice > 9) {

                // Case 1: Input failure (e.g., user entered text like "hello")
                if (cin.fail()) {
                    cin.clear(); // Clear the error flags
                    cin.ignore(numeric_limits<streamsize>::max(), '\n'); // Discard bad input
                    cout << "Invalid input type! Please enter only a number.\n";
                }
                // Case 2: Input was a number, but outside the valid range (e.g., 0 or 100)
                else {
                    cout << "Invalid choice! Please enter a number between 1 and 9.\n";
                }

                cout << "Enter your choice (1-9): ";
            }
            // --- End of Input Validation Logic ---

            switch (choice) {
            case 1: addEmployee(); break;
            case 2: displayAll(); break;
            case 3: searchEmployeeByID(); break;
            case 4: searchEmployeeByName(); break;
            case 5: updateEmployee(); break;
            case 6: deleteEmployee(); break;
            case 7: displayPayslip(); break;
            case 8: exportPayslip(); break;
            case 9: cout << "Exiting system. Goodbye!\n"; break;
                //default: cout << "Invalid choice! Try again.\n"; break;
            default: /* Should be unreachable now due to the while loop */ break;
            }
        } while (choice != 9);

    }
    // This line runs if the login failed after 3 attempts, or after exiting menu.
    cout << "Program terminated.\n";

    return 0;
}
