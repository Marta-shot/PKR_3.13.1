#include <iostream>
#include <string>
#include <vector>
#include <list>
#include <fstream>
#include <limits>

using namespace std;

struct Student {
    string lastName;
    int grades[3];
};

struct OpenHashTable {
    int tableSize;
    vector<list<Student>> buckets;

    OpenHashTable(int size = 10) {
        tableSize = size;
        buckets.resize(size);
    }
};

int getValidInt(const string& prompt, int minVal, int maxVal) {
    int value;
    while (true) {
        cout << prompt;
        if (cin >> value && value >= minVal && value <= maxVal) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return value;
        }
        cout << "Error! Enter an integer from " << minVal << " to " << maxVal << ".\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

string getValidString(const string& prompt) {
    string value;
    while (true) {
        cout << prompt;
        getline(cin, value);
        if (!value.empty()) {
            return value;
        }
        cout << "String cannot be empty. Try again.\n";
    }
}

int calculateHash(const string& key, int tableSize) {
    unsigned int hash = 0;
    for (char c : key) {
        hash = (hash * 31) + c;
    }
    return hash % tableSize;
}

bool findStudent(const OpenHashTable& ht, const string& lastName, Student& outStudent) {
    int index = calculateHash(lastName, ht.tableSize);
    for (const auto& student : ht.buckets[index]) {
        if (student.lastName == lastName) {
            outStudent = student;
            return true;
        }
    }
    return false;
}

bool addStudent(OpenHashTable& ht, const Student& newStudent) {
    Student temp;
    if (findStudent(ht, newStudent.lastName, temp)) {
        return false;
    }

    int index = calculateHash(newStudent.lastName, ht.tableSize);
    ht.buckets[index].push_back(newStudent);
    return true;
}

bool removeStudent(OpenHashTable& ht, const string& lastName) {
    int index = calculateHash(lastName, ht.tableSize);
    auto& chain = ht.buckets[index];

    for (auto it = chain.begin(); it != chain.end(); ++it) {
        if (it->lastName == lastName) {
            chain.erase(it);
            return true;
        }
    }
    return false;
}

bool editStudent(OpenHashTable& ht, const string& lastName, const int newGrades[3]) {
    int index = calculateHash(lastName, ht.tableSize);
    for (auto& student : ht.buckets[index]) {
        if (student.lastName == lastName) {
            for (int i = 0; i < 3; ++i) {
                student.grades[i] = newGrades[i];
            }
            return true;
        }
    }
    return false;
}

bool saveToFile(const OpenHashTable& ht, const string& filename) {
    ofstream outFile(filename);
    if (!outFile.is_open()) return false;

    for (const auto& chain : ht.buckets) {
        for (const auto& student : chain) {
            outFile << student.lastName << " "
                << student.grades[0] << " "
                << student.grades[1] << " "
                << student.grades[2] << "\n";
        }
    }
    outFile.close();
    return true;
}

bool loadFromFile(OpenHashTable& ht, const string& filename) {
    ifstream inFile(filename);
    if (!inFile.is_open()) return false;

    for (auto& chain : ht.buckets) {
        chain.clear();
    }

    Student temp;
    while (inFile >> temp.lastName >> temp.grades[0] >> temp.grades[1] >> temp.grades[2]) {
        addStudent(ht, temp);
    }

    inFile.close();
    return true;
}

void printStudent(const Student& s) {
    cout << "Last Name: " << s.lastName
        << " | Grades: " << s.grades[0] << ", " << s.grades[1] << ", " << s.grades[2] << "\n";
}

void printAll(const OpenHashTable& ht) {
    bool isEmpty = true;
    for (int i = 0; i < ht.tableSize; ++i) {
        if (!ht.buckets[i].empty()) {
            cout << "Bucket [" << i << "]:\n";
            for (const auto& student : ht.buckets[i]) {
                cout << "  - ";
                printStudent(student);
                isEmpty = false;
            }
        }
    }
    if (isEmpty) {
        cout << "Table is empty.\n";
    }
}

void displayMenu() {
    cout << "\n=== STUDENT GROUP MENU ===\n";
    cout << "1. Add student\n";
    cout << "2. Remove student\n";
    cout << "3. Edit student grades\n";
    cout << "4. Find student\n";
    cout << "5. View all\n";
    cout << "6. Save to file\n";
    cout << "7. Load from file\n";
    cout << "0. Exit\n";
}

void runProgram(OpenHashTable& ht) {
    int choice;
    do {
        displayMenu();
        choice = getValidInt("Choose an action: ", 0, 7);
        cout << "---------------------------------\n";

        if (choice == 1) {
            Student s;
            s.lastName = getValidString("Enter last name: ");
            s.grades[0] = getValidInt("Grade 1 (0-100): ", 0, 100);
            s.grades[1] = getValidInt("Grade 2 (0-100): ", 0, 100);
            s.grades[2] = getValidInt("Grade 3 (0-100): ", 0, 100);

            if (addStudent(ht, s)) cout << "Student added successfully!\n";
            else cout << "Error: Student with this last name already exists!\n";
        }
        else if (choice == 2) {
            string name = getValidString("Enter last name to remove: ");
            if (removeStudent(ht, name)) cout << "Student removed.\n";
            else cout << "Error: Student not found.\n";
        }
        else if (choice == 3) {
            string name = getValidString("Enter last name to edit: ");
            Student temp;
            if (findStudent(ht, name, temp)) {
                int newGrades[3];
                newGrades[0] = getValidInt("New Grade 1 (0-100): ", 0, 100);
                newGrades[1] = getValidInt("New Grade 2 (0-100): ", 0, 100);
                newGrades[2] = getValidInt("New Grade 3 (0-100): ", 0, 100);

                editStudent(ht, name, newGrades);
                cout << "Grades updated successfully.\n";
            }
            else {
                cout << "Error: Student not found.\n";
            }
        }
        else if (choice == 4) {
            string name = getValidString("Enter last name to find: ");
            Student temp;
            if (findStudent(ht, name, temp)) {
                cout << "Student found:\n";
                printStudent(temp);
            }
            else {
                cout << "Student not found.\n";
            }
        }
        else if (choice == 5) {
            printAll(ht);
        }
        else if (choice == 6) {
            string filename = getValidString("Enter filename to save (e.g., data.txt): ");
            if (saveToFile(ht, filename)) cout << "Data saved successfully.\n";
            else cout << "Error creating file.\n";
        }
        else if (choice == 7) {
            string filename = getValidString("Enter filename to load: ");
            if (loadFromFile(ht, filename)) cout << "Data loaded successfully.\n";
            else cout << "Error reading file (it might not exist).\n";
        }

    } while (choice != 0);
    cout << "Exiting program...\n";
}

int main() {
    OpenHashTable myTable(20);
    runProgram(myTable);
    return 0;
}