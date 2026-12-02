#pragma once

#include <cstdint>


class Test {
public:
    Test(uint8_t pri);
    void Loop();
    uint8_t GetOwnPriority();

private:
    uint32_t cnt;
    uint8_t own_priority;
};