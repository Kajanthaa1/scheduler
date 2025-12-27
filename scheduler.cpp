#include <iostream>
#include <fstream>
#include <vector>
#include <string>

using namespace std;1


struct Task {
    string name;
    string time;
};

vector<Task> tasks;

// Load tasks from file
void loadTasks() {
    ifstream file("data/tasks.txt");
    if (!file) return;

    Task t;
    while (getline(file, t.name) && getline(file, t.time)) {
        tasks.push_back(t);
    }
    file.close();
}

// Save tasks to file
void saveTasks() {
    ofstream file("data/tasks.txt");
    for (auto &t : tasks) {
        file << t.name << endl;
        file << t.time << endl;
    }
    file.close();
}

// Add new task
void addTask() {
    Task t;
    cout << "Enter task name: ";
    cin.ignore();
    getline(cin, t.name);

    cout << "Enter time (HH:MM): ";
    getline(cin, t.time);

    tasks.push_back(t);
    saveTasks();
    cout << "Task added successfully!\n";
}

// View tasks
void viewTasks() {
    if (tasks.empty()) {
        cout << "No tasks scheduled.\n";
        return;
    }

    cout << "\nScheduled Tasks:\n";
    for (int i = 0; i < tasks.size(); i++) {
        cout << i + 1 << ". " << tasks[i].name
             << " at " << tasks[i].time << endl;
    }
}

int main() {
    loadTasks();

    int choice;
    do {
        cout << "\n--- Simple Scheduler ---\n";
        cout << "1. Add Task\n";
        cout << "2. View Tasks\n";
        cout << "3. Exit\n";
        cout << "Choose: ";
        cin >> choice;

        switch (choice) {
            case 1: addTask(); break;
            case 2: viewTasks(); break;
            case 3: cout << "Exiting...\n"; break;
            default: cout << "Invalid choice\n";
        }
    } while (choice != 3);

    return 0;
}
