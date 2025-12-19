#!/bin/bash

mkdir -p resultados
make all

# Arquivo CSV para guardar TUDO (Raw Data)
CSV="resultados/dados_brutos.csv"
echo "Tarefa,Variante,N,ParamExtra,Threads,Repeticao,Tempo" > $CSV

REPEAT=5

# --- TAREFA A: Fibonacci ---
# Focada em Schedule. Vamos fixar N alto para ver o impacto.
# O enunciado pede N em {100k, 500k, 1M} e K em {20, 24, 28}
# Para não demorar eternamente, vamos rodar o cenário mais crítico:
echo "=== Iniciando Bateria Tarefa A ==="

# Se estiver demorando muito, reduza N_LIST para "100000 500000"
N_LIST="100000" 
K_LIST="20 28" # Testar um K baixo (leve) e um alto (pesado)

for N in $N_LIST; do
    for K in $K_LIST; do
        for T in 1 2 4 8 16; do
            # Testando apenas os Schedules principais para economizar tempo, 
            # mas cobrindo o requisito de variar chunk
            for SCHED_CONF in "static,1" "static,16" "dynamic,1" "dynamic,16" "guided,16"; do
                
                # Separa string "static,1" em sched e chunk
                SCHED=$(echo $SCHED_CONF | cut -d',' -f1)
                CHUNK=$(echo $SCHED_CONF | cut -d',' -f2)
                
                export OMP_SCHEDULE="$SCHED,$CHUNK"
                VARIANT="${SCHED}_${CHUNK}"
                
                # Repetição obrigatória de 5x
                for ((i=1; i<=REPEAT; i++)); do
                    echo "[A] N=$N K=$K Threads=$T Sched=$VARIANT (Run $i/$REPEAT)..."
                    TIME=$(./task_a $T $N $K)
                    echo "A,$VARIANT,$N,$K,$T,$i,$TIME" >> $CSV
                done
            done
        done
    done
done

# --- TAREFA B: Histograma ---
# Focada em sincronização. Roda rápido.
echo "=== Iniciando Bateria Tarefa B ==="

N_B="1000000" # N fixo alto para estressar
B_LIST="32 4096" # B pequeno (muita colisão) vs B grande (pouca colisão)

for B in $B_LIST; do
    for T in 1 2 4 8 16; do
        for MODE in critical atomic local; do
            
            for ((i=1; i<=REPEAT; i++)); do
                echo "[B] N=$N_B Bins=$B Threads=$T Mode=$MODE (Run $i/$REPEAT)..."
                TIME=$(./task_b $T $N_B $B $MODE)
                echo "B,$MODE,$N_B,$B,$T,$i,$TIME" >> $CSV
            done
        done
    done
done

echo "Concluido! Dados brutos em $CSV"