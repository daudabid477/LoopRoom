#include "httplib.h"

#include <atomic>
#include <iostream>
#include <string>
#include <thread>
#include <vector>

using namespace std;

// Thread-safe counters so multiple fake users can add 1 at the same time safely
atomic<int> okCount(0);
atomic<int> failCount(0);

// Each thread runs this function and acts like 1 user hitting the server
void fakeUser(string host, int port) {
    httplib::Client client(host, port);
    auto response = client.Get("/api/health");

    if (response && response->status == 200) {
        okCount++;
    } else {
        failCount++;
    }
}

int main(int argc, char* argv[]) {
    // Default values if you just run ./load_test with no arguments
    string host = "127.0.0.1";
    int port = 8080;
    int totalUsers = 10;

    // Optional command-line inputs: ./load_test <host> <port> <totalUsers>
    if (argc > 1) {
        host = argv[1];
    }
    if (argc > 2) {
        port = stoi(argv[2]);
    }
    if (argc > 3) {
        totalUsers = stoi(argv[3]);
    }

    // Launch all fake users at the same time
    vector<thread> users;
    for (int i = 0; i < totalUsers; i++) {
        users.push_back(thread(fakeUser, host, port));
    }

    // Wait for every fake user to finish before printing results
    for (int i = 0; i < totalUsers; i++) 
    {
        users[i].join();
    }

    cout << "Tested http://" << host << ":" << port << "\n";
    cout << "Succeeded: " << okCount << "\n";
    cout << "Failed:    " << failCount << "\n";

    if (failCount == 0) {
        return 0;
    }
    return 1;
}
