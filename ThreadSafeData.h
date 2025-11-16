#pragma once

#include <string>
#include <mutex>

const int NUM_FIELDS = 3;

class ThreadSafeData {
public:
    ThreadSafeData();

    void setValue(int index, int value);
    int getValue(int index);

    operator std::string();

private:
    int fields[NUM_FIELDS];

    std::mutex field_mutexes[NUM_FIELDS];
};
