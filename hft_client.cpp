#include <iostream>
#include <thread>
#include <chrono>
#include <cstring>
#include <cstdlib>
#include <deque>
#include <iomanip>
#include <csignal>
#include <unistd.h>
#include <netinet/in.h>
#include <arpa/inet.h>

using namespace std;

#define SERVER_IP "127.0.0.1"
#define SERVER_PORT 12345
#define BUFFER_SIZE 1024

// Global for stats printing on exit
struct TradeStats* globalStats = nullptr;
string* globalClientName = nullptr;

struct TradeStats {
    int totalPricesReceived = 0;
    int totalBuyOrders = 0;
    int totalSellOrders = 0;
    int totalPricesIgnored = 0;
    int totalOrdersAccepted = 0;
    int totalOrdersRejected = 0;
    
    int getTotalOrders() const { return totalBuyOrders + totalSellOrders; }
    double getSuccessRate() const { 
        return getTotalOrders() > 0 ? (100.0 * totalOrdersAccepted) / getTotalOrders() : 0.0;
    }
};

void printClientStats() {
    if (globalStats && globalClientName) {
        cout << "\n" << string(50, '=') << endl;
        cout << "📊 TRADE STATISTICS FOR " << *globalClientName << endl;
        cout << string(50, '=') << endl;
        cout << "Total Prices Received: " << globalStats->totalPricesReceived << endl;
        cout << "Total BUY Orders:      " << globalStats->totalBuyOrders << endl;
        cout << "Total SELL Orders:     " << globalStats->totalSellOrders << endl;
        cout << "Total Orders Sent:     " << globalStats->getTotalOrders() << endl;
        cout << "Orders Accepted:       " << globalStats->totalOrdersAccepted << endl;
        cout << "Orders Rejected:       " << globalStats->totalOrdersRejected << endl;
        cout << "Prices Ignored:        " << globalStats->totalPricesIgnored << endl;
        cout << "Success Rate:          " << fixed << setprecision(2) << globalStats->getSuccessRate() << "%" << endl;
        cout << string(50, '=') << "\n" << endl;
    }
}

void clientSignalHandler(int signal) {
    if (signal == SIGINT) {
        cout << "\n\n⚠️  Client interrupted..." << endl;
        printClientStats();
        exit(0);
    }
}

void receiveAndRespond(int socketFd, const string& name) {
    char buffer[BUFFER_SIZE];
    deque<float> priceHistory;
    TradeStats stats;
    
    // Set global pointers for signal handler
    globalStats = &stats;
    globalClientName = (string*)&name;

    // Send client name
    send(socketFd, name.c_str(), name.size(), 0);

    while (true) {
        memset(buffer, 0, BUFFER_SIZE);
        int bytesReceived = recv(socketFd, buffer, BUFFER_SIZE - 1, 0);
        if (bytesReceived <= 0) {
            cerr << "Server closed connection or error occurred." << endl;
            break;
        }

        string data(buffer);
        size_t commaPos = data.find(',');
        if (commaPos == string::npos) {
            cerr << "Invalid message format received: " << data << endl;
            continue;
        }
        
        // Check if this is a confirmation message or price message
        string prefix = data.substr(0, commaPos);
        
        // Handle confirmations and rejections
        if (prefix == "ORDER_ACCEPTED") {
            int acceptedPriceId = stoi(data.substr(commaPos + 1));
            stats.totalOrdersAccepted++;
            cout << "✨ ORDER ACCEPTED for price ID: " << acceptedPriceId << endl;
            continue;
        } else if (prefix == "ORDER_REJECTED") {
            int rejectedPriceId = stoi(data.substr(commaPos + 1));
            stats.totalOrdersRejected++;
            cout << "❌ ORDER REJECTED for price ID: " << rejectedPriceId << " (another client was faster)" << endl;
            continue;
        }
        
        // Otherwise, it's a price message
        int priceId = stoi(prefix);
        float price = stof(data.substr(commaPos + 1));

        priceHistory.push_back(price);
        if (priceHistory.size() > 3){
            priceHistory.pop_front();
        }
        stats.totalPricesReceived++;
        cout << "📥 Received price ID: " << priceId << ", Value: " << price << endl;

        
        if (priceHistory.size() == 3){
            // Simulate reaction delay
            this_thread::sleep_for(chrono::milliseconds(10 + rand() % 50));
        
            float a = priceHistory[0];
            float b = priceHistory[1];
            float c = priceHistory[2];

            bool up = (a < b) && (b < c);
            bool down = (a > b) && (b > c);

            if (up){
                // Send BUY order
                string order = "BUY," + to_string(priceId);
                send(socketFd, order.c_str(), order.length(), 0);
                stats.totalBuyOrders++;
                cout << "✅ Momentum UP! Sending BUY order for price ID " << priceId << endl;
            } else if (down){
                // Send SELL order
                string order = "SELL," + to_string(priceId);
                send(socketFd, order.c_str(), order.length(), 0);
                stats.totalSellOrders++;
                cout << "✅ Momentum DOWN! Sending SELL order for price ID " << priceId << endl;
            } else {
                stats.totalPricesIgnored++;
                cout << "⏸️ No momentum. Ignoring price ID " << priceId << endl;
            }
        }
    }
    
    // Print final statistics using the helper function
    printClientStats();
    
    // Clean up global pointers
    globalStats = nullptr;
    globalClientName = nullptr;
    
    close(socketFd);
}

int main() {
    srand(time(nullptr));
    
    // Register signal handler for Ctrl+C
    signal(SIGINT, clientSignalHandler);

    string name;
    cout << "Enter your client name: ";
    getline(cin, name);

    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        cerr << "Socket creation failed!" << endl;
        return 1;
    }

    sockaddr_in serverAddr{};
    serverAddr.sin_family = AF_INET;
    serverAddr.sin_port = htons(SERVER_PORT);
    inet_pton(AF_INET, SERVER_IP, &serverAddr.sin_addr);

    if (connect(sock, (sockaddr*)&serverAddr, sizeof(serverAddr)) < 0) {
        cerr << "Connection to server failed!" << endl;
        return 1;
    }

    cout << "✅ Connected to server at " << SERVER_IP << ":" << SERVER_PORT << endl;
    receiveAndRespond(sock, name);
    return 0;
}
