#include <stdio.h>
#include <stdlib.h>

#define QTD_NUMEROS 10


// Lê inteiros do teclado e armazena no vetor
void ler_vetor(int *vetor, int tamanho) {
    for (int i = 0; i < tamanho; i++) {
        printf("Digite o %do numero inteiro: ", i + 1);
        while (scanf("%d", &vetor[i]) != 1) {
            printf("Entrada invalida. Digite um numero inteiro: ");
            int c;
            while ((c = getchar()) != '\n' && c != EOF) {}
        }
    }
}

// Grava os elementos do vetor no arquivo texto
int gravar_numeros(const char *nome_arquivo, const int *vetor, int tamanho) {
    FILE *arquivo = fopen(nome_arquivo, "w");
    if (arquivo == NULL) {
        perror("Erro ao criar o arquivo numeros.txt");
        return 0;
    }

    for (int i = 0; i < tamanho; i++) {
        fprintf(arquivo, "%d\n", vetor[i]);
    }

    fclose(arquivo);
    return 1;
}

// Lê números do arquivo, exibe-os e calcula a média aritmética
int calculo_media(const char *nome_arquivo, float  *media) {
    FILE *arquivo = fopen(nome_arquivo, "r");
    if (arquivo == NULL) {
        perror("Erro ao abrir o arquivo numeros.txt para leitura");
        return 0;
    }

    int valor, contador = 0;
    long long soma = 0;

    printf("\nNumeros lidos de %s:\n", nome_arquivo);
    while (fscanf(arquivo, "%d", &valor) == 1) {
        printf("%d ", valor);
        soma += valor;
        contador++;
    }
    printf("\n");

    fclose(arquivo);

    if (contador == 0) {
        printf("Nenhum numero encontrado no arquivo.\n");
        return 0;
    }

    *media = (float)soma / contador;
    return 1;
}


int main() {
    int numeros[QTD_NUMEROS];
    float media = 0.0;

    ler_vetor(numeros, QTD_NUMEROS);
    if (!gravar_numeros("numeros.txt", numeros, QTD_NUMEROS)) {
        return 1;
    }
    printf("Numeros gravados em numeros.txt com sucesso.\n");

    if (calculo_media("numeros.txt", &media)) {
        printf("Media aritmetica: %.2f\n", media);
    }
    return 0;
}
