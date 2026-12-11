#include "Test.hpp"

Test::Test(uint8_t pri) : 
    cnt(0),
    own_priority(pri) {
    testTask = [](void* context) { Test* test = static_cast<Test*>(context); test->Loop(); };
}

uint8_t Test::GetOwnPriority() {
    return own_priority;
}

void Test::Loop() {
    cnt++;
}