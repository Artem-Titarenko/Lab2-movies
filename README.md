# Лабораторна № 2 — каталог фільмотеки, варіант 1
Автор: Тітаренко Артем.

C++17, CMake 3.16+, GCC або Clang. doctest 2.4.11 додано до проєкту.

## Збирання та тести (Linux / WSL)
```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Debug
cmake --build build -j2
ctest --test-dir build --output-on-failure
./build/movie_demo
```
У середовищі з ptrace LeakSanitizer не працює. Лише в такому разі:
```sh
ASAN_OPTIONS=detect_leaks=0 ctest --test-dir build --output-on-failure
ASAN_OPTIONS=detect_leaks=0 ./build/movie_demo
```
AddressSanitizer і UndefinedBehaviorSanitizer залишаються активними.
В інших середовищах використовуйте звичайну команду ctest.
За потреби вимкнути всі санітайзери: -DENABLE_SANITIZERS=OFF.
У MSVC CMake застосовує /W4 /utf-8; санітайзери цієї конфігурації
передбачені для GCC/Clang. Для такого ж запуску на Windows зручно WSL.

## Склад
- src/movie.h, src/movie.cpp — клас Movie.
- src/main.cpp — демонстрація роботи.
- tests/movie_test.cpp — 18 тестів doctest, окремо зареєстрованих у CTest.
- docs/lab02_design.md — операції, поля, інваріант і пояснення.
- docs/ctest_output.txt — фактичний вивід тестів.
- docs/demo_output.txt — вивід демонстрації.
- docs/verification.txt — додаткові перевірки компіляції.
- docs/commit.txt — повний хеш локального коміту вихідного коду.
- lab02.bundle — локальна гілка lab02 з історією Git.

## Репозиторій для здачі
Якщо вже є репозиторій першої лабораторної, створіть у ньому гілку
lab02, перенесіть файли, узгодьте CMake з попередньою роботою,
виконайте тести, зробіть коміт і push. У звіті вкажіть URL свого коміту.
Цей підготовлений проєкт не опублікований у віддалений репозиторій.

Окремий локальний репозиторій можна відновити з комплектного bundle:
```sh
git clone lab02.bundle lab02_repository
```
Звіт оформлено як короткий опис виконаної роботи.
