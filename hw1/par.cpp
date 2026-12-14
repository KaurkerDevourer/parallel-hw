#include <cstddef>
#include <cstdint>
#include <random>
#include <utility>
#include <vector>
#include <parlay/parallel.h>

static thread_local std::mt19937 par_rng(42);
constexpr size_t PAR_CUTOFF = 100;

void seq_qsort(std::vector<uint32_t>& v, size_t l, size_t r);

void par_qsort(std::vector<uint32_t>& v, size_t l, size_t r) {
    size_t sz = r - l;
    if (sz <= PAR_CUTOFF) {
        seq_qsort(v, l, r);
        return;
    }

    size_t pivot_idx = par_rng() % sz + l;
    uint32_t pivot = v[pivot_idx];
    std::swap(v[pivot_idx], v[l]);

    size_t i = l, j = r;
    while (i < j) {
        while (i < j && v[i] < pivot) ++i;
        while (i < j && v[j - 1] > pivot) --j;
        if (i < j) {
            std::swap(v[i], v[j - 1]);
            ++i;
            --j;
        }
    }

    parlay::par_do(
        [&] { par_qsort(v, l, i); },
        [&] { par_qsort(v, i, r); }
    );
}

void par_qsort(std::vector<uint32_t>& v) {
    par_qsort(v, 0, v.size());
}
