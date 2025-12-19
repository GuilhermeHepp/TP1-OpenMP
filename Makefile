CXX = g++
# Flags para OpenMP
OMPFLAGS = -fopenmp -O3 -Wall
# Flags para Sequencial (sem OpenMP)
SEQFLAGS = -O3 -Wall

SRC_OMP = src/omp
SRC_SEQ = src/seq

# Nomes dos executáveis
BIN_A = task_a
BIN_B = task_b
BIN_A_SEQ = task_a_seq
BIN_B_SEQ = task_b_seq

# Regra padrão (compila tudo)
all: omp seq

# --- Alvos Exigidos pelo Enunciado ---

# 1. Alvo 'omp': Compila apenas as versões paralelas
omp: $(BIN_A) $(BIN_B)

# 2. Alvo 'seq': Compila apenas as versões sequenciais
seq: $(BIN_A_SEQ) $(BIN_B_SEQ)

# 3. Alvo 'run': Compila tudo e executa o script de testes
run: omp
	chmod +x run.sh
	./run.sh

# 4. Alvo 'plot': Gera os gráficos
plot:
	python3 plot.py

# --- Regras de Compilação ---

# Compilação Tarefa A (OpenMP)
$(BIN_A): $(SRC_OMP)/task_a.cpp
	$(CXX) $(OMPFLAGS) $< -o $@

# Compilação Tarefa B (OpenMP)
$(BIN_B): $(SRC_OMP)/task_b.cpp
	$(CXX) $(OMPFLAGS) $< -o $@

# Compilação Tarefa A (Sequencial)
$(BIN_A_SEQ): $(SRC_SEQ)/task_a.cpp
	$(CXX) $(SEQFLAGS) $< -o $@

# Compilação Tarefa B (Sequencial)
$(BIN_B_SEQ): $(SRC_SEQ)/task_b.cpp
	$(CXX) $(SEQFLAGS) $< -o $@

# Limpeza
clean:
	rm -f $(BIN_A) $(BIN_B) $(BIN_A_SEQ) $(BIN_B_SEQ)

.PHONY: all omp seq run plot clean