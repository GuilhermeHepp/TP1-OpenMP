# Trabalho Prático 1 - Programação Paralela (2025/2)

## Integrantes
* **Nome:** Guilherme Hepp da Fonseca
* **Matrícula:** 22202588
* **Email:** ghfonseca@inf.ufpel.edu.br
* **Divisão do Trabalho:** Desenvolvimento integral das Tarefas A e B, scripts de automação e análise.

## Tarefas Escolhidas
Este projeto contempla a entrega para grupos de até 2 pessoas (2 tarefas):
1.  **Tarefa A:** Laço irregular e políticas de schedule (Fibonacci).
2.  **Tarefa B:** Seção crítica vs atomic vs agregação (Histograma).

## Estrutura do Projeto
* `src/omp`: Códigos fonte com implementação paralela (OpenMP).
* `src/seq`: Códigos fonte sequenciais (base).
* `resultados/`: Contém os arquivos CSV gerados e os gráficos de análise.
* `run.sh`: Script de automação para executar a bateria de testes.
* `plot.py`: Script Python para geração dos gráficos.
* `REPRODUCIBILIDADE.md`: Detalhes do hardware, compilador e ambiente de testes.
* `RESULTADOS.md`: Relatório completo com gráficos e análise de desempenho.

## Como Compilar e Rodar

### Pré-requisitos
* GCC com suporte a OpenMP
* Python 3 + Matplotlib

### Passo a Passo
1.  **Limpar e Compilar:**
    ```bash
    make clean
    make all
    ```

2.  **Executar Testes (Gera CSV):**
    ```bash
    chmod +x run.sh
    ./run.sh
    ```
    *Isso criará o arquivo `resultados/dados_brutos.csv`.*
    > **Atenção:** O script executa cada configuração 5 vezes para garantir significância estatística. A execução completa pode levar alguns minutos.

3.  **Gerar Gráficos:**
    ```bash
    python3 plot.py
    ```
    *Isso gerará as imagens `.png` na pasta `resultados` (Tempo e Speedup).*

## Relatórios e Análises
* **Análise de Desempenho:** Veja o arquivo [RESULTADOS.md](RESULTADOS.md) para a discussão detalhada dos gráficos e tabelas.
* **Ambiente de Teste:** Veja o arquivo [REPRODUCIBILIDADE.md](REPRODUCIBILIDADE.md) para detalhes da máquina e compilador utilizados.