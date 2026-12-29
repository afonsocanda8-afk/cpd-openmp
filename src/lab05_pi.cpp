// Autor: Afonso Canda | N.: 221818 | Data: 29/12/2026
// Lab 5: integracao numerica de pi. Threads definidas por OMP_NUM_THREADS.
#include "comum.h"
int main() {
    const long long N = 2O SEU NUMERO00LL;
    const double passo = 1.0 / N;
    double soma;
    double t = medir([&] {
        soma = 0.0;
        #pragma omp parallel for simd default(none) shared(N, passo) reduction(+:soma) schedule(static)
        for (long long i = 0; i < N; ++i) {
            double x = (i + 0.5) * passo;
            soma += 4.0 / (1.0 + x * x);
        }
    });
    std::printf("pi = %.12f\n", soma * passo);
    registar("lab05", t);
}
