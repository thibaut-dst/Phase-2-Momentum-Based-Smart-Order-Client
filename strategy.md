# Momentum-Based Trading Strategy

## Strategy Overview

The momentum-based strategy detects price trends by analyzing the last three consecutive prices. It only trades when there is clear, sustained directional momentum: strictly increasing prices (uptrend) trigger a BUY order, while strictly decreasing prices (downtrend) trigger a SELL order. This approach avoids false signals from random fluctuations and preserves capital by refusing to trade when prices are flat or oscillating.

## Implementation Details

The strategy uses a `std::deque<float>` to maintain a rolling 3-price window. Momentum is detected via strict inequality tests: `(a < b) && (b < c)` for uptrends and `(a > b) && (b > c)` for downtrends. A random reaction delay of 10-60ms simulates realistic latency, while the server tracks latency from price broadcast to order receipt. Only the first client to submit an order wins the opportunity, incentivizing fast decision-making and accurate momentum detection.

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
