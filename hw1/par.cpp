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

    const uint32_t pivot = v[l + par_rng() % sz];

    size_t i = l, j = l, k = r;
    while (j < k) {
        if (v[j] < pivot) {
            std::swap(v[i++], v[j++]);
        } else if (v[j] > pivot) {
            std::swap(v[j], v[--k]);
        } else {
            ++j;
        }
    }

    parlay::par_do(
        [&] { par_qsort(v, l, i); },
        [&] { par_qsort(v, k, r); }
    );
}

void par_qsort(std::vector<uint32_t>& v) {
    par_qsort(v, 0, v.size());
}
