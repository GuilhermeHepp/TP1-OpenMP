# Relatório de Resultados Experimentais

## 1. Metodologia e Reprodutibilidade

### Hardware Utilizado
* **Processador (CPU):** Intel(R) Core(TM) i5-10500H CPU @ 2.50GHz (6 núcleos físicos, 12 threads)
* **Memória RAM:** 8,00 GB
* **Armazenamento:** SSD NVMe ADATA 512GB
* **Sistema Operacional:** Ubuntu 22.04 LTS (Executado via WSL2 no Windows 11)

### Software e Compilação
* **Compilador:** g++ (GCC) 11.x
* **Flags:** `-O3 -fopenmp -Wall`
* **Scripts:** Python 3 (Matplotlib) para plotagem e Bash para automação.

### Protocolo de Teste
* **Repetições:** Cada ponto nos gráficos e tabelas representa a **média de 5 execuções**.
* **Variância:** As barras de erro nos gráficos representam o desvio padrão observado.
* **Métricas:**
    * *Tempo (s):* Tempo de parede (Wall-clock) da região paralela.
    * *Speedup:* Razão entre $T_{sequencial} / T_{paralelo}$.

---

## 2. Tarefa A: Laço Irregular (Fibonacci)

Nesta tarefa, avaliamos o impacto do `schedule` em uma carga de trabalho propositalmente desbalanceada (`fib(i % 28)`). O valor de N foi fixado em 100.000.

### Gráficos de Desempenho
Abaixo apresentamos o Tempo de Execução (quanto menor, melhor) e o Speedup (quanto maior, melhor).

![Gráfico A - Tempo de Execução](resultados/grafico_A_tempo.png)
*Figura 1: Tempo médio de execução variando threads e estratégias de schedule.*

![Gráfico A - Speedup](resultados/grafico_A_speedup.png)
*Figura 2: Speedup obtido. Note a saturação próxima ao limite de núcleos físicos.*

### Tabela de Resultados (Tempo médio em segundos para K=28)

| Threads | Static (Chunk=1) | Static (Chunk=16) | Dynamic (Chunk=1) | Dynamic (Chunk=16) | Guided (Chunk=16) |
|:-------:|:----------------:|:-----------------:|:-----------------:|:------------------:|:-----------------:|
| **1** | 3.98 s           | 4.04 s            | 4.08 s            | 4.03 s             | 3.97 s            |
| **2** | 2.74 s           | 2.37 s            | 2.45 s            | 2.35 s             | 2.29 s            |
| **4** | 2.05 s           | 1.50 s            | 1.34 s            | 1.39 s             | 1.36 s            |
| **8** | 1.28 s           | 0.94 s            | **0.88 s** | 0.90 s             | 0.91 s            |
| **16** | 0.96 s           | 0.86 s            | 0.81 s            | 0.80 s             | 0.85 s            |

### Análise de Desempenho (Tarefa A)
1.  **Static vs Dynamic:**
    Observa-se que o `schedule(static, 1)` teve o pior desempenho com 8 threads (1.28s). Isso ocorre porque, com `K=28`, o custo computacional varia drasticamente entre iterações. No modo estático, ocorre desbalanceamento de carga (Barreira de sincronização), onde threads que receberam iterações leves esperam pelas que receberam iterações pesadas.

2.  **Eficiência do Dynamic:**
    O `schedule(dynamic)` obteve os melhores tempos (~0.88s com 8 threads). A distribuição sob demanda mantém os núcleos ocupados de forma mais uniforme. Visualmente, no gráfico de Speedup, as curvas do `dynamic` se aproximam mais da linha ideal (linear).

3.  **Saturação do Hardware:**
    O ganho de desempenho (Speedup) desacelera após 8 threads. Isso é consistente com o hardware utilizado (Intel i5-10500H), que possui **6 núcleos físicos**. O uso de 16 threads entra na região de *Hyperthreading* e troca de contexto excessiva, gerando retornos decrescentes.

---

## 3. Tarefa B: Histograma e Sincronização

Avaliamos três estratégias de proteção de memória (Critical, Atomic, Local) variando a chance de colisão (B=32 vs B=4096) com N=1.000.000.

### Gráficos de Desempenho
Note a escala do gráfico de Tempo, severamente afetada pelo desempenho ruim da seção crítica.

![Gráfico B - Tempo de Execução](resultados/grafico_B_tempo.png)
*Figura 3: Tempo de execução. A estratégia 'Critical' apresenta crescimento do tempo (piora) com mais threads.*

![Gráfico B - Speedup](resultados/grafico_B_speedup.png)
*Figura 4: Speedup das estratégias. A agregação local (Local) apresenta escalabilidade quase linear.*

### Resultados: Alta Contenção (B=32 "cestos")
*Cenário onde muitas threads tentam escrever nas mesmas posições de memória.*

| Threads | Critical    | Atomic   | Local (Agregação) |
|:-------:|:-----------:|:--------:|:-----------------:|
| **1** | 0.016 s     | 0.007 s  | 0.0007 s          |
| **4** | 0.106 s     | 0.013 s  | 0.0005 s          |
| **8** | 0.182 s     | 0.013 s  | 0.0007 s          |
| **16** | **0.261 s** | 0.013 s  | 0.0011 s          |

### Resultados: Baixa Contenção (B=4096 "cestos")
*Cenário onde a colisão de escrita é rara.*

| Threads | Critical | Atomic      | Local (Agregação) |
|:-------:|:--------:|:-----------:|:-----------------:|
| **1** | 0.017 s  | 0.007 s     | 0.0008 s          |
| **8** | 0.188 s  | **0.006 s** | 0.0007 s          |
| **16** | 0.262 s  | **0.005 s** | 0.0010 s          |

### Análise de Desempenho (Tarefa B)
1.  **A Inviabilidade do Critical:**
    O uso de `#pragma omp critical` resultou em *slowdown* severo (anti-escalabilidade). Com 16 threads, o tempo foi quase 16x maior que o sequencial. O gráfico de Speedup mostra uma curva descendente (abaixo de 1.0), provando que a serialização do acesso anula o paralelismo.

2.  **Critical vs Atomic:**
    O `atomic` é consistentemente superior ao `critical`. Porém, em alta contenção ($B=32$), o `atomic` estagnou (tempo fixo em 0.013s) devido à disputa pela linha de cache (*Cache Thrashing*). Já com baixa contenção ($B=4096$), o `atomic` conseguiu escalar, baixando para 0.005s com 16 threads.

3.  **Supremacia da Agregação Local:**
    A estratégia de vetores locais (`local`) foi ordens de magnitude mais rápida que as demais (chegando a 0.0005s). Ao eliminar a necessidade de sincronização durante o laço principal e somar apenas no final (redução manual), remove-se o gargalo de acesso à memória.

---

## 4. Conclusão Geral

Os experimentos confirmam os conceitos fundamentais de OpenMP e arquitetura de computadores:

1.  **Balanceamento de Carga:** Para problemas irregulares (como Fibonacci), o escalonamento estático é ineficiente. O uso de `schedule(dynamic)` é essencial para aproveitar todos os núcleos disponíveis.
2.  **Sincronização e Memória:** A proteção de memória compartilhada é custosa. O uso de travas globais (`critical`) torna o programa paralelo mais lento que o sequencial.
3.  **Melhores Práticas:** A técnica de **privatização de dados** (agregação local na Tarefa B) provou ser a otimização mais impactante, superando até mesmo instruções atômicas de hardware, pois elimina a contenção no barramento de memória.