#pragma once

#include <cstdint>
#include <cstddef>
#include <new>
#include <type_traits>
#include "Task.hpp"

class Task;

class Scheduler {
private:
    static constexpr uint8_t MAX_TASKS = 20;

    struct TaskStruct {
        Task* object;
        uint8_t priority;
        uint8_t pri_cnt;
        bool used;
        bool suspended;
    };

public:
    static Scheduler& GetInstance();
    void Schedule();

    bool RegisterTask(Task* object, uint8_t priority);
    void SetPriority(Task* obj, uint8_t pri);
    void Resume(Task* obj);
    void Suspend(Task* obj);

private:
    Scheduler();
    Scheduler(const Scheduler&) = delete;
    Scheduler& operator=(const Scheduler&) = delete;

private:
    TaskStruct task_array[MAX_TASKS];
};