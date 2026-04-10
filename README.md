# Phase 2: Momentum-Based Smart Order Client

A high-frequency trading (HFT) simulator that demonstrates momentum-based price movement detection and automated order execution.

## Overview

This project implements a client-server architecture where:
- **Server** broadcasts streaming price quotes every 5 seconds
- **Client** receives prices, detects momentum patterns, and sends BUY/SELL orders
- **Competition** is built-in: only the first client to respond wins each price

## Features

✅ Real-time price streaming over TCP sockets  
✅ Momentum detection using 3-price trend analysis  
✅ Automatic BUY orders on uptrend momentum  
✅ Automatic SELL orders on downtrend momentum  
✅ Reaction delay simulation (10-60ms)  
✅ Multi-client support with latency tracking  

## Compilation

```bash
# Compile server (requires pthread)
g++ -std=c++20 hft_server.cpp -o hft_server -pthread

# Compile client
g++ -std=c++20 hft_client.cpp -o hft_client
```

## Usage

### Terminal 1: Start the Server
```bash
./hft_server
```

Expected output:
```
🚀 Server is listening on 127.0.0.1:12345
📢 Sent price ID 0 with value 105.6
📢 Sent price ID 1 with value 108.3
📢 Sent price ID 2 with value 110.1
🎯 FastTrader sent BUY for price ID 2 after 45 ms
```

### Terminal 2+: Start Client(s)
```bash
./hft_client
```

Enter a client name when prompted:
```
Enter your client name: FastTrader
✅ Connected to server at 127.0.0.1:12345
📥 Received price ID: 0, Value: 105.6
📥 Received price ID: 1, Value: 108.3
📥 Received price ID: 2, Value: 110.1
✅ Momentum UP! Sending BUY order for price ID 2
```

## How It Works

1. **Price Reception**: Client receives `<price_id>,<price_value>` from server
2. **History Tracking**: Maintains a deque of last 3 prices
3. **Momentum Detection**: Analyzes trend (strictly up/down)
4. **Order Execution**: Sends BUY (uptrend) or SELL (downtrend) when momentum detected
5. **Latency Measurement**: Server tracks reaction time for each order

See [strategy.md](strategy.md) for detailed momentum strategy explanation.

## Project Structure

```
├── hft_server.cpp       # Server implementation
├── hft_client.cpp       # Client with momentum strategy
├── README.md            # This file
└── strategy.md          # Strategy explanation
```

## Key Implementation Details

### Momentum Detection
```cpp
float a = priceHistory[0];  // Oldest price
float b = priceHistory[1];  // Middle price
float c = priceHistory[2];  // Latest price

bool up = (a < b) && (b < c);      // Strictly increasing
bool down = (a > b) && (b > c);    // Strictly decreasing
```

### Order Format
- **BUY order**: `BUY,<price_id>`
- **SELL order**: `SELL,<price_id>`

### Reaction Delay
Random delay between 10-60ms simulates realistic trading latency:
```cpp
this_thread::sleep_for(chrono::milliseconds(10 + rand() % 50));
```

## Performance Metrics

The server tracks and displays:
- **Action type**: BUY or SELL (parsed from client order)
- **Order reception latency**: Time from price broadcast to order receipt
- **Client names**: Who submitted each order
- **Price IDs**: Which prices were successfully captured

Server output example:
```
🎯 FastTrader sent BUY for price ID 5 after 32 ms
🎯 SlowTrader sent SELL for price ID 8 after 58 ms
```

## Notes

- Only the **first client** to submit an order for a price wins it
- No momentum = no order sent (capital preservation)
- Prices are random floats between 100.0 and 200.0
- Server broadcasts every 5 seconds regardless of client activity