#include<stdio.h>
#include <vector>
#include <cmath>

using namespace std;

int main(){

    FILE *arquivo;
    FILE *arquivo2;
    vector<int> intervalos, tempo0, tempo1;
    vector<double> prob0, prob1;
    double aux, c0 = 0, c1 = 0, total, largura, min, max, li;
    int valor, j0=0, j1=0;

    arquivo = fopen("tempo_0.txt", "r");
    if(arquivo == NULL)
        printf("Erro ao abrir o arquivo tempo_0.txt");
    
    arquivo2 = fopen("tempo_1.txt", "r");
    if(arquivo2 == NULL)
        printf("Erro ao abrir o arquivo tempo_1.txt");

    while (fscanf(arquivo, "%d", &valor) == 1) {
        tempo0.push_back(valor);
        }

    while (fscanf(arquivo2, "%d", &valor) == 1) {
        tempo1.push_back(valor);
        }

    if(tempo1[0] < tempo0[0])
        min = tempo1[0];
    else
        min = tempo0[0];

    if(tempo1[tempo1.size()-1] > tempo0[tempo0.size()-1])
        max = tempo1[tempo1.size()-1];
    else
        max = tempo0[tempo0.size()-1];

    max = ceil(max/10.0);     min = floor(min/10.0);

    max = max*10;           min = min*10;

    total = tempo0.size();
    largura = (max - min)/10.0;
    li = min;
    aux = min + largura;

    for (int i = 0; i < 10; i++) {
        intervalos.push_back(aux);

        c0 = 0;
        while (j0 < tempo0.size() && tempo0[j0] <= aux) {
            if (tempo0[j0] >= li) {
                c0++;
            }
            j0++; 
        }
        prob0.push_back((double)c0 / tempo0.size());

        c1 = 0;
        while (j1 < tempo1.size() && tempo1[j1] <= aux) {
            if (tempo1[j1] >= li) {
                c1++;
            }
            j1++; 
        }
        prob1.push_back((double)c1 / tempo1.size());

        li = aux;
        aux += largura;
    }

    FILE *arquivo3 = fopen("intervalos.txt", "w");
    if (arquivo3 == NULL) {
        printf("Erro ao criar o arquivo intervalos.txt!\n");
        return 1;
    }
    for (int t : intervalos) {
        fprintf(arquivo3, "%d\n", t);
    }
    fclose(arquivo3);
 
    FILE *arquivo4 = fopen("prob0.txt", "w");
    if (arquivo4 == NULL) {
        printf("Erro ao criar o arquivo prob0.txt!\n");
        return 1;
    }
    for (double t : prob0) {
        fprintf(arquivo4, "%lf\n", t);
    }
    fclose(arquivo4);
    
    FILE *arquivo5 = fopen("prob1.txt", "w");
    if (arquivo5 == NULL) {
        printf("Erro ao criar o arquivo prob1.txt!\n");
        return 1;
    }
    for (double t : prob1) {
        fprintf(arquivo5, "%lf\n", t);
    }
    fclose(arquivo5);

}