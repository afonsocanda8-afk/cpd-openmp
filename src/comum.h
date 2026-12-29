// Utilitarios comuns
#pragma once
#include <omp.h>
#include <cstdio>
#include <algorithm>
// Executa f 5 vezes e devolve o menor tempo em ms
template <class F> double medir(F f) {
    double melhor = 1e300;
    for (int r = 0; r < 5; ++r) {
        double t0 = omp_get_wtime();
        f();
        melhor = std::min(melhor, (omp_get_wtime() - t0) * 1000.0);
    }
    return melhor;
}
inline void registar(const char* versao, double ms) {
    std::printf("TEMPO,%s,%d,%.3f\n", versao, omp_get_max_threads(), ms);
}
