#include <iostream>
#include <vector>
#include <string>
#include <list>
#include <set>

#define ADD_EMPLOYEE "add_employee"
#define ADD_TASK "add_task"
#define FINISH_TASK "finish_task"
#define ASSIGN_EMPLOYEE "assign_employee"
#define REPORT "report"
#define ALL "all"
#define EMPLOYEE "employee"
#define TODO 1
#define ONGOING 2
#define DONE 3
using namespace std;

typedef struct employee employee;

typedef struct work{
    string name;
    int priority;
    int status;
    set<string> employees;

}work;
struct employee{
    string name;
    list <work> works;
    int doneTasks;
};
typedef struct system{
    vector<work> todoWorks;
    vector<work> onGoingWorks;
    vector<employee> employees;
} System;

bool getCommand(System& system);
void addEmployee(vector<employee>& list);
void addTask (vector<work>& list);
void assignEmployee(System& system);
void finishTask(vector<work>& onGoingTasks,vector<employee>& employees);
void reportAll(System system,int doneTasks);
void reportEmployee(vector<employee> list);

int main(){
    System system;
    string nametemp;
    while(1){
        if (!getCommand(system))
            break;
    }
}
bool getCommand(System& system){
    string command;
    cin >> command;
    int doneTasks=0;
    if (command == ADD_EMPLOYEE){
        addEmployee(system.employees);
        return true;
    }
    else if (command==ADD_TASK){
        addTask(system.todoWorks);
        return true;
    }
    else if (command ==ASSIGN_EMPLOYEE){
        assignEmployee(system);
        return true;
    }
    else if(command == FINISH_TASK){
        doneTasks++;  
        finishTask(system.onGoingWorks,system.employees);
        return true;
    }
    else if (command == REPORT){
        string report;
        cin >> report;
        if (report == ALL){
            reportAll(system,doneTasks);
            return true;
        }
        if (report== EMPLOYEE){
            reportEmployee(system.employees);
            return true;
        }
    }
}
void addEmployee(vector<employee>& list){
    string tempName;
    cin >> tempName;
    list.push_back({tempName,{},0});
}
void addTask (vector<work>& list){
    string tempTask;
    int tempPriority;
    cin >> tempTask >> tempPriority;
    list.push_back({tempTask,tempPriority,TODO,{}});
}
void assignEmployee(System& system){
    string task, employee;
    cin >> task >> employee;
    auto it = system.todoWorks.begin();
    while (it != system.todoWorks.end()) {
        if (it->name == task) {
            it->status = ONGOING;

            system.onGoingWorks.push_back(*it);
            work& itNew = system.onGoingWorks.back();

            for (auto& it2 : system.employees) {
                if (it2.name == employee) {
                    it2.works.push_back(itNew);  // اضافه کردن تسک به کارمند
                    itNew.employees.insert(it2.name); // ثبت کارمند در تسک
                    return;
                }
            }
        } 
        else {
            ++it;
        }
    }
}
void finishTask(vector<work>& onGoingTasks,vector<employee>& employees){
    string task;
    cin >> task;

    for (auto it = onGoingTasks.begin(); it != onGoingTasks.end(); ++it) {
        if (it->name == task) {
            onGoingTasks.erase(it); 
            for (auto& emp : employees) {
                for (auto& w : emp.works) {
                    if (w.name == task) {
                        w.status = DONE;
                        emp.doneTasks++; 
                    }
                }
            }
            return;
        }
    }
}
void reportAll(System system,int doneTasks){
    cout << "TODO: " << system.todoWorks.size() -  system.onGoingWorks.size() << '\n';
    cout << "ONGOING: " <<  system.onGoingWorks.size() << '\n';
    cout << "DONE: " << doneTasks << '\n';
}
void reportEmployee(vector<employee> list){
    string name;
    cin >> name;
    auto it = list.begin();
    for (it; it != list.end(); ++it) {
        if (it->name == name) 
            break;
    }
    cout << name << " has done " << it->doneTasks << " tasks.\n";
   
    if(it->works.size()==0){
        cout << name << " is currently not working on any tasks.\n";
        return ;
    } 
    int i=1;
    cout <<name<<" is currently working on these tasks:\n";
    for (auto task : it->works){
        if (task.status == ONGOING){
            cout << i <<". " << task.name << '\n';
            i++;
        }
    }
}