# Что обновилось

Починил `n^2`. Теперь спускаемся до 100, вместо 1 в parqsort. Теперь Alternating летает, так как равные значения выкидываем.
Добавился бенчмарк на равные значения:

```
cmake --build build --target bench -j 4 && PARLAY_NUM_THREADS=4 ./build/bench --benchmark_filter=Alternating
--------------------------------------------------------------
Benchmark                    Time             CPU   Iterations
--------------------------------------------------------------
StdSortAlternating        6101 ns         6089 ns       112596
SeqQsortAlternating       2461 ns         2461 ns       272867
ParQsortAlternating       2686 ns         2685 ns       260751
```

Добавил кучу тестов. И увеличил в них размер массивов. 

Обновленные бенчмарки:

```
cmake --build build --target bench -j 4 && PARLAY_NUM_THREADS=4 ./build/bench --benchmark_filter=Large --benchmark_repetitions=5

----------------------------------------------------------------------------
Benchmark                                  Time             CPU   Iterations
----------------------------------------------------------------------------
StdSortLarge/iterations:1               2234 ms         2234 ms            1
StdSortLarge/iterations:1               2231 ms         2231 ms            1
StdSortLarge/iterations:1               2240 ms         2234 ms            1
StdSortLarge/iterations:1               2209 ms         2209 ms            1
StdSortLarge/iterations:1               2208 ms         2208 ms            1
StdSortLarge/iterations:1_mean          2225 ms         2223 ms            5
StdSortLarge/iterations:1_median        2231 ms         2231 ms            5
StdSortLarge/iterations:1_stddev        14.8 ms         13.6 ms            5
StdSortLarge/iterations:1_cv            0.66 %          0.61 %             5

SeqQsortLarge/iterations:1              9786 ms         9786 ms            1
SeqQsortLarge/iterations:1              9850 ms         9849 ms            1
SeqQsortLarge/iterations:1             10251 ms        10172 ms            1
SeqQsortLarge/iterations:1              9997 ms         9985 ms            1
SeqQsortLarge/iterations:1             10140 ms        10112 ms            1
SeqQsortLarge/iterations:1_mean        10005 ms         9981 ms            5
SeqQsortLarge/iterations:1_median       9997 ms         9985 ms            5
SeqQsortLarge/iterations:1_stddev        194 ms          165 ms            5
SeqQsortLarge/iterations:1_cv           1.94 %          1.66 %             5

ParQsortLarge/iterations:1              2946 ms         2902 ms            1
ParQsortLarge/iterations:1              2782 ms         2777 ms            1
ParQsortLarge/iterations:1              2948 ms         2931 ms            1
ParQsortLarge/iterations:1              2729 ms         2721 ms            1
ParQsortLarge/iterations:1              2939 ms         2932 ms            1
ParQsortLarge/iterations:1_mean         2869 ms         2853 ms            5
ParQsortLarge/iterations:1_median       2939 ms         2902 ms            5
ParQsortLarge/iterations:1_stddev        105 ms         97.4 ms            5
ParQsortLarge/iterations:1_cv           3.68 %          3.41 %             5
```

Если в parlay_num_threads ставить 8 то получим

```
----------------------------------------------------------------------------
Benchmark                                  Time             CPU   Iterations
----------------------------------------------------------------------------
StdSortLarge/iterations:1               2339 ms         2332 ms            1
StdSortLarge/iterations:1               2230 ms         2229 ms            1
StdSortLarge/iterations:1               2281 ms         2256 ms            1
StdSortLarge/iterations:1               2343 ms         2282 ms            1
StdSortLarge/iterations:1               2289 ms         2286 ms            1
StdSortLarge/iterations:1_mean          2296 ms         2277 ms            5
StdSortLarge/iterations:1_median        2289 ms         2282 ms            5
StdSortLarge/iterations:1_stddev        46.8 ms         38.3 ms            5
StdSortLarge/iterations:1_cv            2.04 %          1.68 %             5

SeqQsortLarge/iterations:1             10114 ms        10087 ms            1
SeqQsortLarge/iterations:1             10223 ms        10198 ms            1
SeqQsortLarge/iterations:1              9984 ms         9971 ms            1
SeqQsortLarge/iterations:1             10051 ms        10026 ms            1
SeqQsortLarge/iterations:1             10053 ms        10043 ms            1
SeqQsortLarge/iterations:1_mean        10085 ms        10065 ms            5
SeqQsortLarge/iterations:1_median      10053 ms        10043 ms            5
SeqQsortLarge/iterations:1_stddev       89.7 ms         84.9 ms            5
SeqQsortLarge/iterations:1_cv           0.89 %          0.84 %             5

ParQsortLarge/iterations:1              1705 ms         1689 ms            1
ParQsortLarge/iterations:1              1700 ms         1671 ms            1
ParQsortLarge/iterations:1              1644 ms         1637 ms            1
ParQsortLarge/iterations:1              1821 ms         1696 ms            1
ParQsortLarge/iterations:1              1825 ms         1801 ms            1
ParQsortLarge/iterations:1_mean         1739 ms         1699 ms            5
ParQsortLarge/iterations:1_median       1705 ms         1689 ms            5
ParQsortLarge/iterations:1_stddev       80.4 ms         61.7 ms            5
ParQsortLarge/iterations:1_cv           4.62 %          3.63 %             5
```

Если же делать в 2 parlay потока то получаем 

```
----------------------------------------------------------------------------
Benchmark                                  Time             CPU   Iterations
----------------------------------------------------------------------------
StdSortLarge/iterations:1               2330 ms         2297 ms            1
StdSortLarge/iterations:1               2335 ms         2320 ms            1
StdSortLarge/iterations:1               2280 ms         2275 ms            1
StdSortLarge/iterations:1               2249 ms         2247 ms            1
StdSortLarge/iterations:1               2273 ms         2271 ms            1
StdSortLarge/iterations:1_mean          2293 ms         2282 ms            5
StdSortLarge/iterations:1_median        2280 ms         2275 ms            5
StdSortLarge/iterations:1_stddev        37.8 ms         27.9 ms            5
StdSortLarge/iterations:1_cv            1.65 %          1.22 %             5

SeqQsortLarge/iterations:1             10114 ms        10099 ms            1
SeqQsortLarge/iterations:1             10247 ms        10232 ms            1
SeqQsortLarge/iterations:1             10054 ms        10038 ms            1
SeqQsortLarge/iterations:1             10088 ms        10008 ms            1
SeqQsortLarge/iterations:1              9888 ms         9885 ms            1
SeqQsortLarge/iterations:1_mean        10078 ms        10052 ms            5
SeqQsortLarge/iterations:1_median      10088 ms        10038 ms            5
SeqQsortLarge/iterations:1_stddev        129 ms          127 ms            5
SeqQsortLarge/iterations:1_cv           1.28 %          1.26 %             5

ParQsortLarge/iterations:1              7748 ms         7732 ms            1
ParQsortLarge/iterations:1              5152 ms         5138 ms            1
ParQsortLarge/iterations:1              5154 ms         5074 ms            1
ParQsortLarge/iterations:1              5203 ms         5199 ms            1
ParQsortLarge/iterations:1              5172 ms         5160 ms            1
ParQsortLarge/iterations:1_mean         5686 ms         5660 ms            5
ParQsortLarge/iterations:1_median       5172 ms         5160 ms            5
ParQsortLarge/iterations:1_stddev       1153 ms         1159 ms            5
ParQsortLarge/iterations:1_cv          20.27 %         20.47 %             5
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

Результаты есть выше. Победа!

# P.S.

Чтобы увидеть, что реально что-то параллелится можно запустить еще с PARLAY_NUM_THREADS=2 и 8. 

Там мы увидим `4531 ms` и `1470 ms` соответственно. В моем случае это +- все, интернет (llm) говорит что "на M2 Pro 12 ядер: 8 производительных и 4 энергоэффективных". Что за энергоэффективные я предпочитаю не знать.