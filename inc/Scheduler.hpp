#pragma once

#include <cstdint>
#include <cstddef>
#include <new>
#include <type_traits>

class Scheduler
{
private:
    static constexpr uint8_t MAX_TASKS = 20;

    using TaskCallback = void (*)(void*);

    struct TaskStruct
    {
        void* object;
        TaskCallback callback;
        uint8_t priority;
        uint8_t pri_cnt;
        bool used;
        bool suspended;
    };

public:
    static Scheduler& GetInstance();
    void Schedule();
/*
    template<typename T> void Suspend(T* obj) {
        for (uint8_t i = 0; i < MAX_TASKS; i++) {
            if (task_array[i].used) {
                if (task_array[i].object == obj) {
                    task_array[i].suspended = true;
                    break;
                }
            }
        }
    }

    template<typename T> void Resume(T* obj) {
        for (uint8_t i = 0; i < MAX_TASKS; i++) {
            if (task_array[i].used) {
                if (task_array[i].object == obj) {
                    task_array[i].suspended = false;
                    break;
                }
            }
        }
    }

    template<typename T> void SetPriority(T* obj, uint8_t pri) {
        for (uint8_t i = 0; i < MAX_TASKS; i++) {
            if (task_array[i].used) {
                if (task_array[i].object == obj) {
                    task_array[i].priority = pri;
                    break;
                }
            }
        }
    }
*/
    void RegisterTask(void* context, TaskCallback lambda, uint8_t priority);

private:
    Scheduler();
    Scheduler(const Scheduler&) = delete;
    Scheduler& operator=(const Scheduler&) = delete;

    TaskStruct task_array[MAX_TASKS];
};