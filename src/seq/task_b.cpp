#include <iostream>
#include <vector>
#include <chrono>
#include <cstdlib>

using namespace std;

int main(int argc, char* argv[]) {
    // Uso esperado: ./task_b_seq <N> <Bins>
    
    if (argc < 3) {
        cerr << "Uso: " << argv[0] << " <N> <Bins>" << endl;
        return 1;
    }

    int N = atoi(argv[1]);
    int B = atoi(argv[2]);

    // Preparação de dados
    vector<int> A(N);
    vector<int> H(B, 0);
    
    // Preenchimento sequencial
    for(int i=0; i<N; i++) A[i] = rand() % B;

    auto start = chrono::high_resolution_clock::now();

    // Cálculo do Histograma (Sem proteção pois é sequencial)
    for (int i = 0; i < N; i++) {
        H[A[i]]++;
    }

    auto end = chrono::high_resolution_clock::now();
    chrono::duration<double> elapsed = end - start;

    cout << "Tempo Sequencial (B): " << elapsed.count() << "s" << endl;
    return 0;
}