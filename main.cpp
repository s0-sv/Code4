#include <iostream>
#include <iomanip>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <thread>
#include <chrono>
#include <stdexcept>
#include <map>

#include "ThreadSafeData.h"

using namespace std;

enum CommandType { READ, WRITE, STRING };

struct Command {
    CommandType type;
    int index;
    int value;

    Command(CommandType t) : type(t), index(0), value(0) {}
    Command(CommandType t, int idx) : type(t), index(idx), value(0) {}
    Command(CommandType t, int idx, int val) : type(t), index(idx), value(val) {}
};

vector<Command> loadCommands(const string& filename) {
    vector<Command> commands;
    ifstream file(filename);

    if (!file.is_open()) {
        throw runtime_error("FATAL: Could not open file: " + filename);
    }

    string line;
    while (getline(file, line)) {
        if (line.empty()) continue;

        stringstream ss(line);
        string action;
        ss >> action;

        if (action == "read") {
            int index;
            ss >> index;
            commands.emplace_back(READ, index);
        } else if (action == "write") {
            int index, value;
            ss >> index >> value;
            commands.emplace_back(WRITE, index, value);
        } else if (action == "string") {
            commands.emplace_back(STRING);
        }
    }
    return commands;
}

void worker(ThreadSafeData* data, const vector<Command>* commands) {
    for (const auto& cmd : *commands) {
        switch (cmd.type) {
            case READ:
                (void)data->getValue(cmd.index); 
                break;
            case WRITE:
                data->setValue(cmd.index, cmd.value);
                break;
            case STRING:
                (void)(string)(*data); 
                break;
        }
    }
}

double runBenchmark(const vector<string>& filenames) {
    
    ThreadSafeData shared_data;

    vector<vector<Command>> thread_commands;
    try {
        for (const string& filename : filenames) {
            thread_commands.push_back(loadCommands(filename));
        }
    } catch (const exception& e) {
        cerr << e.what() << endl;
        return -1.0;
    }

    vector<thread> threads;
    int num_threads = filenames.size();

    auto start = chrono::high_resolution_clock::now();

    for (int i = 0; i < num_threads; ++i) {
        threads.emplace_back(worker, &shared_data, &thread_commands[i]);
    }

    for (auto& t : threads) {
        t.join();
    }

    auto end = chrono::high_resolution_clock::now();

    chrono::duration<double, milli> duration_ms = end - start;
    
    return duration_ms.count();
}

int main() {
    cout << "Starting benchmark\n" << endl;

    const string files_a[3] = {"actions_a_1.txt", "actions_a_2.txt", "actions_a_3.txt"};
    const string files_b[3] = {"actions_b_1.txt", "actions_b_2.txt", "actions_b_3.txt"};
    const string files_c[3] = {"actions_c_1.txt", "actions_c_2.txt", "actions_c_3.txt"};

    map<string, vector<double>> results;

    cout << "Running 'File A' (Variant 9)" << endl;
    results["A (Variant)"].push_back(runBenchmark({files_a[0]}));
    results["A (Variant)"].push_back(runBenchmark({files_a[0], files_a[1]}));
    results["A (Variant)"].push_back(runBenchmark({files_a[0], files_a[1], files_a[2]}));

    cout << "Running 'File B' (Equal Freq)" << endl;
    results["B (Equal)"].push_back(runBenchmark({files_b[0]}));
    results["B (Equal)"].push_back(runBenchmark({files_b[0], files_b[1]}));
    results["B (Equal)"].push_back(runBenchmark({files_b[0], files_b[1], files_b[2]}));

    cout << "Running 'File C' (Different Freq)" << endl;
    results["C (Different)"].push_back(runBenchmark({files_c[0]}));
    results["C (Different)"].push_back(runBenchmark({files_c[0], files_c[1]}));
    results["C (Different)"].push_back(runBenchmark({files_c[0], files_c[1], files_c[2]}));

    cout << "\nBenchmark Results (Time in ms)\n" << endl;

    const int col_width = 15;
    
    cout << left 
              << setw(col_width) << "File Type"
              << setw(col_width) << "1 Thread"
              << setw(col_width) << "2 Threads"
              << setw(col_width) << "3 Threads" << endl;
    cout << string(col_width * 4, '-') << endl;

    cout << fixed << setprecision(3);

    for (const auto& pair : results) {
        cout << left << setw(col_width) << pair.first
                  << setw(col_width) << pair.second[0]
                  << setw(col_width) << pair.second[1]
                  << setw(col_width) << pair.second[2] << endl;
    }

    cout << "\nBenchmark finished." << endl;

    return 0;
}
