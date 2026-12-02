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
            if (task_array[i].object) {
                if (!task_array[i].suspended) {
                    if (task_array[i].invoker) {
                        if (!task_array[i].pri_cnt--) {
                            task_array[i].invoker(task_array[i]);
                            task_array[i].pri_cnt = task_array[i].priority;
                        }
                    }
                }
            }
        }
    }
}

