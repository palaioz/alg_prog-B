#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NOME 100

// Remove a quebra de linha '\n' deixada pelo fgets, se existir
void remove_new_line(char *text) {
    size_t len = strlen(text);
    if (len > 0 && text[len - 1] == '\n') {
        text[len - 1] = '\0';
    }
}

// Grava nome e idade no arquivo especificado
int salvar_dados(const char *nome_arquivo, const char *nome, int idade) {
    FILE *arquivo = fopen(nome_arquivo, "w");
    if (arquivo == NULL) {
        perror("Erro ao abrir o arquivo para escrita.");
        return 0;
    }

    fprintf(arquivo, "Nome: %s\nIdade: %d\n", nome, idade);
    fclose(arquivo);
    return 1;
}


int main() {
    char nome[MAX_NOME];
    int idade;

    printf("Digite seu nome: ");
    if (fgets(nome, MAX_NOME, stdin) == NULL) {
        printf("Erro na leitura do nome.\n");
        return 1;
    }
    remove_new_line(nome);

    printf("Digite sua idade: ");
    if (scanf("%d", &idade) != 1 || idade < 0) {
        printf("Idade invalida.\n");
        return 1;
    }

    if (salvar_dados("dados.txt", nome, idade)) {
        printf("Dados salvos com sucesso em dados.txt!\n");
    }

    return 0;
}
