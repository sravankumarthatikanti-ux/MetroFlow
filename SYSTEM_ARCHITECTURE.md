# MetroFlow System Architecture

## Target architecture

MetroFlow is a modular monolith organized by responsibility:

```text
apps/web          React user interface and live event client
apps/api          TypeScript REST API, WebSocket gateway, and orchestration
packages/contracts Shared request, response, and event schemas
engine/cpp        C++20 DSA and simulation operations behind a documented CLI/JSON boundary
database          PostgreSQL migrations and seed scenarios
docs              API, data, algorithms, operations, and testing guides
```

The API owns validated application workflows and persistence. PostgreSQL is the durable source of records. The C++ engine owns required custom data structures and algorithm operations; the API calls it through a versioned JSON-lines process interface with explicit input and output schemas. The simulation service owns one serialized simulation loop, uses simulation time independently from wall-clock time, and broadcasts committed state changes. The frontend renders API and socket state and does not reimplement DSA algorithms.

## Runtime boundaries

1. Browser requests use versioned REST endpoints and receive consistent JSON errors.
2. The API validates requests and coordinates services and database transactions.
3. Parking allocation locks or conditionally updates an available slot within a transaction and enforces one active session per slot and vehicle.
4. Simulation mutations are serialized by a single server-owned scheduler. Signal transitions are validated before vehicle movement; emergency preemption follows safe transition rules.
5. Engine requests use a documented JSON-lines interface, with invalid input and engine failures propagated as API errors.
6. WebSocket clients receive validated events, can reconnect, and recover through an authoritative state snapshot.

## Current implementation

The first milestone provides `GET /api/v1/health`, a consistent JSON 404 response, and Node's built-in HTTP server. It has no database, UI, simulation, C++ process, or WebSocket integration yet. Express and other external packages could not be installed during initial environment inspection because npm registry access did not return.

## Incremental delivery plan

1. **Foundation:** repository layout, architecture and requirements documents, API health route, error envelope, and runnable tests. (Started.)
2. **Engine contract and DSA core:** define JSON-lines schemas, CMake targets, GoogleTest harness, then implement and verify modules in syllabus order. Requires a C++20 compiler and CMake.
3. **Persistence and domain API:** migrations and repositories for vehicles, roads, intersections, signals, parking, and event history; validate concurrent booking behavior.
4. **Simulation:** deterministic clock, road/intersection state machine, vehicle movement, emergency queue, congestion measurements, and Socket.IO event recovery.
5. **Frontend:** dashboard and the requested pages, driven by API and socket state, with DSA visuals sourced from engine traces.
6. **Verification and operations:** integration/performance tests, Docker Compose, CI, Windows setup, and complete documentation.

Each milestone must report implemented scope and test results separately from remaining work. External traffic data must never be implied by simulation data.
