// Autor: Afonso Canda | N.: 221818 | Data: 29/12/2026
// Lab 2: estatisticas de 50 milhoes de transaccoes com reduction
#include <vector>
#include <cmath>
#include <limits>
#include "comum.h"
int main() {
    const size_t N = 5O SEU NUMERO0;
    std::vector<double> tx(N);
    for (size_t i = 0; i < N; ++i) tx[i] = 1500.0 + (i % 10000) * 3.5;
    double soma, soma_q, v_min, v_max;
    double t = medir([&] {
        soma = 0.0; soma_q = 0.0;
        v_min = std::numeric_limits<double>::max();
        v_max = std::numeric_limits<double>::lowest();
        #pragma omp parallel for simd default(none) shared(tx, N) reduction(+:soma, soma_q) reduction(min:v_min) reduction(max:v_max)
        for (size_t i = 0; i < N; ++i) {
            double v = tx[i];
            soma += v;
            soma_q += v * v;
            v_min = v < v_min ? v : v_min;
            v_max = v > v_max ? v : v_max;
        }
    });
    double media = soma / N;
    std::printf("Soma: %.2f | Media: %.2f | DP: %.2f | Min: %.2f | Max: %.2f\n",
                soma, media, std::sqrt(soma_q / N - media * media), v_min, v_max);
    registar("lab02", t);
}
