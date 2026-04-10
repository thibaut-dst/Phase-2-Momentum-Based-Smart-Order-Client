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
🎯 SlowTrader sent SELL for price ID 3 after 52 ms (rejected - already hit)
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
✨ ORDER ACCEPTED for price ID: 2
📥 Received price ID: 3, Value: 115.5
```

### Multi-Client Scenario
When multiple clients compete for the same price:
```
Client 1 (FastTrader):
✅ Momentum UP! Sending BUY order for price ID 5
✨ ORDER ACCEPTED for price ID: 5

Client 2 (SlowTrader):
✅ Momentum UP! Sending BUY order for price ID 5
❌ ORDER REJECTED for price ID: 5 (another client was faster)
```

## How It Works

1. **Price Reception**: Client receives `<price_id>,<price_value>` from server
2. **History Tracking**: Maintains a deque of last 3 prices
3. **Momentum Detection**: Analyzes trend (strictly up/down)
4. **Order Execution**: Sends `BUY,<price_id>` or `SELL,<price_id>` when momentum detected
5. **Order Processing**: Server checks if price is already hit
   - ✅ If first: Sends `ORDER_ACCEPTED,<price_id>` confirmation
   - ❌ If already hit: Sends `ORDER_REJECTED,<price_id>` to losing client
6. **Client Feedback**: Client receives confirmation and displays outcome
7. **Latency Measurement**: Server tracks reaction time for each successful order
8. **Statistics**: Both client and server track and display detailed performance metrics

See [strategy.md](strategy.md) for detailed momentum strategy explanation.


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

### Order Confirmation Messages

Clients receive real-time feedback on their orders:
- **`ORDER_ACCEPTED,<price_id>`** — Your order won! You were the fastest to respond
- **`ORDER_REJECTED,<price_id>`** — Another client was faster; this price is no longer available

## Performance Metrics & Statistics

Both server and client automatically track and display detailed statistics. Statistics are printed:
- **On graceful shutdown**: Press Ctrl+C anytime to shutdown and view final statistics
- **On disconnect**: Client prints stats when connection closes

### Server Statistics
When the server shuts down (Ctrl+C), it prints aggregate statistics for all connected clients:

```
^C

⚠️  Server shutting down...

======================================================================
📊 AGGREGATE SERVER STATISTICS
======================================================================
Total Clients Connected:  2
Total Orders Executed:    15
Total BUY Orders:         9
Total SELL Orders:        6
Total Prices Broadcast:   6
======================================================================
```

The server also tracks per-client statistics:
- **Total hits**: Successful orders
- **BUY vs SELL breakdown**: Order type distribution
- **Latency metrics**: Average, min, and max latency in milliseconds

Per-client output example:
```
🎯 FastTrader sent BUY for price ID 5 after 32 ms
🎯 SlowTrader sent SELL for price ID 8 after 58 ms

============================================================
📊 SERVER STATS FOR CLIENT: FastTrader
============================================================
Total Hits:            20
Total BUY Orders:      12
Total SELL Orders:     8
Average Latency:       38.45 ms
Min Latency:           12 ms
Max Latency:           59 ms
============================================================
```

### Client Statistics
When a client shuts down (Ctrl+C) or loses connection, it prints individual statistics:

```
^C

⚠️  Client interrupted...

==================================================
📊 TRADE STATISTICS FOR FastTrader
==================================================
Total Prices Received: 42
Total BUY Orders:      12
Total SELL Orders:     8
Total Orders Sent:     20
Orders Accepted:       18
Orders Rejected:       2
Prices Ignored:        22
Success Rate:          90.00%
==================================================
```

Client tracks:
- **Total prices received**: All prices from server
- **Total orders sent**: BUY and SELL breakdown
- **Orders accepted**: Server confirmed your order was first
- **Orders rejected**: Another client won this price
- **Prices ignored**: Prices with no momentum detected (capital preservation)
- **Success rate**: Percentage of orders that were accepted by server (orders accepted / orders sent)

## Notes

- Only the **first client** to submit an order for a price wins it
- No momentum = no order sent (capital preservation)
- Prices are random floats between 100.0 and 200.0
- Server broadcasts every 5 seconds regardless of client activity
- Press Ctrl+C anytime to gracefully shutdown and view final statistics