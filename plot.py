import matplotlib.pyplot as plt
import csv
import sys
import statistics
from collections import defaultdict

# Estrutura: dados[tarefa][configuracao][threads] = [lista de tempos]
dados = defaultdict(lambda: defaultdict(lambda: defaultdict(list)))

try:
    with open('resultados/dados_brutos.csv', 'r') as f:
        reader = csv.DictReader(f)
        for row in reader:
            tarefa = row['Tarefa']
            threads = int(row['Threads'])
            tempo = float(row['Tempo'])
            
            if tarefa == 'A':
                # Filtra apenas N=500000 (ou o maior N que você rodou)
                if row['N'] == '500000' or row['N'] == '100000': 
                    config = f"{row['Variante']} (K={row['ParamExtra']})"
                    dados['A'][config][threads].append(tempo)
            
            elif tarefa == 'B':
                # Filtra N=1000000
                if row['N'] == '1000000':
                    config = f"{row['Variante']} (B={row['ParamExtra']})"
                    dados['B'][config][threads].append(tempo)

except FileNotFoundError:
    print("Erro: Arquivo 'resultados/dados_brutos.csv' não encontrado.")
    sys.exit(1)

# Função genérica para plotar
def plotar_grafico(tarefa_id, tipo_grafico, titulo, output_file):
    if tarefa_id not in dados: return
    
    plt.figure(figsize=(10, 6))
    
    # Define marcadores para ficar fácil distinguir
    markers = ['o', 's', '^', 'D', 'v', '<', '>', 'p', '*', 'h']
    i_marker = 0

    for config, thread_dict in dados[tarefa_id].items():
        x = sorted(thread_dict.keys())
        y_vals = []
        y_errs = []
        
        # Calcula a média do tempo sequencial (1 thread) para essa configuração
        # Usado para calcular o Speedup
        if 1 in thread_dict:
            tempo_seq = statistics.mean(thread_dict[1])
        else:
            tempo_seq = None

        for t in x:
            lista_tempos = thread_dict[t]
            media_tempo = statistics.mean(lista_tempos)
            desvio = statistics.stdev(lista_tempos) if len(lista_tempos) > 1 else 0.0
            
            if tipo_grafico == "Tempo":
                y_vals.append(media_tempo)
                y_errs.append(desvio)
            elif tipo_grafico == "Speedup":
                if tempo_seq:
                    # Speedup = T_seq / T_paralelo
                    speedup = tempo_seq / media_tempo
                    y_vals.append(speedup)
                    # Erro no speedup é complexo, vamos omitir barra de erro no speedup para limpeza
                    y_errs.append(0) 
                else:
                    y_vals.append(0)

        # Plota
        if tipo_grafico == "Tempo":
            plt.errorbar(x, y_vals, yerr=y_errs, label=config, marker=markers[i_marker % len(markers)], capsize=3, alpha=0.8)
        else:
            plt.plot(x, y_vals, label=config, marker=markers[i_marker % len(markers)])
        
        i_marker += 1

    # Configurações visuais
    plt.title(titulo)
    plt.xlabel('Número de Threads')
    plt.ylabel('Tempo (s)' if tipo_grafico == "Tempo" else 'Speedup (x vezes mais rápido)')
    
    if tipo_grafico == "Speedup":
        # Adiciona linha ideal (y=x) para referência
        max_threads = max(dados[tarefa_id][next(iter(dados[tarefa_id]))].keys())
        plt.plot([1, max_threads], [1, max_threads], 'k--', label="Ideal (Linear)", alpha=0.3)

    plt.legend(bbox_to_anchor=(1.05, 1), loc='upper left')
    plt.grid(True, which='both', linestyle='--', linewidth=0.5)
    plt.tight_layout()
    plt.savefig(output_file)
    print(f"Gerado: {output_file}")

# --- GERAR OS 4 GRÁFICOS ---
plotar_grafico('A', 'Tempo', 'Tarefa A: Tempo de Execução (Menor é melhor)', 'resultados/grafico_A_tempo.png')
plotar_grafico('A', 'Speedup', 'Tarefa A: Speedup (Maior é melhor)', 'resultados/grafico_A_speedup.png')

plotar_grafico('B', 'Tempo', 'Tarefa B: Tempo de Execução (Menor é melhor)', 'resultados/grafico_B_tempo.png')
plotar_grafico('B', 'Speedup', 'Tarefa B: Speedup (Maior é melhor)', 'resultados/grafico_B_speedup.png')