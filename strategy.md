# Momentum-Based Trading Strategy

## Strategy Overview

The momentum-based strategy implemented in this HFT client detects price trends by analyzing the last three consecutive price observations. The core principle is simple yet effective: **only trade when there is clear, sustained directional momentum**. The strategy looks for strictly monotonic price movements—either strictly increasing (uptrend) or strictly decreasing (downtrend)—over a 3-price window. When an uptrend is detected (price₀ < price₁ < price₂), the client immediately sends a BUY order; conversely, when a downtrend is detected (price₀ > price₁ > price₂), a SELL order is sent. This approach has two critical advantages: it avoids false signals from random price fluctuations by requiring sustained momentum rather than reacting to single-price movements, and it minimizes losses by refusing to trade when prices are flat or oscillating, thus preserving capital for high-confidence opportunities.

## Implementation Details

The strategy uses a `std::deque<float>` to maintain a rolling window of the last three prices, which is efficiently updated each time a new price arrives from the server. The momentum detection logic applies a strict inequality test: for an uptrend, we verify that `(a < b) && (b < c)`, and for a downtrend, `(a > b) && (b > c)`. The client only makes a trading decision once three prices have been collected, ensuring we have sufficient data to detect meaningful momentum. Additionally, a random reaction delay of 10-60 milliseconds is introduced to simulate realistic market conditions and network latency. The server measures the total latency from price broadcast to order reception, and only the first client to submit an order wins the opportunity to execute at that price. This competitive environment incentivizes low-latency decision-making while rewarding consistent momentum detection accuracy.

## Trading Signals

| Price Pattern | Signal | Action | Rationale |
|---|---|---|---|
| Strictly UP: a < b < c | Bullish momentum | Send BUY | Prices rising consistently |
| Strictly DOWN: a > b > c | Bearish momentum | Send SELL | Prices falling consistently |
| Flat or oscillating | No signal | Hold/ignore | Avoid whipsaw losses |

## Key Advantages

1. **Capital Preservation**: No trades on flat or uncertain prices reduces losing positions
2. **Clear Entry Signals**: Strict momentum requirement filters out noise
3. **Scalability**: Simple logic works with multiple competing clients
4. **Latency Efficiency**: Fast detection-to-execution window (~10-60ms) captures momentum windows before reversals
