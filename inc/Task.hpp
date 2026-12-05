#pragma once

#include <cstdint>
#include <cstddef>
#include "Scheduler.hpp"


class Task {
    friend class Scheduler;    

public:
    Task();
    virtual void Loop() = 0;
};