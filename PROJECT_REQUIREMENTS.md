# MetroFlow Project Requirements

## Product scope

MetroFlow is a smart-city traffic and parking simulation for an Advanced Data Structures project. Simulated events and measurements must be identified as simulated; external city traffic is out of scope unless a real provider is configured and documented.

The target system includes vehicle and road management, signal-controlled intersections, safe emergency priority, traffic analysis, parking allocation, a live dashboard, and an educational DSA laboratory. Dashboard values must come from persisted application state or simulation calculations.

## Required engineering stack

- React, TypeScript, Vite, Tailwind CSS, Recharts, and a map visualization library.
- Node.js, Express, REST APIs, and Socket.IO.
- A modular C++20 engine built with CMake; required syllabus algorithms are custom implementations, not STL substitutes.
- PostgreSQL with migrations, constraints, indexes, and transactions.
- GoogleTest, Vitest, API and integration tests, Docker Compose, and GitHub Actions.

The current environment has Node.js 24, npm, MSYS2 UCRT64 GCC/G++ 16.2.0, CMake 4.5.2, and Ninja 1.13.2. The C++20 foundation builds with CMake/Ninja, and its dependency-free CTest smoke test passes (1/1). The API test suite passes (3/3). The API currently uses Node's built-in HTTP and test modules; Express, the frontend, PostgreSQL, Docker, and the full application integrations remain planned or incomplete. GoogleTest is not installed, so its test suite has not been built or run.

## Acceptance checklist

- [ ] All ten DSA modules implemented in C++ and covered by GoogleTest.
- [ ] Deterministic, server-authoritative traffic simulation with valid signals and emergency handling.
- [ ] Transaction-safe parking allocation with duplicate prevention.
- [ ] PostgreSQL schema, migrations, and persistence integration.
- [ ] REST API and Socket.IO live updates.
- [ ] Responsive dashboard, management pages, and C++-backed DSA visualizer.
- [ ] Frontend, backend, engine, and integration test suites pass.
- [ ] Docker development setup and CI build/test workflow work.
- [x] Initial C++20 hash-table foundation builds with CMake and passes its dependency-free CTest smoke test.
- [x] Initial API health and consistent not-found responses have automated tests.

## Current implementation status

The repository has an API health slice and a standalone C++20 hash-table foundation. The hash table is one implemented part of module 1; it does not mean that all ten DSA modules are complete. The traffic simulation, persistent storage, frontend, live updates, and deployment features remain incomplete.
