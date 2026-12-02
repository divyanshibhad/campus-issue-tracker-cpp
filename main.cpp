
#include <iostream>
#include <vector>
#include <fstream>
#include <string>
#include <limits>
using namespace std;

class Complaint {
public:
    int id;
    string studentName;
    string title;
    string category;
    string description;
    string status;
    string priority;

    void display() {
        cout << "\n----------------------------------\n";
        cout << "Complaint ID : " << id << endl;
        cout << "Student      : " << studentName << endl;
        cout << "Title        : " << title << endl;
        cout << "Category     : " << category << endl;
        cout << "Description  : " << description << endl;
        cout << "Priority     : " << priority << endl;
        cout << "Status       : " << status << endl;
        cout << "----------------------------------\n";
    }
};

class CampusIssueTracker {
private:
    vector<Complaint> complaints;
    int nextID = 1001;
    const string filename = "complaints.txt";

    void saveToFile() {
        ofstream file(filename);

        for (const auto& c : complaints) {
            file << c.id << '\n'
                 << c.studentName << '\n'
                 << c.title << '\n'
                 << c.category << '\n'
                 << c.description << '\n'
                 << c.status << '\n'
                 << c.priority << '\n';
        }

        file.close();
    }

    void loadFromFile() {
        ifstream file(filename);

        if (!file.is_open()) return;

        Complaint c;

        while (file >> c.id) {
            file.ignore(numeric_limits<streamsize>::max(), '\n');

            getline(file, c.studentName);
            getline(file, c.title);
            getline(file, c.category);
            getline(file, c.description);
            getline(file, c.status);
            getline(file, c.priority);

            complaints.push_back(c);

            if (c.id >= nextID)
                nextID = c.id + 1;
        }

        file.close();
    }

public:
    CampusIssueTracker() {
        loadFromFile();
    }

    // Student: Submit complaint
    void submitComplaint() {
        Complaint c;

        c.id = nextID++;

        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        cout << "\nEnter Student Name: ";
        getline(cin, c.studentName);

        cout << "Enter Issue Title: ";
        getline(cin, c.title);

        cout << "\nSelect Category:\n";
        cout << "1. Electricity\n";
        cout << "2. Water Supply\n";
        cout << "3. Cleanliness\n";
        cout << "4. Classroom\n";
        cout << "5. Library\n";
        cout << "6. Internet\n";
        cout << "7. Other\n";

        int choice;
        cout << "Enter choice: ";
        cin >> choice;

        switch (choice) {
            case 1: c.category = "Electricity"; break;
            case 2: c.category = "Water Supply"; break;
            case 3: c.category = "Cleanliness"; break;
            case 4: c.category = "Classroom"; break;
            case 5: c.category = "Library"; break;
            case 6: c.category = "Internet"; break;
            default: c.category = "Other";
        }

        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        cout << "Describe the issue: ";
        getline(cin, c.description);

        c.status = "Pending";
        c.priority = "Medium";

        complaints.push_back(c);
        saveToFile();

        cout << "\nComplaint submitted successfully!";
        cout << "\nYour Complaint ID is: " << c.id << endl;
    }

    // Student: View all complaints
    void viewComplaints() {
        if (complaints.empty()) {
            cout << "\nNo complaints found.\n";
            return;
        }

        for (auto &c : complaints)
            c.display();
    }

    // Student: Track complaint
    void trackComplaint() {
        int id;
        cout << "\nEnter Complaint ID: ";
        cin >> id;

        for (auto &c : complaints) {
            if (c.id == id) {
                c.display();
                return;
            }
        }

        cout << "\nComplaint not found!\n";
    }

    // Admin: Update complaint
    void updateComplaint() {
        int id;
        cout << "\nEnter Complaint ID to update: ";
        cin >> id;

        for (auto &c : complaints) {
            if (c.id == id) {
                int choice;

                cout << "\n1. Update Priority\n";
                cout << "2. Update Status\n";
                cout << "Enter choice: ";
                cin >> choice;

                if (choice == 1) {
                    int p;
                    cout << "\n1. Low\n2. Medium\n3. High\n";
                    cout << "Select Priority: ";
                    cin >> p;

                    if (p == 1) c.priority = "Low";
                    else if (p == 2) c.priority = "Medium";
                    else if (p == 3) c.priority = "High";
                    else {
                        cout << "Invalid priority!\n";
                        return;
                    }
                }
                else if (choice == 2) {
                    int s;
                    cout << "\n1. Pending\n";
                    cout << "2. In Progress\n";
                    cout << "3. Resolved\n";
                    cout << "Select Status: ";
                    cin >> s;

                    if (s == 1) c.status = "Pending";
                    else if (s == 2) c.status = "In Progress";
                    else if (s == 3) c.status = "Resolved";
                    else {
                        cout << "Invalid status!\n";
                        return;
                    }
                }
                else {
                    cout << "Invalid choice!\n";
                    return;
                }

                saveToFile();
                cout << "\nComplaint updated successfully!\n";
                return;
            }
        }

        cout << "\nComplaint not found!\n";
    }

    // Main menu
    void run() {
        int choice;

        do {
            cout << "\n====================================\n";
            cout << "       CAMPUS ISSUE TRACKER\n";
            cout << "====================================\n";
            cout << "1. Submit Complaint (Student)\n";
            cout << "2. View All Complaints\n";
            cout << "3. Track Complaint by ID\n";
            cout << "4. Admin - Update Complaint\n";
            cout << "5. Admin - View Complaints\n";
            cout << "0. Exit\n";

            cout << "\nEnter your choice: ";
            cin >> choice;

            switch (choice) {
                case 1:
                    submitComplaint();
                    break;

                case 2:
                    viewComplaints();
                    break;

                case 3:
                    trackComplaint();
                    break;

                case 4:
                    updateComplaint();
                    break;

                case 5:
                    viewComplaints();
                    break;

                case 0:
                    cout << "\nThank you for using Campus Issue Tracker!\n";
                    break;

                default:
                    cout << "\nInvalid choice! Try again.\n";
            }

        } while (choice != 0);
    }
};

int main() {
    CampusIssueTracker app;
    app.run();

    return 0;
}
