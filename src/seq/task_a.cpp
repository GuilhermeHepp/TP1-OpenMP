#include <iostream>
#include <vector>
#include <chrono>
#include <cstdlib>

using namespace std;

// Fibonacci recursivo custoso
long long fib(int n) {
    if (n < 2) return n;
    return fib(n - 1) + fib(n - 2);
}

int main(int argc, char* argv[]) {
    // Sequencial não precisa de threads, nem schedule.
    // Uso esperado: ./task_a_seq <N> <K>
    // Se você passar threads por hábito, vamos apenas ignorar ou ajustar os indices.
    
    // Para manter compatibilidade simples, vamos assumir:
    // argv[1] = N, argv[2] = K
    // (Ignorando o argumento de threads se você reutilizar scripts antigos, mas o ideal é rodar limpo)

    if (argc < 3) {
        cerr << "Uso: " << argv[0] << " <N> <K>" << endl;
        return 1;
    }

    int N = atoi(argv[1]);
    int K = atoi(argv[2]);
    
    vector<long long> v(N);

    auto start = chrono::high_resolution_clock::now();

    // Loop sequencial simples
    for (int i = 0; i < N; i++) {
        v[i] = fib(i % K);
    }

    auto end = chrono::high_resolution_clock::now();
    chrono::duration<double> elapsed = end - start;

    cout << "Tempo Sequencial (A): " << elapsed.count() << "s" << endl;
    return 0;
}