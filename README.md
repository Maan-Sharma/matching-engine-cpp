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

# Performance Ideas (Future Work)

## Planned Improvements

* Lock-Free Queues
* Custom Allocators
* Flat Hash Maps
* Intrusive Containers
* Multi-threaded Matching
* Network Feed Handler
* Binary Protocol Parsing
* Market Data Publisher
* Order Cancellation
* Order Modification
* Risk Engine
* Latency Benchmarking

---

# HFT Relevance

This project demonstrates concepts used in:

* High Frequency Trading
* Exchange Infrastructure
* Quantitative Trading Systems
* Market Making Engines
* Low Latency C++ Systems

---

# Key Learnings

* Order book architecture
* Price-time priority
* FIFO matching
* Market microstructure
* Low-latency design thinking
* Modern C++ data structures
* Trade execution flow

---

# Author

Man Sharma

C++ | Quant Systems | HFT Infrastructure | Low Latency Engineering

---

# GitHub Push Commands

## Initialize Git

```bash
git init
```

---

## Add Files

```bash
git add .
```

---

## Commit

```bash
git commit -m "Initial commit - High Performance Matching Engine"
```

---

## Create GitHub Repository

Create repository on GitHub:

Example:

```text
matching-engine-cpp
```

---

## Connect Repository

```bash
git remote add origin https://github.com/YOUR_USERNAME/matching-engine-cpp.git
```

---

## Push Code

```bash
git branch -M main

git push -u origin main
```

---

# Recommended Repository Names

* matching-engine-cpp
* low-latency-matching-engine
* hft-matching-engine
* exchange-engine-cpp
* quant-matching-system

---

# Recommended Future Repositories

After this project:

1. Market Data Feed Simulator
2. TCP Feed Handler
3. FIX Protocol Parser
4. Risk Engine
5. Lock-Free Queue
6. OMS (Order Management System)
7. Smart Order Router
8. Backtesting Engine
9. Strategy Engine
10. Exchange Gateway

---

# Professional GitHub Tips

## Add .gitignore

Create:

```text
.gitignore
```

Content:

```text
*.exe
*.log
*.o
*.out
build/
.vscode/
```

---

## Good Commit Messages

Examples:

```text
Implemented FIFO order matching
Added market order support
Optimized order book structure
Added trade logging system
```

---

## Good README Sections

Always include:

* Overview
* Features
* Architecture
* Build Instructions
* Example Output
* Future Work
* Tech Stack

---

# Final Goal

This project is the foundation for:

* Quant Developer Roles
* HFT Engineering
* Exchange Systems
* Low Latency Infrastructure
* Trading System Design

This is no longer a beginner project.
It is the starting point of real trading infrastructure engineering.
