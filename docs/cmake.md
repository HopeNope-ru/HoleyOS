# Заметки по CMake
## Build
```bash
cmake -S . -B build-debug \             
    -G Ninja \
    -DCMAKE_BUILD_TYPE=Debug \
    -DCMAKE_TOOLCHAIN_FILE="cmake/ricsv64-toolchain.cmake" \
    -Darch=riscv --log-context
```
## Toolchain
Подключение toolchain к cmake:
```bash
cmake --toolchain path/to/file
```
или
```bash
-DCMAKE_TOOLCHAIN_FILE=path/to/file
```

