// Office Asset Allocation Register
#include <exception>
#include <fstream>
#include <iomanip>
#include <iostream>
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