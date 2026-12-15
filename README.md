## ОІПЗ - ЛР №5, варіант 14

Програма C++ з ЛР №4:
- табуляція,
- TSV,
- CSV,
- статистика.

`lab4.cpp` - програма;\
`legacy_tests.cpp` - 27 тестів;\
`new_tests.cpp` - 9 тестів.

### Native Unit Test Project

Додати `legacy_tests.cpp` і `lab4.cpp` в одну\
директорію, компілювати саме `legacy_tests.cpp` із `LR3_NATIVE_TESTS`.\
Для решти 9 тестів використовувати окремий проєкт із консолю, файл - `new_tests.cpp`.\
Нотатки: потрібно вимкнути precompiled headers.

### Linux (GCC/clang)

`bash test.sh`, `CXX=clang++ bash test.sh`.

### Виконання і запуск

Виконуваний файл: `build/lab4 --csv results.csv --summary`.\
Введення (окремими рядками): 4, -2, 2, 1, 1.
