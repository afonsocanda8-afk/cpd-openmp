// Autor: Afonso Canda | N.: 221818 | Data: 29/12/2026
// Lab 3: carga irregular. A politica vem de OMP_SCHEDULE (schedule(runtime)).
#include <cstdlib>
#include <string>
#include "comum.h"
bool eh_primo(int n) {
    if (n < 2) return false;
    for (int d = 2; d * d <= n; ++d)
        if (n % d == 0) return false;
    return true;
}
int main() {
    const int LIMITE = 1O SEU NUMERO;
    int total;
    double t = medir([&] {
        total = 0;
        #pragma omp parallel for default(none) shared(LIMITE) schedule(runtime) reduction(+:total)
        for (int i = 2; i <= LIMITE; ++i)
            if (eh_primo(i)) total++;
    });
    const char* s = std::getenv("OMP_SCHEDULE");
    std::string nome = std::string("lab03_") + (s ? s : "padrao");
    for (char& c : nome) if (c == ',') c = '_';
    std::printf("Primos: %d\n", total);
    registar(nome.c_str(), t);
}
