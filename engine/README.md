# MetroFlow C++20 DSA Engine

The engine is a standalone C++20 static library. `MetroFlow::DSA` is its CMake target; it does not link to or change the Node API.

## Configure, build, and test on Windows

From PowerShell, make the MSYS2 UCRT64 tools visible in the current terminal and use Ninja:

```powershell
$env:Path = "C:\msys64\ucrt64\bin;$env:Path"
cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Debug
cmake --build build
ctest --test-dir build --output-on-failure
```

The root CMake project always builds a dependency-free CTest smoke test. If a CMake package for GoogleTest is already available, CMake also builds and discovers the GoogleTest suite. GoogleTest is not downloaded automatically.

## Syllabus modules

1. Hashing, sliding window, and two pointers.
2. Singly, doubly, and circular linked lists.
3. Linked-list algorithms.
4. Stacks and expression algorithms.
5. Monotonic stacks and queues.
6. Binary trees and traversals.
7. Binary search trees.
8. AVL and Red-Black trees.
9. Min-heaps and max-heaps.
10. Priority queues and heap sort.

Only a separate-chaining string hash table is implemented in the foundation milestone. Every other module folder documents its planned scope and remains unimplemented.
