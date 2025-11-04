#include <iostream>
#include <string>
#include <vector>
#include <sstream>
#include <cstring>
#include <arpa/inet.h>
#include <unistd.h>

using namespace std;

int main(int argc, char* argv[]) {
    if (argc < 3) {
        cerr << "Usage: ./client <operation> <values...>\n";
        return 1;
    }

    string operation = argv[1];
    string message;

    // Build a simple JSON-like message
    if (operation == "fib" || operation == "factorial") {
        message = "{\"operation\":\"" + operation + "\",\"value\":" + argv[2] + "}";
    } 
    else if (operation == "sum") {
        vector<string> nums;
        for (int i = 2; i < argc; ++i) nums.push_back(argv[i]);
        string joined;
        for (int i = 0; i < nums.size(); ++i) {
            joined += nums[i];
            if (i != nums.size() - 1) joined += ",";
        }
        message = "{\"operation\":\"sum\",\"values\":[" + joined + "]}";
    } 
    else {
        cerr << "Unsupported operation.\n";
        return 1;
    }

    int client_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (client_socket < 0) {
        cerr << "Error creating socket.\n";
        return 1;
    }

    sockaddr_in server_addr{};
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(5000);
    inet_pton(AF_INET, "127.0.0.1", &server_addr.sin_addr);

    // Connect to server
    if (connect(client_socket, (struct sockaddr*)&server_addr, sizeof(server_addr)) < 0) {
        cerr << "Connection failed.\n";
        return 1;
    }

    // Send and receive
    send(client_socket, message.c_str(), message.size(), 0);
    cout << "Sent: " << message << endl;

    char buffer[1024] = {0};
    read(client_socket, buffer, sizeof(buffer));
    cout << "Response: " << buffer << endl;

    close(client_socket);
    return 0;
}

