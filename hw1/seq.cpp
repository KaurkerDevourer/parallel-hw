#include <vector>
#include <random>

thread_local std::mt19937 rng(42);

void seq_qsort(std::vector<uint32_t>& v, size_t l, size_t r) {
    size_t sz = r - l;
    if (sz <= 1) 
        return;

    const uint32_t pivot = v[l + rng() % sz];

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
    seq_qsort(v, l, i);
    seq_qsort(v, k, r);
}

void seq_qsort(std::vector<uint32_t>& v) {
    seq_qsort(v, 0, v.size());
}
