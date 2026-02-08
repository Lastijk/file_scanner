Обзор
-cmake-build-debug-mingw - готовый проект, .dll и .exe файлы для использования лежат в директории bin
-src - папка с кодом проекта
-test_data - папка для тестирования запуска программы
-tests - папка с gtest unit-тестами

Сборка (CLion + встроенный MinGW)
1. Откройте проект в CLion.
2. Выберите toolchain MinGW (встроенный в CLion) для профиля "Debug-MinGW".
3. Соберите `scanner`.

Сборка из консоли (без IDE)

MSYS2 MinGW (рекомендуется)
```bash
# В оболочке MSYS2 MinGW64
pacman -S --needed mingw-w64-x86_64-toolchain cmake ninja
cd /c/Main/untitled
cmake -S . -B build-mingw -G Ninja
cmake --build build-mingw --target scanner -j
# Запуск в тестовой директории
cd build-mingw/bin
./scanner --base ../../test_data/malicious_hashes.csv --log ../../test_data/scan_log.txt --path ../../test_data
```

Вывод
- В конце работы в консоль выводится:
  - количество обработанных файлов, число «вредоносных», число ошибок, затраченное время (мс)
- Лог‑файл (дозапись):
  - `путь;md5;вердикт`

Тесты
- Цель: `scanner_tests`
- В CLion: запуск через CTest
- Из консоли:

MSYS2 MinGW
```bash
cmake --build build-mingw --target scanner_tests -j
cd build-mingw
ctest --output-on-failure
# или напрямую:
bin/scanner_tests
```