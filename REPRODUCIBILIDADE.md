# Informações de Reprodutibilidade

## Hardware Utilizado
* **Processador (CPU):** Intel(R) Core(TM) i5-10500H CPU @ 2.50GHz
* **Arquitetura:** x86_64
* **Memória RAM:** 8 GB

## Software
* **Sistema Operacional:** Ubuntu 24.04 LTS (via WSL2 no Windows 11)
* **Compilador:** g++ (Ubuntu 13.3.0-6ubuntu2~24.04) 13.3.0
* **Versão do Compilador:** 13.3.0

## Flags de Compilação
* `-O3`: Nível máximo de otimização do GCC.
* `-fopenmp`: Habilita suporte a OpenMP.
* `-Wall`: Habilita warnings comuns.

## Execução
Os scripts `run.sh` definem automaticamente as variáveis de ambiente necessárias (`OMP_SCHEDULE`) e o número de threads via argumento de linha de comando, que internamente chama `omp_set_num_threads()`.