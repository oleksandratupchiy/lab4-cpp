#include <iostream>
#include <fstream>
#include <string>
#include <thread>
#include <vector>
#include <sstream>
#include <chrono>
#include <mutex>
#include <random>

using namespace std;
using namespace chrono;

class A {
    int first = 1;
    int second = 1;

public:
    int getFirst() {
        return first;
    }

    int getSecond() {
        return second;
    }

    void setFirst(int a) {
        first = a;
    }

    void setSecond(int a) {
        second = a;
    }

    string ToString() {
        return to_string(first) + ", " + to_string(second);
    }
};

void processCommands(const string& filename, A& obj, mutex& mtx) {
    ifstream file(filename);
    if (!file.is_open()) {
        cerr << "Error: Cannot open file " << filename << endl;
        return;
    }
    string line;
    while (getline(file, line)) {
        stringstream ss(line);
        string command;
        ss >> command;

        lock_guard<mutex> lock(mtx);

        if (command == "write") {
            int field, value;
            ss >> field >> value;
            if (field == 0) {
                obj.setFirst(value);
            }
            else if (field == 1) {
                obj.setSecond(value);
            }
        }
        else if (command == "read") {
            int field;
            ss >> field;
            int value = (field == 0) ? obj.getFirst() : obj.getSecond();
        }
        else if (command == "string") {
            string str = obj.ToString();
        }
        else {
            cout << "Unknown command: " << line << endl;
        }
    }
}

void funcForAllMethods(vector<string> files1, vector<string> files2, vector<string> files3) {
    A obj;
    mutex mtx;

    cout << "Single-threaded execution (1 file):" << endl;
    auto start = high_resolution_clock::now();
    for (const auto& file : files1) {
        processCommands(file, obj, mtx);
    }
    auto end = high_resolution_clock::now();
    cout << "Time taken: " << duration_cast<milliseconds>(end - start).count() << " ms" << endl;

    obj = A();
    cout << "\nTwo-threaded execution (2 files):" << endl;
    start = high_resolution_clock::now();
    vector<thread> threads2;
    for (const auto& file : files2) {
        threads2.emplace_back(processCommands, file, ref(obj), ref(mtx));
    }
    for (auto& t : threads2) {
        t.join();
    }
    end = high_resolution_clock::now();
    cout << "Time taken: " << duration_cast<milliseconds>(end - start).count() << " ms" << endl;

    obj = A();
    cout << "\nThree-threaded execution (3 files):" << endl;
    start = high_resolution_clock::now();
    vector<thread> threads3;
    for (const auto& file : files3) {
        threads3.emplace_back(processCommands, file, ref(obj), ref(mtx));
    }
    for (auto& t : threads3) {
        t.join();
    }
    end = high_resolution_clock::now();
    cout << "Time taken: " << duration_cast<milliseconds>(end - start).count() << " ms" << endl;
    cout << "------------------------------------------------------------------" << endl;
}

void generateFile(const string& filename, char mode, int numCommands = 50000) {
    ofstream file(filename);
    if (!file.is_open()) {
        cerr << "Error: Cannot create file " << filename << endl;
        return;
    }

    random_device rd;
    mt19937 gen(rd());
    uniform_int_distribution<> distrib(0, 99);
    uniform_int_distribution<> distribVal(0, 100); 

    for (int i = 0; i < numCommands; i++) {
        int rnd = distrib(gen);
        int val = distribVal(gen);

        if (mode == 'a') {
            if (rnd < 40) {         
                file << "read 0\n";
            }
            else if (rnd < 45) {  
                file << "write 0 " << val << "\n";
            }
            else if (rnd < 50) {  
                file << "read 1\n";
            }
            else if (rnd < 55) {  
                file << "write 1 " << val << "\n";
            }
            else {                
                file << "string\n";
            }
        }
        else if (mode == 'b') {
            if (rnd < 20) {
                file << "read 0\n";
            }
            else if (rnd < 40) {
                file << "write 0 " << val << "\n";
            }
            else if (rnd < 60) {
                file << "read 1\n";
            }
            else if (rnd < 80) {
                file << "write 1 " << val << "\n";
            }
            else {
                file << "string\n";
            }
        }
        else if (mode == 'c') {
            if (rnd < 45) {         
                file << "read 0\n";
            }
            else if (rnd < 90) {  
                file << "read 1\n";
            }
            else if (rnd < 92) {  
                file << "write 0 " << val << "\n";
            }
            else if (rnd < 95) { 
                file << "write 1 " << val << "\n";
            }
            else {                
                file << "string\n";
            }
        }
    }
    file.close();
}


int main() {
    cout << "Generating test files for scenarios (a), (b), (c)..." << endl;

    generateFile("input11.txt", 'a');
    generateFile("input12.txt", 'a');
    generateFile("input13.txt", 'a');

    generateFile("input21.txt", 'b');
    generateFile("input22.txt", 'b');
    generateFile("input23.txt", 'b');

    generateFile("input31.txt", 'c');
    generateFile("input32.txt", 'c');
    generateFile("input33.txt", 'c');

    cout << "File generation complete." << endl;
    cout << "------------------------------------------------------------------" << endl;


    vector<string> files11 = { "input11.txt" };
    vector<string> files12 = { "input11.txt", "input12.txt" };
    vector<string> files13 = { "input11.txt", "input12.txt", "input13.txt" };

    vector<string> files21 = { "input21.txt" };
    vector<string> files22 = { "input21.txt", "input22.txt" };
    vector<string> files23 = { "input21.txt", "input22.txt", "input23.txt" };

    vector<string> files31 = { "input31.txt" };
    vector<string> files32 = { "input31.txt", "input32.txt" };
    vector<string> files33 = { "input31.txt", "input32.txt", "input33.txt" };

    cout << "a) Testing with Variant #2 frequencies:" << endl;
    funcForAllMethods(files11, files12, files13);

    cout << "b) Testing with equal frequencies:" << endl;
    funcForAllMethods(files21, files22, files23);

    cout << "c) Testing with custom (different) frequencies:" << endl;
    funcForAllMethods(files31, files32, files33);

    return 0;
}