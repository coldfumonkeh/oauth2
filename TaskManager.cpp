#include <bits/stdc++.h>
using namespace std;

class TaskManager {
    priority_queue<pair<int, int>> tasks; // {priority, taskId}
    unordered_map<int, int> taskPriority; // taskId -> priority
    unordered_map<int, int> taskOwner;    // taskId -> userId

public:
    // Constructor
    TaskManager(vector<vector<int>>& initialTasks) {
        for (const auto& task : initialTasks) {
            add(task[0], task[1], task[2]); // {userId, taskId, priority}
        }
    }
    
    // Add a new task
    void add(int userId, int taskId, int priority) {
        tasks.push({priority, taskId});
        taskPriority[taskId] = priority;
        taskOwner[taskId] = userId;
    }
    
    // Edit an existing task priority
    void edit(int taskId, int newPriority) {
        tasks.push({newPriority, taskId});
        taskPriority[taskId] = newPriority;
    }
    
    // Remove a task (mark invalid)
    void rmv(int taskId) {
        taskPriority[taskId] = -1;
    }
    
    // Execute the highest priority valid task
    int execTop() {
        while (!tasks.empty()) {
            auto task = tasks.top(); // {priority, taskId}
            tasks.pop();
            if (task.first == taskPriority[task.second]) {
                taskPriority[task.second] = -1; // mark as executed
                return taskOwner[task.second];  // return userId
            }
        }
        return -1; // no valid tasks left
    }
};

int main() {
    // Initial tasks: {userId, taskId, priority}
    vector<vector<int>> initTasks = {
        {1, 101, 5}, 
        {2, 102, 3}, 
        {1, 103, 7}
    };

    TaskManager tm(initTasks);

    cout << "ExecTop: User " << tm.execTop() << endl; // Executes task 103 (highest priority 7)

    tm.add(3, 104, 10); // Add new task with highest priority
    cout << "ExecTop: User " << tm.execTop() << endl; // Executes task 104

    tm.edit(102, 9); // Update task 102 to higher priority
    cout << "ExecTop: User " << tm.execTop() << endl; // Executes task 102

    tm.rmv(101); // Remove task 101
    cout << "ExecTop: User " << tm.execTop() << endl; // -1 (no valid tasks left)

    return 0;
}
