# Заметки по CMake
## Build
```bash
cmake -S . -B build-debug \             
    -G Ninja \
    -DCMAKE_BUILD_TYPE=Debug \
    -DCMAKE_TOOLCHAIN_FILE="cmake/ricsv64-toolchain.cmake" \
    -Darch=riscv --log-context
```

Описание флагов:
- -G выбор сборки
- -DCMAKE_BUILD_TYPE тип сборки - Debug, Release, RelWithDebInfo, MinSizeRel
- -DCMAKE_TOOLCHAIN_FILE какими инструментами будет собираться проект. Сейчас
имеется только [riscv](./cmake/ricsv64-toolchain.cmake)
- -Darch определенная переменная в CML и отвечает за архитектуру, от нее будет зависеть
выбор toolchain, команды запуска, флаги компиляции.
- --log-context даст доп. информацию где исполняется cmake во время сборки проекта

## Запуск ОС
Запуск ОС в режиме отладки
```bash
cmake --build <target-build> --target debug
```
Запуск ОС в обычном режиме
```bash
cmake --build <target-build> --target run
```
Описание того, какие команды используются при запуске находятся
в [cmake-file](./cmake/command-runner-build.cmake)

## Toolchain
Подключение toolchain к cmake:
```bash
cmake --toolchain path/to/file
```
или
```bash
-DCMAKE_TOOLCHAIN_FILE=path/to/file
```

# Ninja
Запуск сборки
```bash
ninja -C <target-build> -v
```
target-build указывается тот, который был в сборке проекта [build](##duild)
