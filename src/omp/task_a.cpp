#include <iostream>
#include <vector>
#include <omp.h>
#include <chrono>
#include <cstdlib>

using namespace std;

// Fibonacci recursivo custoso para gerar carga de trabalho
long long fib(int n) {
    if (n < 2) return n;
    return fib(n - 1) + fib(n - 2);
}

int main(int argc, char* argv[]) {
    // Espera: ./task_a <threads> <N> <K>
    if (argc < 4) {
        cerr << "Uso: " << argv[0] << " <threads> <N> <K>" << endl;
        return 1;
    }

    int threads = atoi(argv[1]);
    int N = atoi(argv[2]);
    int K = atoi(argv[3]);
    
    omp_set_num_threads(threads);
    vector<long long> v(N);

    auto start = chrono::high_resolution_clock::now();

    // schedule(runtime) permite controlar via variável de ambiente OMP_SCHEDULE
    // Ex: export OMP_SCHEDULE="dynamic,4"
    #pragma omp parallel for schedule(runtime)
    for (int i = 0; i < N; i++) {
        v[i] = fib(i % K);
    }

    auto end = chrono::high_resolution_clock::now();
    chrono::duration<double> elapsed = end - start;

    // Saída simples para captura: Tempo
    cout << elapsed.count(); 
    return 0;
}