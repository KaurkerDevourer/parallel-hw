#include <vector>
#include <random>

thread_local std::mt19937 rng(42);

void seq_qsort(std::vector<uint32_t>& v, size_t l, size_t r) {
    size_t sz = r - l;
    if (sz <= 1) 
        return;

    size_t pivot_idx = rng() % sz + l;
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
    seq_qsort(v, l, i);
    seq_qsort(v, i, r);
}

void seq_qsort(std::vector<uint32_t>& v) {
    seq_qsort(v, 0, v.size());
}
