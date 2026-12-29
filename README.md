# CPD: Programação Paralela com OpenMP (INSUTEC)
**Estudante:** Afonso Canda | **N.º:** 221818
**Curso:** Engenharia Informática e Sistemas de Informação | **Turma:** 1N

## Laboratórios
| Lab | Tema | Directivas |
|---|---|---|
| 1 | Filtro 3x3 em imagem | parallel for, simd, collapse(2), firstprivate |
| 2 | Auditoria bancária | parallel for simd, reduction(+, min, max) |
| 3 | Números primos | schedule(runtime), reduction |
| 4 | Histograma IoT | parallel, for nowait, critical |
| 5 | Cálculo de pi | parallel for simd, reduction |

## Compilação e execução
    g++ -O3 -fopenmp -march=native src/<lab>.cpp -o bin/<lab>
    OMP_NUM_THREADS=8 ./bin/<lab>
    OMP_NUM_THREADS=8 OMP_SCHEDULE=guided ./bin/lab03_primos

## Melhores tempos (8 threads)
| Lab | T1 (ms) | T8 (ms) | Speedup | Eficiência |
|---|---|---|---|---|
| 1 (collapse) | 19.624 | 5.461 | 3.59 | 45% |
| 2 | 104.177 | 24.923 | 4.18 | 52% |
| 3 (guided) | 192.600 | 30.162 | 6.39 | 80% |
| 4 | 31.700 | 7.160 | 4.43 | 55% |
| 5 | 876.921 | 241.023 | 3.64 | 45% |
