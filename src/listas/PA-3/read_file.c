#include <stdio.h>
#include <stdlib.h>

#define TAM_LINHA 256


// Lê e exibe o conteúdo completo de um arquivo texto
void exibir_arquivo(const char *nome_arquivo) {
    FILE *arquivo = fopen(nome_arquivo, "r");
    if (arquivo == NULL) {
        perror("Erro ao abrir o arquivo dados.txt");
        return;
    }

    char linha[TAM_LINHA];
    printf("=== Conteudo de %s ===\n", nome_arquivo);
    while (fgets(linha, TAM_LINHA, arquivo) != NULL) {
        printf("%s", linha);
    }
    printf("===========================\n");

    fclose(arquivo);
}


int main() {
    exibir_arquivo("dados.txt");
    return 0;
}
