# Cenário 1 — Execução Otimizada (Chave RSA 1)

Registro metodológico e resultados da coleta realizada com isolamento de recursos e otimizações no ambiente Linux para ataque de canal lateral baseado em tempo (algoritmo de Viterbi).

## 1. Parâmetros Criptográficos (RSA)
* **Primo $p$:** `2797457393`
* **Primo $q$:** `4000516757`
* **Módulo $n = p \cdot q$:** `11191275177690034501`
* **Totiente $\phi(n) = (p - 1)(q - 1)$:** `11191275170892060352`
* **Expoente público $e$:** `65537`
* **Chave privada $d$:** `116630925152498241` (**57 bits**)
* **Representação binária de $d$ (`LSB -> MSB`):**
  `100000100100110001010001111110101010110011011010011110011`

## 2. Configurações do Ambiente e Compilação
* **Governador de CPU:** `performance` (frequência travada no máximo para reduzir *jitter* de escalonamento dinâmico).
* **Afinidade de Processador:** Execução fixada exclusivamente no núcleo lógico 0 (`taskset -c 0`).
* **Otimização de Compilador:** Binários compilados com `g++ -O2`.

### Comandos utilizados
```bash
# Definir governador de CPU para performance
echo performance | sudo tee /sys/devices/system/cpu/cpu*/cpufreq/scaling_governor

# Compilação com otimização -O2
g++ -O2 Viterbi2.cpp -o Viterbi2

# Execução isolada no núcleo 0
taskset -c 0 ./Viterbi2 otimizado
```

## 3. Resumo dos Resultados Obtidos
* **Total de observações:** 684 (12 repetições completas da chave de 57 bits)
* **Custo mínimo total ($-\ln$):** `6085.400000`
* **Taxa de acerto média individual:** `81.7251%` (559/684 bits)
* **Taxa de acerto por consenso (voto majoritário):** `91.2281%` (52/57 bits)
* **Bits consenso (`LSB -> MSB`):**
  `100000100100110001010001111010001010100011001000011110011`

## 4. Arquivos Armazenados nesta Pasta
* `tempo_0.txt` e `tempo_1.txt`: Amostras brutas de tempo coletadas.
* `observacoes.txt`, `intervalos.txt`, `prob0.txt`, `prob1.txt`: Dados pré-processados e discretizados para o modelo HMM.
* `otimizado_resumo.txt`: Métricas consolidadas da decodificação.
* `otimizado_execucoes.csv`: Taxa de acerto detalhada por repetição (execuções 1 a 12).
* `otimizado_bits.csv`: Contagem de votos e acertos bit a bit (`LSB -> MSB`).