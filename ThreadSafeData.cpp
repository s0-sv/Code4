#include "ThreadSafeData.h"
#include <sstream>
#include <mutex> 

ThreadSafeData::ThreadSafeData() {
    for (int i = 0; i < NUM_FIELDS; ++i) {
        fields[i] = 0;
    }
}

void ThreadSafeData::setValue(int index, int value) {
    if (index < 0 || index >= NUM_FIELDS) {
        return; 
    }

    std::scoped_lock lock(field_mutexes[index]);
    fields[index] = value;
}

int ThreadSafeData::getValue(int index) {
    if (index < 0 || index >= NUM_FIELDS) {
        return -1;
    }

    std::scoped_lock lock(field_mutexes[index]);
    return fields[index];
}


ThreadSafeData::operator std::string() {
    std::scoped_lock lock(field_mutexes[0], 
                            field_mutexes[1], 
                            field_mutexes[2]);

    std::stringstream ss;
    ss << "[";
    for (int i = 0; i < NUM_FIELDS; ++i) {
        ss << "Field " << i << ": " << fields[i];
        if (i < NUM_FIELDS - 1) {
            ss << ", ";
        }
    }
    ss << "]";
    
    return ss.str();
}
