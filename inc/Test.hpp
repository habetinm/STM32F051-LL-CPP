#pragma once

#include <cstdint>
#include "Task.hpp"


class Test : public Task {
public:
    Test(uint8_t pri);
    void Loop() override;
    uint8_t GetOwnPriority();

private:
    uint32_t cnt;
    uint8_t own_priority;
};