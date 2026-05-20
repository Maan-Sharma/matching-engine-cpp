# High Performance Matching Engine (C++)

## Project Overview

This project is a simplified high-performance exchange matching engine written in modern C++.
It simulates the core behavior of real-world financial exchanges such as:

* NASDAQ
* NSE
* NYSE
* Binance
* CME

The engine supports:

* Limit Orders
* Market Orders
* FIFO Matching
* Partial Fills
* Trade Execution Logging
* Price-Time Priority
* Bid/Ask Order Books

This project was built to understand:

* Market Microstructure
* Exchange Architecture
* Low Latency Systems
* Quant Infrastructure
* HFT System Design

---

# Features

## Order Types

### Limit Order

Example:

```text
BUY 100 @ 250
```

Meaning:

Buy 100 shares only if price is 250 or better.

---

### Market Order

Example:

```text
BUY MARKET 100
```

Meaning:

Buy immediately at best available market price.

---

# Matching Logic

The engine follows:

## Price-Time Priority

### Buy Side

Higher price gets priority.

### Sell Side

Lower price gets priority.

### FIFO

At same price level:

Older order executes first.

---

# Core Concepts

## Partial Fill

Example:

```text
BUY 100
SELL only 40 available
```

Result:

```text
Trade = 40
Remaining BUY = 60
```

---

# Architecture

```text
                +----------------+
                | Incoming Order |
                +--------+-------+
                         |
                         v
               +------------------+
               | Matching Engine  |
               +--------+---------+
                        |
        +---------------+---------------+
        |                               |
        v                               v
+---------------+             +----------------+
|   Bid Book    |             |    Ask Book    |
+---------------+             +----------------+
        |                               |
        +---------------+---------------+
                        |
                        v
                +---------------+
                | Trade History |
                +---------------+
```

---

# Data Structures

## Buy Book

```cpp
std::map<Price, PriceLevel, std::greater<Price>>
```

Highest price first.

---

## Sell Book

```cpp
std::map<Price, PriceLevel>
```

Lowest price first.

---

## FIFO Queue

```cpp
std::deque<Order>
```

Used for price-time priority.

---

# Project Structure

```text
matching_engine/
│
├── main.cpp
├── MatchingEngine.hpp
├── MatchingEngine.cpp
├── OrderBook.hpp
├── Order.hpp
├── Trade.hpp
├── PriceLevel.hpp
├── Logger.hpp
├── Logger.cpp
├── Utils.hpp
├── Types.hpp
└── README.md
```

---

# Example Trade Output

```text
BUY_ORDER=99989 | SELL_ORDER=99936 | PRICE=255 | QTY=10
BUY_ORDER=99992 | SELL_ORDER=99936 | PRICE=255 | QTY=11
BUY_ORDER=99992 | SELL_ORDER=99941 | PRICE=255 | QTY=16
```

Meaning:

* Buyer order matched seller order
* Trades executed using FIFO priority
* Partial fills handled correctly
* Engine swept multiple liquidity levels

---

# Build Instructions

## Requirements

* GCC 13+
* C++20
* MSYS2 UCRT64 (Windows)

---

## Compile

```bash
g++ -std=c++20 main.cpp MatchingEngine.cpp Logger.cpp -o engine
```

---

## Run

```bash
./engine
```

---

# Sample Order Book

```text
================ SELL ORDERS =====================
PRICE           QUANTITY
250             120
251             90
252             40

================ BUY ORDERS ======================
PRICE           QUANTITY
249             100
248             60
247             30
```

---

.
It is the starting point of real trading infrastructure engineering.
