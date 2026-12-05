#include "Scheduler.hpp"

Scheduler::Scheduler() : task_array{}
{
}

Scheduler& Scheduler::GetInstance()
{
    static Scheduler instance;
    return instance;
}

void Scheduler::Suspend(Task* obj) {
    for (uint8_t i = 0; i < MAX_TASKS; i++) {
        if (task_array[i].used) {
            if (task_array[i].object == obj) {
                task_array[i].suspended = true;
                break;
            }
        }
    }
}

void Scheduler::Resume(Task* obj) {
    for (uint8_t i = 0; i < MAX_TASKS; i++) {
        if (task_array[i].used) {
            if (task_array[i].object == obj) {
                task_array[i].suspended = false;
                    break;
            }
        }
    }
}

void Scheduler::SetPriority(Task* obj, uint8_t pri) {
    for (uint8_t i = 0; i < MAX_TASKS; i++) {
        if (task_array[i].used) {
            if (task_array[i].object == obj) {
                task_array[i].priority = pri;
                break;
            }
        }
    }
}

bool Scheduler::RegisterTask(Task* object, uint8_t priority) {
    if (object == nullptr)
        return false;

    for (uint8_t i = 0; i < MAX_TASKS; i++) {
        if (!task_array[i].used) {
            task_array[i].object = object;
            task_array[i].priority = priority;
            task_array[i].suspended = 0;
            task_array[i].used = true;

            return true;
        }
    }

    return false;
}

void Scheduler::Schedule() {
    for (uint8_t i = 0; i < MAX_TASKS; i++) {
        if (task_array[i].used) {
            if (task_array[i].object) {
                if (!task_array[i].suspended) {
                    if (!task_array[i].pri_cnt--) {
                        task_array[i].object->Loop();
                        task_array[i].pri_cnt = task_array[i].priority;
                    }
                }
            }
        }
    }
}

