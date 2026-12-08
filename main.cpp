#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <string>
#include <ctime>
#include <iomanip>
#include <limits>

using namespace std;

// One bus pass record
struct Pass {
    int passId;
    string holderName;
    string category;       // Student, Senior, General
    string startDate;      // YYYY-MM-DD
    int validityMonths;
    double fare;
};

// Simple registry that manages bus passes
class PassOffice {
private:
    vector<Pass> passes;
    const string fileName = "passes.txt";

    // Convert YYYY-MM-DD into a time value
    time_t dateToTime(const string& date) const {
        tm value = {};
        istringstream input(date);
        input >> get_time(&value, "%Y-%m-%d");
        if (input.fail()) return 0;
        value.tm_hour = 12;
        return mktime(&value);
    }

    // Add months to a date (simple calendar-month calculation)
    string addMonths(string date, int months) const {
        tm value = {};
        istringstream input(date);
        input >> get_time(&value, "%Y-%m-%d");
        if (input.fail()) return date;

        value.tm_mon += months;
        value.tm_mday = 1;
        mktime(&value); // normalize month/year
        int year = value.tm_year + 1900;
        int month = value.tm_mon + 1;

        // Keep the same day where possible; cap at 28 for safe, simple handling.
        int day = 28;
        ostringstream result;
        result << setfill('0') << setw(4) << year << "-"
               << setw(2) << month << "-" << setw(2) << day;
        return result.str();
    }

    double fareForCategory(const string& category) const {
        if (category == "Student") return 300.0;
        if (category == "Senior") return 400.0;
        return 600.0; // General
    }

public:
    // Function overloading: issue by name/category or by an existing pass record
    void issuePass(const string& name, const string& category, const string& startDate) {
        Pass p;
        p.passId = nextId();
        p.holderName = name;
        p.category = category;
        p.startDate = startDate;
        p.validityMonths = 1;
        p.fare = fareForCategory(category);
        passes.push_back(p);
        cout << "\nPass issued successfully! Pass ID: " << p.passId << "\n";
        saveToFile();
    }

    void issuePass(const Pass& p) {
        passes.push_back(p);
        cout << "\nPass record added.\n";
        saveToFile();
    }

    int nextId() const {
        int largest = 1000;
        for (const Pass& p : passes) if (p.passId > largest) largest = p.passId;
        return largest + 1;
    }

    void renewPass(int id, int months) {
        for (Pass& p : passes) {
            if (p.passId == id) {
                p.validityMonths += months;
                p.fare = fareForCategory(p.category) * months;
                cout << "\nPass renewed for " << months << " month(s). New total validity: "
                     << p.validityMonths << " month(s).\n";
                saveToFile();
                return;
            }
        }
        cout << "\nPass ID not found.\n";
    }

    void showPasses() const {
        if (passes.empty()) {
            cout << "\nNo bus passes found. Issue a pass first.\n";
            return;
        }
        cout << "\n--------------- BUS PASS REGISTRY ---------------\n";
        cout << left << setw(8) << "ID" << setw(22) << "Holder"
             << setw(12) << "Category" << setw(14) << "Start Date"
             << setw(10) << "Months" << "Fare (Rs.)\n";
        cout << "------------------------------------------------\n";
        for (const Pass& p : passes) {
            cout << left << setw(8) << p.passId << setw(22) << p.holderName
                 << setw(12) << p.category << setw(14) << p.startDate
                 << setw(10) << p.validityMonths << fixed << setprecision(2)
                 << p.fare << "\n";
        }
    }

    void showExpiringSoon() const {
        time_t now = time(nullptr);
        const double thirtyDays = 30.0 * 24 * 60 * 60;
        bool found = false;
        cout << "\n--- Passes expiring within the next 30 days ---\n";
        for (const Pass& p : passes) {
            time_t start = dateToTime(p.startDate);
            if (start == 0) continue;
            time_t expiry = dateToTime(addMonths(p.startDate, p.validityMonths));
            double daysLeft = difftime(expiry, now) / (24 * 60 * 60);
            if (daysLeft >= 0 && daysLeft <= 30) {
                cout << "ID: " << p.passId << " | " << p.holderName
                     << " | Category: " << p.category
                     << " | Expiry: " << addMonths(p.startDate, p.validityMonths)
                     << " | Days left (approx.): " << static_cast<int>(daysLeft) << "\n";
                found = true;
            }
        }
        if (!found) cout << "No passes are expiring soon.\n";
    }

    void saveToFile() const {
        ofstream file(fileName);
        for (const Pass& p : passes) {
            file << p.passId << "|" << p.holderName << "|" << p.category << "|"
                 << p.startDate << "|" << p.validityMonths << "|" << p.fare << "\n";
        }
    }

    void loadFromFile() {
        ifstream file(fileName);
        if (!file) return;
        passes.clear();
        string line;
        while (getline(file, line)) {
            istringstream row(line);
            string part;
            Pass p;
            try {
                getline(row, part, '|'); p.passId = stoi(part);
                getline(row, p.holderName, '|');
                getline(row, p.category, '|');
                getline(row, p.startDate, '|');
                getline(row, part, '|'); p.validityMonths = stoi(part);
                getline(row, part, '|'); p.fare = stod(part);
                passes.push_back(p);
            } catch (...) {
                // Ignore a damaged line and continue loading other records.
            }
        }
    }
};

string chooseCategory() {
    cout << "Category (1. Student  2. Senior  3. General): ";
    int choice;
    cin >> choice;
    if (choice == 1) return "Student";
    if (choice == 2) return "Senior";
    return "General";
}

int main() {
    PassOffice office;
    office.loadFromFile(); // Load saved records when program starts

    int choice;
    do {
        cout << "\n====================================\n";
        cout << "      BUS PASS RENEWAL REGISTRY\n";
        cout << "====================================\n";
        cout << "1. Issue new bus pass\n";
        cout << "2. Renew an existing pass\n";
        cout << "3. Display all passes\n";
        cout << "4. Show passes expiring in 30 days\n";
        cout << "5. Save records\n";
        cout << "0. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        if (choice == 1) {
            Pass p;
            cout << "Holder name (one word): ";
            cin >> p.holderName;
            p.category = chooseCategory();
            cout << "Start date (YYYY-MM-DD, e.g. 2026-12-08): ";
            cin >> p.startDate;
            office.issuePass(p.holderName, p.category, p.startDate);
        } else if (choice == 2) {
            int id, months;
            cout << "Enter Pass ID: ";
            cin >> id;
            cout << "Renew for how many months? ";
            cin >> months;
            if (months > 0) office.renewPass(id, months);
            else cout << "Please enter a positive number of months.\n";
        } else if (choice == 3) {
            office.showPasses();
        } else if (choice == 4) {
            office.showExpiringSoon();
        } else if (choice == 5) {
            office.saveToFile();
            cout << "Records saved.\n";
        } else if (choice != 0) {
            cout << "Invalid choice. Please try again.\n";
        }
    } while (choice != 0);

    office.saveToFile();
    cout << "Thank you! Records saved. Goodbye.\n";
    return 0;
}
