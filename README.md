# MetroFlow

MetroFlow is an in-progress smart-city traffic and parking simulation and Advanced Data Structures project. Its target architecture and staged delivery plan are in [SYSTEM_ARCHITECTURE.md](SYSTEM_ARCHITECTURE.md); requirements and acceptance status are in [PROJECT_REQUIREMENTS.md](PROJECT_REQUIREMENTS.md).

## Current milestone: API health and C++ DSA foundation

The API currently provides a versioned health endpoint and consistent error responses using Node.js built-in HTTP and test modules. A standalone C++20 engine foundation now contains a custom string hash table using FNV-1a hashing and separate chaining. The other syllabus algorithms and the application integration are still incomplete.

### Implemented and verified

- The CMake/Ninja C++ build succeeds with `cmake --build build`.
- The CTest smoke test passes: **1/1**.
- The API test suite passes: `npm test`, **3/3**.
- The C++ hash-table foundation supports insertion, lookup, update, deletion, collision chains, and move ownership checks.

In PowerShell, the UCRT64 runtime directory must be on PATH to run CTest or the Windows smoke-test executable:

```powershell
$env:Path = "C:\msys64\ucrt64\bin;$env:Path"
ctest --test-dir build --output-on-failure
.\build\engine\metroflow_engine_smoke_test.exe
```

GoogleTest is not installed in the current environment, so its test suite has not been built or run.

### Planned or incomplete

- The remaining algorithms in module 1 and all implementations for modules 2–10.
- Express APIs, persistent PostgreSQL storage, Socket.IO updates, traffic/parking simulation, and the React frontend.
- Docker, CI, and the broader integration and performance test suites.

### Prerequisites

- Node.js 24 or newer
- npm

### Run locally

```powershell
npm test
npm run dev
```

The API listens on `http://127.0.0.1:3001` by default. `PORT` can select another port from 0 through 65535. The health route is `GET /api/v1/health`.

## Data provenance

The health response reports process/API health only. It does not report traffic metrics or claim a simulation is running. Future generated traffic must be labeled as simulated, distinct from external real-world feeds.
