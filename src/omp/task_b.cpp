#include <iostream>
#include <vector>
#include <omp.h>
#include <chrono>
#include <cstdlib>
#include <string>

using namespace std;

int main(int argc, char* argv[]) {
    // Espera: ./task_b <threads> <N> <Bins> <mode>
    if (argc < 5) {
        cerr << "Uso: " << argv[0] << " <threads> <N> <Bins> <mode>" << endl;
        return 1;
    }

    int threads = atoi(argv[1]);
    int N = atoi(argv[2]);
    int B = atoi(argv[3]);
    string mode = argv[4];

    omp_set_num_threads(threads);

    // Preparação de dados (fora da medição de tempo principal)
    vector<int> A(N);
    vector<int> H(B, 0);
    // Preenche vetor com dados aleatórios
    #pragma omp parallel for
    for(int i=0; i<N; i++) A[i] = rand() % B;

    auto start = chrono::high_resolution_clock::now();

    if (mode == "critical") {
        #pragma omp parallel for
        for (int i = 0; i < N; i++) {
            #pragma omp critical
            {
                H[A[i]]++;
            }
        }
    } 
    else if (mode == "atomic") {
        #pragma omp parallel for
        for (int i = 0; i < N; i++) {
            #pragma omp atomic
            H[A[i]]++;
        }
    } 
    else if (mode == "local") {
        // Histograma local para reduzir contenção
        #pragma omp parallel
        {
            vector<int> H_local(B, 0);
            
            #pragma omp for nowait
            for (int i = 0; i < N; i++) {
                H_local[A[i]]++;
            }

            #pragma omp critical
            {
                for (int j = 0; j < B; j++) {
                    H[j] += H_local[j];
                }
            }
        }
    }

    auto end = chrono::high_resolution_clock::now();
    chrono::duration<double> elapsed = end - start;

    cout << elapsed.count();
    return 0;
}