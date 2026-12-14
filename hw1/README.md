# Что обновилось

Починил `n^2`. Теперь спускаемся до 100, вместо 1 в parqsort.
Добавился бенчмарк на равные значения:

```
cmake --build build --target bench -j 4 && PARLAY_NUM_THREADS=4 ./build/bench --benchmark_filter=Alternating
--------------------------------------------------------------
Benchmark                    Time             CPU   Iterations
--------------------------------------------------------------
StdSortAlternating        6149 ns         6148 ns       112874
SeqQsortAlternating      37228 ns        37156 ns        19091
ParQsortAlternating      13979 ns        13676 ns        49381
```

Видим, что не квадрат (хоть и seq в 6 раз медленнее std::sort).

Добавил кучу тестов. И увеличил в них размер массивов. 

Обновленные бенчмарки:

```
cmake --build build --target bench -j 4 && PARLAY_NUM_THREADS=4 ./build/bench --benchmark_filter=Large --benchmark_repetitions=5

----------------------------------------------------------------------------
Benchmark                                  Time             CPU   Iterations
----------------------------------------------------------------------------
StdSortLarge/iterations:1               2255 ms         2254 ms            1
StdSortLarge/iterations:1               2224 ms         2224 ms            1
StdSortLarge/iterations:1               2243 ms         2243 ms            1
StdSortLarge/iterations:1               2246 ms         2244 ms            1
StdSortLarge/iterations:1               2306 ms         2282 ms            1
StdSortLarge/iterations:1_mean          2255 ms         2249 ms            5
StdSortLarge/iterations:1_median        2246 ms         2244 ms            5
StdSortLarge/iterations:1_stddev        30.5 ms         21.2 ms            5
StdSortLarge/iterations:1_cv            1.35 %          0.94 %             5


SeqQsortLarge/iterations:1              8876 ms         8860 ms            1
SeqQsortLarge/iterations:1              8702 ms         8693 ms            1
SeqQsortLarge/iterations:1              8743 ms         8730 ms            1
SeqQsortLarge/iterations:1              8850 ms         8838 ms            1
SeqQsortLarge/iterations:1              8765 ms         8756 ms            1
SeqQsortLarge/iterations:1_mean         8787 ms         8776 ms            5
SeqQsortLarge/iterations:1_median       8765 ms         8756 ms            5
SeqQsortLarge/iterations:1_stddev       73.4 ms         71.5 ms            5
SeqQsortLarge/iterations:1_cv           0.84 %          0.81 %             5
ParQsortLarge/iterations:1              2541 ms         2535 ms            1
ParQsortLarge/iterations:1              2483 ms         2479 ms            1
ParQsortLarge/iterations:1              2434 ms         2432 ms            1
ParQsortLarge/iterations:1              2412 ms         2405 ms            1
ParQsortLarge/iterations:1              2461 ms         2457 ms            1
ParQsortLarge/iterations:1_mean         2466 ms         2462 ms            5
ParQsortLarge/iterations:1_median       2461 ms         2457 ms            5
ParQsortLarge/iterations:1_stddev       49.6 ms         49.5 ms            5
ParQsortLarge/iterations:1_cv           2.01 %          2.01 %             5

```

Если в parlay_num_threads ставить 8 то получим

```
----------------------------------------------------------------------------
Benchmark                                  Time             CPU   Iterations
----------------------------------------------------------------------------
StdSortLarge/iterations:1               2257 ms         2257 ms            1
StdSortLarge/iterations:1               2294 ms         2289 ms            1
StdSortLarge/iterations:1               2261 ms         2249 ms            1
StdSortLarge/iterations:1               2253 ms         2253 ms            1
StdSortLarge/iterations:1               2268 ms         2266 ms            1
StdSortLarge/iterations:1_mean          2267 ms         2263 ms            5
StdSortLarge/iterations:1_median        2261 ms         2257 ms            5
StdSortLarge/iterations:1_stddev        16.1 ms         16.1 ms            5
StdSortLarge/iterations:1_cv            0.71 %          0.71 %             5
SeqQsortLarge/iterations:1              8911 ms         8898 ms            1
SeqQsortLarge/iterations:1              8858 ms         8846 ms            1
SeqQsortLarge/iterations:1              8828 ms         8810 ms            1
SeqQsortLarge/iterations:1              8826 ms         8816 ms            1
SeqQsortLarge/iterations:1              8763 ms         8753 ms            1
SeqQsortLarge/iterations:1_mean         8837 ms         8825 ms            5
SeqQsortLarge/iterations:1_median       8828 ms         8816 ms            5
SeqQsortLarge/iterations:1_stddev       54.1 ms         53.2 ms            5
SeqQsortLarge/iterations:1_cv           0.61 %          0.60 %             5
ParQsortLarge/iterations:1              1457 ms         1448 ms            1
ParQsortLarge/iterations:1              1516 ms         1511 ms            1
ParQsortLarge/iterations:1              2242 ms         2224 ms            1
ParQsortLarge/iterations:1              1516 ms         1490 ms            1
ParQsortLarge/iterations:1              1505 ms         1451 ms            1
ParQsortLarge/iterations:1_mean         1647 ms         1625 ms            5
ParQsortLarge/iterations:1_median       1516 ms         1490 ms            5
ParQsortLarge/iterations:1_stddev        334 ms          336 ms            5
ParQsortLarge/iterations:1_cv          20.25 %         20.70 %             5
```

Если же делать в 2 parlay потока то получаем 

```
----------------------------------------------------------------------------
Benchmark                                  Time             CPU   Iterations
----------------------------------------------------------------------------
StdSortLarge/iterations:1               2277 ms         2265 ms            1
StdSortLarge/iterations:1               2254 ms         2253 ms            1
StdSortLarge/iterations:1               2261 ms         2254 ms            1
StdSortLarge/iterations:1               2241 ms         2240 ms            1
StdSortLarge/iterations:1               2233 ms         2233 ms            1
StdSortLarge/iterations:1_mean          2253 ms         2249 ms            5
StdSortLarge/iterations:1_median        2254 ms         2253 ms            5
StdSortLarge/iterations:1_stddev        17.2 ms         12.5 ms            5
StdSortLarge/iterations:1_cv            0.76 %          0.56 %             5
SeqQsortLarge/iterations:1              8861 ms         8851 ms            1
SeqQsortLarge/iterations:1              8919 ms         8905 ms            1
SeqQsortLarge/iterations:1              8692 ms         8684 ms            1
SeqQsortLarge/iterations:1              8849 ms         8803 ms            1
SeqQsortLarge/iterations:1              8795 ms         8783 ms            1
SeqQsortLarge/iterations:1_mean         8823 ms         8805 ms            5
SeqQsortLarge/iterations:1_median       8849 ms         8803 ms            5
SeqQsortLarge/iterations:1_stddev       85.4 ms         82.7 ms            5
SeqQsortLarge/iterations:1_cv           0.97 %          0.94 %             5
ParQsortLarge/iterations:1              7044 ms         7038 ms            1
ParQsortLarge/iterations:1              4615 ms         4611 ms            1
ParQsortLarge/iterations:1              4708 ms         4683 ms            1
ParQsortLarge/iterations:1              4733 ms         4725 ms            1
ParQsortLarge/iterations:1              4580 ms         4579 ms            1
ParQsortLarge/iterations:1_mean         5136 ms         5127 ms            5
ParQsortLarge/iterations:1_median       4708 ms         4683 ms            5
ParQsortLarge/iterations:1_stddev       1069 ms         1070 ms            5
ParQsortLarge/iterations:1_cv          20.81 %         20.86 %             5
```

То есть результаты сходятся. Может тут какая-то мелочь и прячется, но глобально говоря разницы по глубине между 1 и 100 нет никакой (учитывая что мы начали обрабатывать сильно медленнее из-за одинаковых pivot). Да её и не должно быть, учитывая что исполняемся мы всего на единицах потоках. fork-join очень дешевый, а дорогое мы никак и не ускорили. Ну и идти до 1 по рекурсии красиво и теоретически, и на практике (а то все сортировки начинают обрезать и бяку делать, std::sort вообще начиная с 7 за const сравнений сортирует).


# WARNING

Была использована LLM для написания CMake. CMake гавнище и я не хочу в нем разбираться. Все остальное было сделано руками.

Тесты и бенчмарки были реализованы через гугл тест/бенч. Гонялось это все на M2 Pro.

Для случая когда у нас есть равные элементы, алгоритм будет работать за `N^2`. Это плохо, зато текущий алгоритм получился очень красивый. Исправить это достаточно просто - вместо одного пивота находить все (и отрезать тоже все).

# Тесты

В `test.cpp` описаны тесты, их всего 3, и они очень простые. Каждый дублируется для параллельной и последовательной части. 
1) Проверяем, что для {3, 2, 1} все корректно.
2) Проверяем, что перестановки сортируются
3) Стресс-тест. Рандомно генерим данные, и проверяем идентичность `std::sort`. (там можно строчку `par_qsort/seq_qsort` закоментить и увидить что тесты падают).

Запускать так:
```
cmake --build build --target test -j 4 && PARLAY_NUM_THREADS=4 ./build/test
```

# Бенчмарки

В `bench.cpp` описаны бенчмарки. `std::sort` там для красоты. Первый бенчмарк скорее потестить что все запускается, а вот толстые бенчмарки как и просили.

Чтобы запустить все бенчмарки, делаем так:
```
cmake --build build --target bench -j 4 && PARLAY_NUM_THREADS=4 ./build/bench
```

Тут результат такой:
```
Run on (12 X 24 MHz CPU s)
CPU Caches:
  L1 Data 64 KiB
  L1 Instruction 128 KiB
  L2 Unified 4096 KiB (x12)
Load Average: 2.17, 2.53, 2.80
---------------------------------------------------------------------
Benchmark                           Time             CPU   Iterations
---------------------------------------------------------------------
StdSort                          12.0 ns         12.0 ns     57112553
SeqQsort                         77.0 ns         77.0 ns      8977697
ParQsort                          329 ns          329 ns      2193766
StdSortLarge/iterations:1        2302 ms         2285 ms            1
SeqQsortLarge/iterations:1       7894 ms         7875 ms            1
ParQsortLarge/iterations:1       2342 ms         2338 ms            1
```

Видим, что на мелком тесте ожидаемо параллельный работает сильно дольше, на быстром же втрое быстрее. Тем не менее, всего 1 итерация, чтобы сделать 5 итераций делаем так:

```
cmake --build build --target bench -j 4 && PARLAY_NUM_THREADS=4 ./build/bench --benchmark_filter=Large --benchmark_repetitions=5
```

Тут уже будет 5 итераций.

```
----------------------------------------------------------------------------
Benchmark                                  Time             CPU   Iterations
----------------------------------------------------------------------------
StdSortLarge/iterations:1               2267 ms         2266 ms            1
StdSortLarge/iterations:1               2241 ms         2240 ms            1
StdSortLarge/iterations:1               2228 ms         2227 ms            1
StdSortLarge/iterations:1               2230 ms         2229 ms            1
StdSortLarge/iterations:1               2269 ms         2256 ms            1
StdSortLarge/iterations:1_mean          2247 ms         2244 ms            5
StdSortLarge/iterations:1_median        2241 ms         2240 ms            5
StdSortLarge/iterations:1_stddev        19.9 ms         16.8 ms            5
StdSortLarge/iterations:1_cv            0.88 %          0.75 %             5

SeqQsortLarge/iterations:1              7866 ms         7865 ms            1
SeqQsortLarge/iterations:1              7770 ms         7768 ms            1
SeqQsortLarge/iterations:1              8008 ms         7988 ms            1
SeqQsortLarge/iterations:1              7920 ms         7892 ms            1
SeqQsortLarge/iterations:1              8039 ms         8011 ms            1
SeqQsortLarge/iterations:1_mean         7921 ms         7905 ms            5
SeqQsortLarge/iterations:1_median       7920 ms         7892 ms            5
SeqQsortLarge/iterations:1_stddev        109 ms         98.1 ms            5
SeqQsortLarge/iterations:1_cv           1.37 %          1.24 %             5

ParQsortLarge/iterations:1              2513 ms         2508 ms            1
ParQsortLarge/iterations:1              2481 ms         2464 ms            1
ParQsortLarge/iterations:1              2357 ms         2346 ms            1
ParQsortLarge/iterations:1              2421 ms         2413 ms            1
ParQsortLarge/iterations:1              2445 ms         2441 ms            1
ParQsortLarge/iterations:1_mean         2443 ms         2435 ms            5
ParQsortLarge/iterations:1_median       2445 ms         2441 ms            5
ParQsortLarge/iterations:1_stddev       59.8 ms         60.4 ms            5
ParQsortLarge/iterations:1_cv           2.45 %          2.48 %             5
```

Победа!

# P.S.

Чтобы увидеть, что реально что-то параллелится можно запустить еще с PARLAY_NUM_THREADS=2 и 8. 

Там мы увидим `4531 ms` и `1470 ms` соответственно. В моем случае это +- все, интернет (llm) говорит что "на M2 Pro 12 ядер: 8 производительных и 4 энергоэффективных". Что за энергоэффективные я предпочитаю не знать.