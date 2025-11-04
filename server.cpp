#include <iostream>
#include <string>
#include <sstream>
#include <thread>
#include <vector>
#include <algorithm>
#include <cstring>
#include <unistd.h>
#include <arpa/inet.h>
#include <netinet/in.h>

using namespace std;

// Function to compute Fibonacci
long long fib(int n) {
    if (n <= 1) return n;
    long long a = 0, b = 1, c;
    for (int i = 2; i <= n; ++i) {
        c = a + b;
        a = b;
        b = c;
    }
    return b;
}

// Function to compute factorial
long long factorial(int n) {
    long long res = 1;
    for (int i = 2; i <= n; ++i) res *= i;
    return res;
}

// Function to compute sum
long long sum(vector<int> nums) {
    long long s = 0;
    for (int n : nums) s += n;
    return s;
}

// Handle each client request in a new thread
void handle_client(int client_socket) {
    char buffer[1024];
    memset(buffer, 0, sizeof(buffer));
    read(client_socket, buffer, sizeof(buffer));

    string request(buffer);
    cout << "Received: " << request << endl;

    string response;

    // Parse and compute based on operation
    if (request.find("fib") != string::npos) {
        int val = stoi(request.substr(request.find(":") + 1));
        response = "{\"result\": " + to_string(fib(val)) + "}";
    }
    else if (request.find("factorial") != string::npos) {
        int val = stoi(request.substr(request.find(":") + 1));
        response = "{\"result\": " + to_string(factorial(val)) + "}";
    }
    else if (request.find("sum") != string::npos) {
        vector<int> nums;
        string numPart = request.substr(request.find("[") + 1);
        numPart = numPart.substr(0, numPart.find("]"));
        stringstream ss(numPart);
        string temp;
        while (getline(ss, temp, ',')) {
            nums.push_back(stoi(temp));
        }
        response = "{\"result\": " + to_string(sum(nums)) + "}";
    } else {
        response = "{\"error\": \"Invalid operation\"}";
    }

    send(client_socket, response.c_str(), response.size(), 0);
    cout << "Sent: " << response << endl;
    close(client_socket);
}

int main() {
    int server_socket, client_socket;
    sockaddr_in server_addr{}, client_addr{};
    socklen_t client_len = sizeof(client_addr);

    server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket < 0) {
        cerr << "Error creating socket." << endl;
        return 1;
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(5000);

    if (bind(server_socket, (struct sockaddr*)&server_addr, sizeof(server_addr)) < 0) {
        cerr << "Bind failed." << endl;
        return 1;
    }

    listen(server_socket, 5);
    cout << "Server listening on port 5000..." << endl;

    while (true) {
        client_socket = accept(server_socket, (struct sockaddr*)&client_addr, &client_len);
        if (client_socket < 0) {
            cerr << "Error accepting connection." << endl;
            continue;
        }
        cout << "Client connected!" << endl;
        thread(handle_client, client_socket).detach();
    }

    close(server_socket);
    return 0;
}
