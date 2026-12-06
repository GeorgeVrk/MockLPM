# MockLPM — Liquidity Provider & Market Execution Simulator

A C++-based simulation of a Liquidity Provider Management (LPM) system, designed to replicate core components of a multi-provider trading infrastructure.

MockLPM simulates market data arriving from multiple Liquidity Providers (LPs), normalizes incoming quotes into a unified data structure, and progressively builds towards a complete market execution and analytics platform.

The project explores market data processing, liquidity aggregation, order routing, execution quality, quantitative analytics, and distributed systems.

---

## Project Roadmap

### Phase 1 — C++ Market Simulation Engine
**Status: 🟡 Functionally Complete | Automated Testing Pending**

Build the foundation of the market simulation engine.

- [x] Create simulated Liquidity Providers.
- [x] Generate bid/ask quotes.
- [x] Implement a unified quote structure.
- [x] Normalize incoming market data.
- [x] Calculate spreads and executable prices.
- [x] Store historical quote snapshots.
- [ ] Implement automated unit tests.

**Deliverable:** A standalone C++ application capable of simulating multiple Liquidity Providers and aggregating their market quotes.

### Phase 2 — Order Execution & Smart Routing
**Status: ⚪ Planned**

Introduce order management and execution logic to simulate how trading systems interact with aggregated liquidity.

- [ ] Implement market and limit orders.
- [ ] Develop a Smart Order Router (SOR).
- [ ] Introduce volume constraints and partial fills.
- [ ] Simulate execution latency, slippage, and rejections.
- [ ] Calculate execution prices and transaction costs.
- [ ] Evaluate routing decisions across multiple LPs.

**Deliverable:** An execution simulator capable of processing orders across multiple liquidity providers and measuring execution outcomes.

### Phase 3 — Database & Application API
**Status: ⚪ Planned**

Introduce persistence and communication layers to transform the standalone engine into an application.

- [ ] Design PostgreSQL schemas.
- [ ] Persist market quotes, orders, and executions.
- [ ] Expose engine functionality through an application API.
- [ ] Introduce gRPC communication between Python and C++.
- [ ] Implement historical data retrieval.

**Deliverable:** An application backend capable of submitting orders, retrieving market data, and accessing execution history.

### Phase 4 — Frontend Trading Terminal
**Status: ⚪ Planned**

Develop an interactive interface for monitoring market liquidity and managing simulated trading activity.

- [ ] LP configuration and management.
- [ ] Live simulated quote tables.
- [ ] Order submission interface.
- [ ] Execution history and order monitoring.
- [ ] Spread and liquidity visualisation.
- [ ] Provider comparison views.

**Deliverable:** An interactive trading infrastructure dashboard for monitoring liquidity providers and simulated executions.

### Phase 5 — Python Quantitative Analytics
**Status: ⚪ Planned**

Introduce quantitative analysis to evaluate liquidity conditions, execution quality, and routing performance.

- [ ] Compare LP execution quality.
- [ ] Calculate average slippage.
- [ ] Analyse spread distributions.
- [ ] Measure fill and rejection rates.
- [ ] Analyse volatility and liquidity.
- [ ] Compare alternative routing algorithms.
- [ ] Develop quantitative research notebooks.

**Deliverable:** A quantitative research environment and analytics dashboard for evaluating market quality and execution performance.

### Phase 6 — Performance & Distributed Systems
**Status: ⚪ Planned**

Extend the system towards higher throughput, scalability, and resilience.

- [ ] Introduce multithreaded quote processing.
- [ ] Implement asynchronous network communication.
- [ ] Benchmark throughput and processing latency.
- [ ] Evaluate Kafka for event streaming where justified.
- [ ] Introduce ClickHouse for historical market data.
- [ ] Implement fault injection and recovery testing.
- [ ] Document performance benchmarks.

**Deliverable:** A benchmarked, scalable, and more resilient market simulation system.

---

## Technology Stack

| Component | Technology |
|---|---|
| Core Engine | C++ |
| Database | PostgreSQL |
| Backend Communication | gRPC |
| Quantitative Analytics | Python |
| Data Visualisation | TBD |
| Frontend | TBD |
| Event Streaming | Kafka (planned) |
| Analytical Storage | ClickHouse (planned) |

---

## Project Objectives

MockLPM is intended to explore the engineering principles behind modern trading infrastructure, including:

- Market data aggregation and normalization.
- Liquidity provider integration.
- Bid/ask pricing and spread calculations.
- Smart order routing and execution optimization.
- Transaction cost and slippage analysis.
- Quantitative evaluation of execution quality.
- High-performance data processing and distributed communication.

The long-term objective is to develop a modular simulation platform that combines low-level C++ systems engineering with Python-based quantitative research.

---

## Development Approach

The project is being developed incrementally, with each phase building on the previous one.

The initial focus is correctness and modularity. Performance optimization, concurrency, and distributed infrastructure will be introduced when the system's requirements justify them.

