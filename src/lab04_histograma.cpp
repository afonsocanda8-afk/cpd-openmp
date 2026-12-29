// Autor: Afonso Canda | N.: 221818 | Data: 29/12/2026
// Lab 4: histograma com copias privadas e fusao em critical
#include <vector>
#include "comum.h"
int main() {
    const size_t N = 3O SEU NUMERO0;
    std::vector<int> leituras(N);
    for (size_t i = 0; i < N; ++i) leituras[i] = (i * 37) % 256;
    int hist_global[256];
    double t = medir([&] {
        std::fill(hist_global, hist_global + 256, 0);
        #pragma omp parallel default(none) shared(leituras, hist_global, N)
        {
            int local[256] = {0};           // privado: sem contencao
            #pragma omp for schedule(static) nowait
            for (size_t i = 0; i < N; ++i) local[leituras[i]]++;
            #pragma omp critical            // uma vez por thread
            for (int b = 0; b < 256; ++b) hist_global[b] += local[b];
        }
    });
    long long total = 0;
    for (int v : hist_global) total += v;
    std::printf("Bin 0: %d | Total: %lld (esperado %zu)\n", hist_global[0], total, N);
    registar("lab04", t);
}
