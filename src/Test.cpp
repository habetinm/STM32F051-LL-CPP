#include "Test.hpp"

Test::Test(uint8_t pri) : 
    cnt(0),
    own_priority(pri) {
}

uint8_t Test::GetOwnPriority() {
    return own_priority;
}

void Test::Loop() {
    cnt++;
}