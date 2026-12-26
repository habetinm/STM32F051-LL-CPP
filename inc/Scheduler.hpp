#pragma once

#include <cstdint>
#include <cstddef>
#include <new>
#include <type_traits>

class Scheduler
{
private:
    static constexpr uint8_t MAX_TASKS = 20;

public:
    using TaskCallback = void (*)(void*);

    struct TaskStruct
    {
        void* object;
        TaskCallback callback;
        uint8_t priority;
        uint8_t pri_cnt;
        bool used;
        bool suspended;
        uint32_t cnt;
    };

public:
    static Scheduler& GetInstance();
    void Schedule();
    void RegisterTask(void* context, TaskCallback lambda, uint8_t priority);
    void Suspend(void* context);
    void Resume(void* context);
    void SetPriority(void* context, uint8_t pri);

private:
    Scheduler();
    Scheduler(const Scheduler&) = delete;
    Scheduler& operator=(const Scheduler&) = delete;

private:
    TaskStruct task_array[MAX_TASKS];
};