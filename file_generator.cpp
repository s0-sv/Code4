#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <random>
#include <map>

using namespace std;

const long long NUM_COMMANDS_PER_FILE = 500000;

struct Operation {
    string name;
    int index;
};

void writeCommand(ofstream& file, const Operation& op) {
    if (op.name == "string") {
        file << "string\n";
    } else if (op.name == "write") {
        file << "write " << op.index << " 1\n";
    } else {
        file << "read " << op.index << "\n";
    }
}

void generateFiles(const string& name_prefix, const vector<int>& weights) {
    
    const vector<Operation> ALL_OPS = {
        {"read", 0}, {"write", 0},
        {"read", 1}, {"write", 1},
        {"read", 2}, {"write", 2},
        {"string", -1}
    };

    vector<Operation> deck;
    for (size_t i = 0; i < weights.size(); ++i) {
        for (int j = 0; j < weights[i]; ++j) {
            deck.push_back(ALL_OPS[i]);
        }
    }

    random_device rd;
    mt19937 gen(rd());
    uniform_int_distribution<> dist(0, deck.size() - 1);

    for (int i = 1; i <= 3; ++i) {
        string filename = "actions_" + name_prefix + "_" + to_string(i) + ".txt";
        ofstream file(filename);

        if (!file.is_open()) {
            cerr << "Could not open " << filename << endl;
            continue;
        }

        for (long long j = 0; j < NUM_COMMANDS_PER_FILE; ++j) {
            Operation op = deck[dist(gen)];
            writeCommand(file, op);
        }
        file.close();
    }
    cout << "Generated 3 files for type '" << name_prefix << "'." << endl;
}


int main() {
    vector<int> weights_a = {10, 10, 10, 10, 40, 5, 15};
    generateFiles("a", weights_a);

    vector<int> weights_b = {14, 14, 14, 14, 14, 14, 16};
    generateFiles("b", weights_b);

    vector<int> weights_c = {3, 3, 2, 2, 5, 5, 80};
    generateFiles("c", weights_c);
    
    cout << "All files generated." << endl;
    return 0;
}
