
#include <iostream>
#include <vector>
#include <fstream>
#include <iomanip>
#include <string>
#include <sstream>
#include <limits>
#include <algorithm>
#include <cctype>

using namespace std;

class Assignment
{
private:
    string name;
    string subject;
    string dueDate;
    int priority;
    bool completed;
    double grade;

public:
    Assignment()
    {
        name = "";
        subject = "";
        dueDate = "";
        priority = 1;
        completed = false;
        grade = -1;
    }

    Assignment(string n, string s, string d, int p)
    {
        name = n;
        subject = s;
        dueDate = d;
        priority = p;
        completed = false;
        grade = -1;
    }

    void markComplete(double g)
    {
        completed = true;
        grade = g;
    }

    void updateDetails(string n, string s, string d, int p)
    {
        name = n;
        subject = s;
        dueDate = d;
        priority = p;
    }

    string getName() const { return name; }
    string getSubject() const { return subject; }
    string getDueDate() const { return dueDate; }
    int getPriority() const { return priority; }
    bool isCompleted() const { return completed; }
    double getGrade() const { return grade; }

    void display(int index) const
    {
        cout << "\n[" << index << "] " << name
            << " | " << subject
            << " | Due: " << dueDate
            << " | Priority: " << priority
            << " | Status: " << (completed ? "Done" : "Pending");

        if (grade >= 0)
            cout << " | Grade: " << fixed << setprecision(2) << grade;

        cout << endl;
    }

    string toFileString() const
    {
        return name + "," + subject + "," + dueDate + "," +
            to_string(priority) + "," +
            to_string(completed) + "," +
            to_string(grade);
    }

    bool fromFileString(const string& line)
    {
        vector<string> parts;
        stringstream input(line);
        string part;

        while (getline(input, part, ','))
            parts.push_back(part);

        if (parts.size() != 6)
            return false;

        try
        {
            int loadedPriority = stoi(parts[3]);
            int loadedCompleted = stoi(parts[4]);
            double loadedGrade = stod(parts[5]);

            if (loadedPriority < 1 || loadedPriority > 5 ||
                (loadedCompleted != 0 && loadedCompleted != 1) ||
                loadedGrade < -1 || loadedGrade > 100)
                return false;

            name = parts[0];
            subject = parts[1];
            dueDate = parts[2];
            priority = loadedPriority;
            completed = (loadedCompleted == 1);
            grade = loadedGrade;
        }
        catch (...)
        {
            return false;
        }

        return true;
    }
};

class Manager
{
private:
    vector<Assignment> assignments;

    int getInteger(const string& prompt, int minimum, int maximum)
    {
        int value;

        while (true)
        {
            cout << prompt;

            if (cin >> value && value >= minimum && value <= maximum)
            {
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                return value;
            }

            cout << "Invalid input. Enter a number from "
                << minimum << " to " << maximum << ".\n";

            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
    }

    double getGradeInput()
    {
        double grade;

        while (true)
        {
            cout << "Enter grade (0-100): ";

            if (cin >> grade && grade >= 0 && grade <= 100)
            {
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                return grade;
            }

            cout << "Invalid grade. Please enter a value from 0 to 100.\n";

            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
    }

    string toLowerCase(string value) const
    {
        transform(value.begin(), value.end(), value.begin(),
            [](unsigned char c)
            {
                return static_cast<char>(tolower(c));
            });

        return value;
    }

public:
    void addAssignment()
    {
        string name, subject, dueDate;

        cout << "Enter assignment name: ";
        getline(cin, name);

        cout << "Enter subject: ";
        getline(cin, subject);

        cout << "Enter due date: ";
        getline(cin, dueDate);

        int priority = getInteger("Enter priority (1-5): ", 1, 5);

        assignments.push_back(
            Assignment(name, subject, dueDate, priority)
        );

        cout << "Assignment added!\n";
    }

    void viewAssignments() const
    {
        if (assignments.empty())
        {
            cout << "No assignments found.\n";
            return;
        }

        for (size_t i = 0; i < assignments.size(); i++)
            assignments[i].display(static_cast<int>(i));
    }

    void deleteAssignment()
    {
        if (assignments.empty())
        {
            cout << "There are no assignments to delete.\n";
            return;
        }

        viewAssignments();

        int index = getInteger(
            "Enter index to delete: ",
            0,
            static_cast<int>(assignments.size()) - 1
        );

        assignments.erase(assignments.begin() + index);

        cout << "Deleted successfully.\n";
    }

    void markComplete()
    {
        if (assignments.empty())
        {
            cout << "There are no assignments to update.\n";
            return;
        }

        viewAssignments();

        int index = getInteger(
            "Enter index to mark complete: ",
            0,
            static_cast<int>(assignments.size()) - 1
        );

        double grade = getGradeInput();

        assignments[index].markComplete(grade);

        cout << "Assignment marked complete!\n";
    }

    void editAssignment()
    {
        if (assignments.empty())
        {
            cout << "There are no assignments to edit.\n";
            return;
        }

        viewAssignments();

        int index = getInteger(
            "Enter index to edit: ",
            0,
            static_cast<int>(assignments.size()) - 1
        );

        string name, subject, dueDate;

        cout << "Enter new assignment name: ";
        getline(cin, name);

        cout << "Enter new subject: ";
        getline(cin, subject);

        cout << "Enter new due date: ";
        getline(cin, dueDate);

        int priority = getInteger("Enter new priority (1-5): ", 1, 5);

        assignments[index].updateDetails(
            name, subject, dueDate, priority
        );

        cout << "Assignment updated.\n";
    }

    void searchAssignments() const
    {
        if (assignments.empty())
        {
            cout << "There are no assignments to search.\n";
            return;
        }

        string searchTerm;

        cout << "Enter an assignment name or subject to search: ";
        getline(cin, searchTerm);

        searchTerm = toLowerCase(searchTerm);

        bool found = false;

        for (auto it = assignments.begin(); it != assignments.end(); ++it)
        {
            string name = toLowerCase(it->getName());
            string subject = toLowerCase(it->getSubject());

            if (name.find(searchTerm) != string::npos ||
                subject.find(searchTerm) != string::npos)
            {
                it->display(
                    static_cast<int>(it - assignments.begin())
                );

                found = true;
            }
        }

        if (!found)
            cout << "No matching assignments found.\n";
    }

    void sortByPriority()
    {
        sort(
            assignments.begin(),
            assignments.end(),
            [](const Assignment& a, const Assignment& b)
            {
                return a.getPriority() < b.getPriority();
            }
        );

        cout << "Assignments sorted by priority (1 is highest).\n";

        viewAssignments();
    }

    void calculateAverageGrade() const
    {
        double total = 0;
        int count = 0;

        for (const Assignment& assignment : assignments)
        {
            if (assignment.isCompleted() && assignment.getGrade() >= 0)
            {
                total += assignment.getGrade();
                count++;
            }
        }

        if (count == 0)
        {
            cout << "No graded assignments.\n";
            return;
        }

        cout << fixed << setprecision(2)
            << "Average assignment grade: "
            << total / count << "%\n";
    }

    void saveToFile() const
    {
        ofstream file("assignments.txt");

        if (!file)
        {
            cout << "Unable to open save file.\n";
            return;
        }

        for (const Assignment& assignment : assignments)
            file << assignment.toFileString() << '\n';

        cout << "Data saved.\n";
    }

    void loadFromFile()
    {
        ifstream file("assignments.txt");

        if (!file)
        {
            cout << "No save file found.\n";
            return;
        }

        vector<Assignment> loadedAssignments;
        string line;
        int skipped = 0;

        while (getline(file, line))
        {
            Assignment assignment;

            if (assignment.fromFileString(line))
                loadedAssignments.push_back(assignment);
            else
                skipped++;
        }

        assignments = loadedAssignments;

        cout << "Loaded " << assignments.size()
            << " assignment(s).\n";

        if (skipped > 0)
            cout << skipped << " invalid line(s) were skipped.\n";
    }
};

int main()
{
    Manager manager;
    int choice;

    do
    {
        cout << "\n===== Student Assignment Manager =====\n";
        cout << "1. Add Assignment\n";
        cout << "2. View Assignments\n";
        cout << "3. Delete Assignment\n";
        cout << "4. Mark Complete\n";
        cout << "5. Calculate Average Grade\n";
        cout << "6. Save Data\n";
        cout << "7. Load Data\n";
        cout << "8. Search Assignments\n";
        cout << "9. Sort by Priority\n";
        cout << "10. Edit Assignment\n";
        cout << "0. Exit\n";

        cout << "Enter choice: ";

        if (!(cin >> choice))
        {
            cout << "Invalid input. Please enter a menu number.\n";

            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');

            continue;
        }

        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        switch (choice)
        {
        case 1:
            manager.addAssignment();
            break;

        case 2:
            manager.viewAssignments();
            break;

        case 3:
            manager.deleteAssignment();
            break;

        case 4:
            manager.markComplete();
            break;

        case 5:
            manager.calculateAverageGrade();
            break;

        case 6:
            manager.saveToFile();
            break;

        case 7:
            manager.loadFromFile();
            break;

        case 8:
            manager.searchAssignments();
            break;

        case 9:
            manager.sortByPriority();
            break;

        case 10:
            manager.editAssignment();
            break;

        case 0:
            cout << "Goodbye!\n";
            break;

        default:
            cout << "Invalid choice.\n";
        }

    } while (choice != 0);

    return 0;
}
