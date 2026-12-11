// Office Asset Allocation Register
#include <exception>
#include <array>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <map>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

using namespace std;

class Asset {
private:
    static int nextAssetNumber;
    string tag;
    string name;
    string category;
    bool issued;

public:
    Asset() : tag(""), name(""), category(""), issued(false) {}

    Asset(const string& assetName, const string& assetCategory)
        : tag("AST-" + to_string(nextAssetNumber++)),
          name(assetName),
          category(assetCategory),
          issued(false) {}

    static int getNextAssetNumber() {
        return nextAssetNumber;
    }

    string getTag() const { return tag; }
    string getName() const { return name; }
    string getCategory() const { return category; }
    bool isIssued() const { return issued; }
    void setIssued(bool status) { issued = status; }
};

int Asset::nextAssetNumber = 1001;

class Employee {
private:
    int id;
    string name;
    string department;

public:
    Employee() : id(0), name(""), department("") {}

    Employee(int employeeId, const string& employeeName, const string& employeeDepartment)
        : id(employeeId), name(employeeName), department(employeeDepartment) {}

    int getId() const { return id; }
    string getName() const { return name; }
    string getDepartment() const { return department; }
};

class AssetRegister {
private:
    static const int MAX_EMPLOYEES = 50;
    array<Employee, MAX_EMPLOYEES> employees;
    int employeeCount;
    vector<Asset> assets;
    string logFile;

public:
    explicit AssetRegister(const string& fileName)
        : employeeCount(0), logFile(fileName) {}

    void addAsset(const string& name, const string& category) {
        assets.push_back(Asset(name, category));
        cout << "Created asset: " << assets.back().getTag()
             << " (" << name << ")" << endl;
    }

    void addEmployee(int id, const string& name, const string& department) {
        if (employeeCount >= MAX_EMPLOYEES) {
            throw runtime_error("Employee capacity reached.");
        }
        employees[employeeCount++] = Employee(id, name, department);
        cout << "Added employee: " << name << " (ID " << id << ")" << endl;
    }

    Employee* findEmployee(int id) {
        for (int i = 0; i < employeeCount; ++i) {
            if (employees[i].getId() == id) {
                return &employees[i];
            }
        }
        return nullptr;
    }

    Asset* findAsset(const string& tag) {
        for (size_t i = 0; i < assets.size(); ++i) {
            if (assets[i].getTag() == tag) {
                return &assets[i];
            }
        }
        return nullptr;
    }

    void allocateAsset(const string& tag, int employeeId) {
        Asset* asset = findAsset(tag);
        if (asset == nullptr) {
            throw runtime_error("Asset not found: " + tag);
        }
        if (asset->isIssued()) {
            throw runtime_error("Asset " + tag + " is already issued.");
        }
        Employee* employee = findEmployee(employeeId);
        if (employee == nullptr) {
            throw runtime_error("Employee not found: " + to_string(employeeId));
        }

        asset->setIssued(true);
        appendLog("ALLOCATION|" + tag + "|" + to_string(employeeId) +
                  "|" + employee->getName());
        cout << "Allocated " << tag << " to " << employee->getName() << endl;
    }

    void returnAsset(const string& tag) {
        Asset* asset = findAsset(tag);
        if (asset == nullptr) {
            throw runtime_error("Asset not found: " + tag);
        }
        if (!asset->isIssued()) {
            throw runtime_error("Asset " + tag + " is not currently issued.");
        }

        asset->setIssued(false);
        appendLog("RETURN|" + tag);
        cout << "Returned " << tag << endl;
    }

    void printAssets() const {
        cout << "\nRegistered assets:\n";
        cout << left << setw(12) << "Tag" << setw(24) << "Name"
             << setw(16) << "Category" << "Status" << endl;
        for (const Asset& asset : assets) {
            cout << left << setw(12) << asset.getTag()
                 << setw(24) << asset.getName()
                 << setw(16) << asset.getCategory()
                 << (asset.isIssued() ? "Issued" : "Available") << endl;
        }
    }

    void printAssetsPerEmployee() const {
        map<string, string> assignedAssets;

        ifstream input(logFile);
        if (!input) {
            cout << "\nNo allocation records found.\n";
            return;
        }

        string line;
        while (getline(input, line)) {
            vector<string> fields = split(line, '|');
            if (fields.size() >= 2 && fields[0] == "ALLOCATION") {
                assignedAssets[fields[1]] = fields[2] + "|" + fields[3];
            } else if (fields.size() >= 2 && fields[0] == "RETURN") {
                assignedAssets.erase(fields[1]);
            }
        }

        cout << "\nAssets currently per employee:\n";
        bool found = false;
        for (int i = 0; i < employeeCount; ++i) {
            string employeeId = to_string(employees[i].getId());
            vector<string> employeeAssets;
            for (const auto& entry : assignedAssets) {
                size_t separator = entry.second.find('|');
                if (separator != string::npos &&
                    entry.second.substr(0, separator) == employeeId) {
                    employeeAssets.push_back(entry.first);
                }
            }

            if (!employeeAssets.empty()) {
                found = true;
                cout << employees[i].getName() << " (ID " << employeeId << "): ";
                for (size_t i = 0; i < employeeAssets.size(); ++i) {
                    if (i > 0) cout << ", ";
                    cout << employeeAssets[i];
                }
                cout << endl;
            }
        }

        if (!found) {
            cout << "No assets are currently allocated.\n";
        }
    }

private:
    void appendLog(const string& record) const {
        ofstream output(logFile, ios::app);
        if (!output) {
            throw runtime_error("Could not open " + logFile + " for writing.");
        }
        output << record << endl;
    }

    static vector<string> split(const string& text, char delimiter) {
        vector<string> parts;
        stringstream stream(text);
        string part;
        while (getline(stream, part, delimiter)) {
            parts.push_back(part);
        }
        return parts;
    }
};

void printMenu() {
    cout << "\n========================================\n";
    cout << "  Office Asset Allocation Register\n";
    cout << "========================================\n";
    cout << "1. Add asset\n";
    cout << "2. Add employee\n";
    cout << "3. Allocate asset\n";
    cout << "4. Return asset\n";
    cout << "5. Print all assets\n";
    cout << "6. Print assets per employee\n";
    cout << "7. Exit\n";
    cout << "Choose an option: ";
}

int main() {
    AssetRegister registerLog("assets.txt");

    // A small demonstration data set.
    try {
        registerLog.addEmployee(101, "Aarav Sharma", "Corporate Services");
        registerLog.addEmployee(102, "Meera Patel", "Finance");
        registerLog.addAsset("Dell Laptop", "Laptop");
        registerLog.addAsset("HP Monitor", "Monitor");
    } catch (const exception& error) {
        cerr << "Initialization error: " << error.what() << endl;
    }

    int choice;
    do {
        printMenu();
        if (!(cin >> choice)) {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "Invalid menu choice.\n";
            continue;
        }

        try {
            if (choice == 1) {
                cin.ignore();
                string name, category;
                cout << "Asset name: ";
                getline(cin, name);
                cout << "Category: ";
                getline(cin, category);
                registerLog.addAsset(name, category);
            } else if (choice == 2) {
                cin.ignore();
                int id;
                string name, department;
                cout << "Employee ID: ";
                cin >> id;
                cin.ignore();
                cout << "Employee name: ";
                getline(cin, name);
                cout << "Department: ";
                getline(cin, department);
                registerLog.addEmployee(id, name, department);
            } else if (choice == 3) {
                cin.ignore();
                string tag;
                int employeeId;
                cout << "Asset tag: ";
                getline(cin, tag);
                cout << "Employee ID: ";
                cin >> employeeId;
                registerLog.allocateAsset(tag, employeeId);
            } else if (choice == 4) {
                cin.ignore();
                string tag;
                cout << "Asset tag: ";
                getline(cin, tag);
                registerLog.returnAsset(tag);
            } else if (choice == 5) {
                registerLog.printAssets();
            } else if (choice == 6) {
                registerLog.printAssetsPerEmployee();
            } else if (choice != 7) {
                cout << "Please choose an option from 1 to 7.\n";
            }
        } catch (const exception& error) {
            cerr << "Error: " << error.what() << endl;
        }
    } while (choice != 7);

    cout << "Exiting Office Asset Allocation Register.\n";
    return 0;
}