#pragma once

#include <cstdint>
#include <cstddef>
#include <new>
#include <type_traits>

class Scheduler {
private:
    static constexpr uint8_t METHOD_STORAGE_SIZE = 16;

    struct TaskStruct;

    using TaskInvoker = void (*)(TaskStruct&);

    struct TaskStruct
    {
        TaskInvoker invoker;
        alignas(std::max_align_t) unsigned char method_storage[METHOD_STORAGE_SIZE];
    };

public:
    template<typename T> bool RegisterTask(T* object, void (T::*method)(), uint8_t priority) {
        using MethodPointer = void (T::*)();

        // Uložíme ukazatel na členskou metodu.
        new (task_array[i].method_storage) MethodPointer(method);
        // nebo, bez definice MethodPointer:
        new (task_array[i].method_storage) void (T::*)(method);
        task_array[i].invoker = &Invoke<T>;

        return false;
    }

private:
    template<typename T> static void Invoke(TaskStruct& task) {
        using MethodPointer = void (T::*)();

        // Obnovíme ukazatel na členskou metodu.
        MethodPointer method = *reinterpret_cast<MethodPointer*>(task.method_storage);
        // nebo, bez definice MethodPointer:
        void (T::*method)() = *reinterpret_cast<void (T::**)()>(task.method_storage);

        // Zavoláme metodu příslušného objektu.
        T* object = static_cast<T*>(task.object);
        (object->*method)();
    }

    TaskStruct task_array[MAX_TASKS];
};