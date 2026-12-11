#pragma once

#include <cstdint>
#include "Scheduler.hpp"


class Test {
public:
    Test(uint8_t pri);
    void Loop();
    uint8_t GetOwnPriority();

public:
    Scheduler::TaskCallback testTask;

private:
    uint32_t cnt;
    uint8_t own_priority;
};