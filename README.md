Вимоги

Компілятор із підтримкою C++23: GCC 14+ або Clang 18+ (Linux, macOS, Windows через WSL або MinGW).

Збирання та запуск

Перевірка коректності (генератор Коллаца й обхід дерева двома способами):

bash
g++     -std=c++23 -Wall -Wextra -fsanitize=address,undefined main.cpp -o main_gcc   && ./main_gcc
clang++ -std=c++23 -Wall -Wextra -fsanitize=address,undefined main.cpp -o main_clang && ./main_clang

Порівняння часу обходу дерева з 10⁶ вузлів:

bash
g++     -std=c++23 -O2 -Wall -Wextra bench.cpp -o bench_gcc   && ./bench_gcc
clang++ -std=c++23 -O2 -Wall -Wextra bench.cpp -o bench_clang && ./bench_clang

Примітки:

Якщо компілятор не знає -std=c++23, використайте -std=c++2b.
Санітайзери підтримуються не всюди (наприклад, у MinGW на Windows їх немає). Тоді приберіть -fsanitize=address,undefined — код від цього не залежить.
Якщо Clang не знаходить бібліотеки санітайзерів, їх треба доставити окремо (на Ubuntu: sudo apt install libclang-rt-<версія>-dev).