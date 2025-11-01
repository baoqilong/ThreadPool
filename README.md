# ThreadPool

This folder contains a simple C++17 thread pool implementation, an example and unit tests using Google Test.

Build & run (requires CMake >= 3.14 and a network connection to fetch GoogleTest):

```bash
# from repo root
cmake -S ThreadPool -B ThreadPool/build -DCMAKE_BUILD_TYPE=Release
cmake --build ThreadPool/build -j
# run example
./ThreadPool/build/example
# run tests
ctest --test-dir ThreadPool/build --output-on-failure
```

Files:
- `include/ThreadPool.h` - header with Doxygen-style documentation
- `ThreadPool.cpp` - implementation
- `example/main.cpp` - minimal usage example
- `tests/test_threadpool.cpp` - Google Test unit tests
- `CMakeLists.txt` - build configuration

Notes:
- `enqueue` will throw `std::runtime_error` if called after the pool is stopped (during/after destruction).
- Task exceptions propagate through the returned `std::future`.
# ThreadPool
