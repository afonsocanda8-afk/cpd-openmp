// Autor: Afonso Canda | N.: 221818 | Data: 29/12/2026
// Lab 1: filtro 3x3 numa imagem 4096x4096.
// Le de img e escreve em out: nao ha race condition.
#include <vector>
#include "comum.h"
int main() {
    const int H = 4096, W = 4096;
    std::vector<float> img(H * W, 120.0f), out(H * W, 0.0f);
    float ganho = 1.15f;
    // Versao A: threads nas linhas, SIMD nas colunas
    double a = medir([&] {
        #pragma omp parallel for default(none) shared(img, out, H, W) firstprivate(ganho) schedule(static)
        for (int y = 1; y < H - 1; ++y) {
            #pragma omp simd
            for (int x = 1; x < W - 1; ++x)
                out[y*W+x] = (img[(y-1)*W+x] + img[(y+1)*W+x] + img[y*W+x-1]
                            + img[y*W+x+1] + img[y*W+x]) * 0.2f * ganho;
        }
    });
    // Versao B: os dois ciclos fundidos com collapse(2)
    double b = medir([&] {
        #pragma omp parallel for simd collapse(2) default(none) shared(img, out, H, W) firstprivate(ganho) schedule(static)
        for (int y = 1; y < H - 1; ++y)
            for (int x = 1; x < W - 1; ++x)
                out[y*W+x] = (img[(y-1)*W+x] + img[(y+1)*W+x] + img[y*W+x-1]
                            + img[y*W+x+1] + img[y*W+x]) * 0.2f * ganho;
    });
    std::printf("Pixel de controlo: %.2f\n", out[W + 1]);
    registar("lab01_simd", a);
    registar("lab01_collapse", b);
}
