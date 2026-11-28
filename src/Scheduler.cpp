#include <cstdint>
#include <string.h>
#include "Scheduler.hpp"

#include "stm32f0xx_ll_gpio.h"


Scheduler* Scheduler::instance = nullptr;

Scheduler::Scheduler() {
    memset((void*)&task_array[0], 0, sizeof(task_array));
}

void Scheduler::Schedule() {
    for (uint8_t i = 0; i < MAX_TASKS; i++) {
        if (task_array[i].used) {
            if (task_array[i].context) {
                if (task_array[i].task) {
                    if (!task_array[i].pri_cnt--) {
                        task_array[i].task(task_array[i].context);
                        task_array[i].pri_cnt = task_array[i].priority;
                    }
                }
            }
        }
    }
}

Scheduler& Scheduler::GetInstance()
{
    static Scheduler instance;
    return instance;
}

