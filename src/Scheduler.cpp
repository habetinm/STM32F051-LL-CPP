#include "Scheduler.hpp"

Scheduler::Scheduler() : task_array{}
{
}

Scheduler& Scheduler::GetInstance()
{
    static Scheduler instance;
    return instance;
}

void Scheduler::Schedule() {
    for (uint8_t i = 0; i < MAX_TASKS; i++) {
        if (task_array[i].used) {
            if (!task_array[i].pri_cnt--) {
                if (task_array[i].object) {
                    if (!task_array[i].suspended) {
                        if (task_array[i].callback) {
                            task_array[i].cnt++;
                            task_array[i].callback(task_array[i].object);
                            task_array[i].pri_cnt = task_array[i].priority;
                            //task_array[i].cnt++;
                        }
                    }
                }
            }
        }
    }
}

void Scheduler::RegisterTask(void* context, TaskCallback lambda, uint8_t priority) {
    // Uložení context, callback a priority do pole úloh
    if (context == nullptr || lambda == nullptr)
        return;

    for (uint8_t i = 0; i < MAX_TASKS; i++) {
        if (!task_array[i].used) {
            task_array[i].object = context;
            task_array[i].callback = lambda;
            task_array[i].priority = priority;
            task_array[i].suspended = 0;
            task_array[i].used = true;

            return;
        }
    }
}

void Scheduler::Suspend(void* obj) {
    for (uint8_t i = 0; i < MAX_TASKS; i++) {
        if (task_array[i].used) {
            if (task_array[i].object == obj) {
                task_array[i].suspended = true;
                break;
            }
        }
    }
}

void Scheduler::Resume(void* obj) {
    for (uint8_t i = 0; i < MAX_TASKS; i++) {
        if (task_array[i].used) {
            if (task_array[i].object == obj) {
                task_array[i].suspended = false;
                break;
            }
        }
    }
}

void Scheduler::SetPriority(void* obj, uint8_t pri) {
    for (uint8_t i = 0; i < MAX_TASKS; i++) {
        if (task_array[i].used) {
            if (task_array[i].object == obj) {
                task_array[i].priority = pri;
                break;
            }
        }
    }
}