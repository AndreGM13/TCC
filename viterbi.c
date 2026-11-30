#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <math.h>
#include <float.h>

#define NUM_ESTADOS 2
#define BITS_CHAVE 64
#define EPSILON 1e-12

typedef unsigned __int128 u128;
typedef __int128 i128;

float *lerArquivo(const char *caminho_arquivo, size_t *qtd_lidos) {
    if (caminho_arquivo == NULL || qtd_lidos == NULL) {
        return NULL;
    }

    *qtd_lidos = 0;

    FILE *arquivo = fopen(caminho_arquivo, "r");
    if (arquivo == NULL) {
        perror("Erro ao abrir o arquivo");
        return NULL;
    }

    size_t capacidade = 16;
    size_t count = 0;
    float *dados = malloc(capacidade * sizeof(*dados));
    if (dados == NULL) {
        perror("Erro ao alocar memoria inicial");
        fclose(arquivo);
        return NULL;
    }

    float numero = 0.0f;
    while (fscanf(arquivo, "%f", &numero) == 1) {
        if (count == capacidade) {
            size_t nova_capacidade = capacidade * 2;
            float *temp = realloc(dados, nova_capacidade * sizeof(*temp));
            if (temp == NULL) {
                perror("Erro ao realocar memoria");
                free(dados);
                fclose(arquivo);
                return NULL;
            }
            dados = temp;
            capacidade = nova_capacidade;
        }

        dados[count] = numero;
        count++;
    }

    if (ferror(arquivo)) {
        perror("Erro durante a leitura do arquivo");
        free(dados);
        fclose(arquivo);
        return NULL;
    }

    fclose(arquivo);

    if (count > 0) {
        float *ajustado = realloc(dados, count * sizeof(*ajustado));
        if (ajustado != NULL) {
            dados = ajustado;
        }
    } else {
        free(dados);
        dados = NULL;
    }

    *qtd_lidos = count;
    return dados;
}

size_t encontrarIndiceIntervalo(float valor, const float *intervalos, size_t n_intervalos) {
    for (size_t i = 0; i < n_intervalos; i++) {
        if (valor <= intervalos[i]) {
            return i;
        }
    }
    return n_intervalos - 1;
}

double custoLog(double prob) {
    if (prob < EPSILON) {
        prob = EPSILON;
    }
    return -log(prob);
}

int *executarViterbi(const float *observacoes, size_t T,
                     const float *intervalos, size_t n_intervalos,
                     const float *prob0, const float *prob1,
                     double *custo_total_saida) {
    double init[NUM_ESTADOS];
    init[0] = custoLog(0.5);
    init[1] = custoLog(0.5);

    double trans[NUM_ESTADOS][NUM_ESTADOS];
    trans[0][0] = custoLog(0.5);
    trans[0][1] = custoLog(0.5);
    trans[1][0] = custoLog(0.5);
    trans[1][1] = custoLog(0.5);

    double (*dp)[NUM_ESTADOS] = malloc(T * sizeof(*dp));
    int (*pai)[NUM_ESTADOS] = malloc(T * sizeof(*pai));
    int *caminho = malloc(T * sizeof(*caminho));

    if (!dp || !pai || !caminho) {
        perror("Erro ao alocar tabelas de Viterbi");
        free(dp);
        free(pai);
        free(caminho);
        return NULL;
    }

    size_t idx0 = encontrarIndiceIntervalo(observacoes[0], intervalos, n_intervalos);
    double emit0[NUM_ESTADOS] = {
        custoLog(prob0[idx0]),
        custoLog(prob1[idx0])
    };

    for (int j = 0; j < NUM_ESTADOS; j++) {
        dp[0][j] = init[j] + emit0[j];
        pai[0][j] = -1;
    }

    for (size_t t = 1; t < T; t++) {
        size_t idx = encontrarIndiceIntervalo(observacoes[t], intervalos, n_intervalos);
        double emit[NUM_ESTADOS] = {
            custoLog(prob0[idx]),
            custoLog(prob1[idx])
        };

        for (int j = 0; j < NUM_ESTADOS; j++) {
            double melhor_custo = DBL_MAX;
            int melhor_anterior = 0;

            for (int i = 0; i < NUM_ESTADOS; i++) {
                double custo_candidato = dp[t - 1][i] + trans[i][j];
                if (custo_candidato < melhor_custo) {
                    melhor_custo = custo_candidato;
                    melhor_anterior = i;
                }
            }

            dp[t][j] = melhor_custo + emit[j];
            pai[t][j] = melhor_anterior;
        }
    }

    int melhor_final = 0;
    double menor_custo_final = dp[T - 1][0];
    if (dp[T - 1][1] < menor_custo_final) {
        menor_custo_final = dp[T - 1][1];
        melhor_final = 1;
    }

    if (custo_total_saida != NULL) {
        *custo_total_saida = menor_custo_final;
    }

    caminho[T - 1] = melhor_final;
    for (size_t t = T - 1; t > 0; t--) {
        caminho[t - 1] = pai[t][caminho[t]];
    }

    free(dp);
    free(pai);
    return caminho;
}

uint64_t calcularD(uint64_t e, uint64_t phi) {
    i128 t = 0, novo_t = 1;
    i128 r = (i128)phi, novo_r = (i128)e;

    while (novo_r != 0) {
        i128 quociente = r / novo_r;

        i128 temp_t = t - quociente * novo_t;
        t = novo_t;
        novo_t = temp_t;

        i128 temp_r = r - quociente * novo_r;
        r = novo_r;
        novo_r = temp_r;
    }

    if (t < 0) {
        t += (i128)phi;
    }

    return (uint64_t)t;
}

void compararComSegredo(const int *bits_recuperados, size_t total_obs,
                        uint64_t p, uint64_t q, uint64_t e) {
    uint64_t n = p * q;
    uint64_t phi = (p - 1) * (q - 1);
    uint64_t d = calcularD(e, phi);

    int bits_d_lsb[BITS_CHAVE];
    for (size_t i = 0; i < BITS_CHAVE; i++) {
        bits_d_lsb[i] = (int)((d >> i) & 1ULL);
    }

    printf("\n=== Chave de Segredo.cpp ===\n");
    printf("p = %llu | q = %llu | e = %llu\n",
           (unsigned long long)p, (unsigned long long)q, (unsigned long long)e);
    printf("n = %llu\n", (unsigned long long)n);
    printf("d = %llu\n", (unsigned long long)d);

    printf("\nBits reais de d (64 bits, ordem LSB -> MSB gravada por Segredo.cpp):\n");
    for (size_t i = 0; i < BITS_CHAVE; i++) {
        printf("%d", bits_d_lsb[i]);
    }
    printf("\n");

    size_t num_blocos = total_obs / BITS_CHAVE;
    size_t acertos_totais = 0;
    size_t bits_comparados = num_blocos * BITS_CHAVE;

    printf("\nTotal de blocos completos de %d bits (mensagens/caracteres): %zu\n",
           BITS_CHAVE, num_blocos);

    for (size_t b = 0; b < num_blocos; b++) {
        size_t acertos_bloco = 0;
        size_t offset = b * BITS_CHAVE;

        printf("\nBloco %2zu (obs %3zu..%3zu): ", b + 1, offset + 1, offset + BITS_CHAVE);
        for (size_t i = 0; i < BITS_CHAVE; i++) {
            int bit_vit = bits_recuperados[offset + i];
            printf("%d", bit_vit);
            if (bit_vit == bits_d_lsb[i]) {
                acertos_bloco++;
            }
        }
        acertos_totais += acertos_bloco;
        printf(" -> %2zu/%d acertos (%.2f%%)",
               acertos_bloco, BITS_CHAVE, 100.0 * (double)acertos_bloco / BITS_CHAVE);
    }
    printf("\n");

    if (bits_comparados > 0) {
        printf("\nResumo geral (%zu blocos): %zu/%zu bits corretos (%.2f%%)\n",
               num_blocos, acertos_totais, bits_comparados,
               100.0 * (double)acertos_totais / (double)bits_comparados);
    }
}

int main(void) {
    size_t tamanho_observacoes = 0;
    size_t tamanho_intervalos = 0;
    size_t tamanho_prob1 = 0;
    size_t tamanho_prob0 = 0;

    float *observacoes = lerArquivo("observacoes_2.txt", &tamanho_observacoes);
    if (observacoes == NULL) {
        observacoes = lerArquivo("observacoes.txt", &tamanho_observacoes);
    }
    float *intervalos = lerArquivo("intervalos.txt", &tamanho_intervalos);
    float *prob1 = lerArquivo("prob1.txt", &tamanho_prob1);
    float *prob0 = lerArquivo("prob0.txt", &tamanho_prob0);

    if (!observacoes || !intervalos || !prob0 || !prob1) {
        fprintf(stderr, "Falha ao carregar um ou mais arquivos de entrada.\n");
        free(observacoes);
        free(intervalos);
        free(prob0);
        free(prob1);
        return 1;
    }

    if (tamanho_intervalos != tamanho_prob0 || tamanho_intervalos != tamanho_prob1) {
        fprintf(stderr, "Erro: intervalos, prob0 e prob1 devem ter o mesmo numero de linhas.\n");
        free(observacoes);
        free(intervalos);
        free(prob0);
        free(prob1);
        return 1;
    }

    double custo_minimo = 0.0;
    int *bits_recuperados = executarViterbi(
        observacoes, tamanho_observacoes,
        intervalos, tamanho_intervalos,
        prob0, prob1,
        &custo_minimo
    );

    if (bits_recuperados != NULL) {
        printf("Total de observacoes analisadas: %zu\n", tamanho_observacoes);
        printf("Custo minimo total (-ln): %.6f\n", custo_minimo);

        const uint64_t P = 2797457393ULL;
        const uint64_t Q = 4000516757ULL;
        const uint64_t E = 65537ULL;

        compararComSegredo(bits_recuperados, tamanho_observacoes, P, Q, E);
        free(bits_recuperados);
    }

    free(observacoes);
    free(intervalos);
    free(prob0);
    free(prob1);

    return 0;
}