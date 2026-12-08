#pragma once

#include <cstdint>
#include <cstddef>
#include <new>
#include <type_traits>

class Scheduler
{
private:
    static constexpr uint8_t MAX_TASKS = 20;
    static constexpr uint8_t METHOD_STORAGE_SIZE = 16;

    struct TaskStruct;

    using TaskInvoker = void (*)(TaskStruct&);

    struct TaskStruct
    {
        TaskInvoker invoker;
        void* object;
        uint8_t priority;
        uint8_t pri_cnt;
        bool used;
        bool suspended;
        alignas(std::max_align_t) unsigned char method_storage[METHOD_STORAGE_SIZE];
    };

public:
    static Scheduler& GetInstance();
    void Schedule();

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

    using TaskCallback = void (*)(void*);

    void RegisterTask(void* context, TaskCallback callback, uint8_t priority);

    template<typename T> bool RegisterTask(T* object, void (T::*method)(), uint8_t priority) {
        using MethodPointer = void (T::*)();

        static_assert(
            sizeof(MethodPointer) <= METHOD_STORAGE_SIZE,
            "Member function pointer is too large"
        );

        static_assert(
            alignof(MethodPointer) <= alignof(std::max_align_t),
            "Member function pointer alignment is too large"
        );

        static_assert(
            std::is_trivially_destructible<MethodPointer>::value,
            "Method pointer must be trivially destructible"
        );

        if (object == nullptr || method == nullptr)
            return false;

        for (uint8_t i = 0; i < MAX_TASKS; i++) {
            if (!task_array[i].used) {
                // Uložíme ukazatel na členskou metodu.
                new (task_array[i].method_storage) MethodPointer(method);

                task_array[i].object = object;
                task_array[i].priority = priority;
                task_array[i].invoker = &Invoke<T>;
                task_array[i].suspended = 0;
                task_array[i].used = true;

                return true;
            }
        }

        return false;
    }

private:
    Scheduler();
    Scheduler(const Scheduler&) = delete;
    Scheduler& operator=(const Scheduler&) = delete;

    template<typename T> static void Invoke(TaskStruct& task) {
        using MethodPointer = void (T::*)();

        // Obnovíme ukazatel na členskou metodu.
        MethodPointer method = *reinterpret_cast<MethodPointer*>(task.method_storage);

        // Zavoláme metodu příslušného objektu.
        T* object = static_cast<T*>(task.object);
        (object->*method)();
    }

    TaskStruct task_array[MAX_TASKS];
};