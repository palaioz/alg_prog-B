#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>

#define MAX_NOME 100
#define ARQUIVO_ALUNOS "alunos.txt"

// --- STRUCTURES ---

typedef struct {
    char nome[MAX_NOME];
    int idade;
    float nota1;
    float nota2;
    float nota3;
    float media;
} Aluno;

// --- DECLARAÇÃO E IMPLEMENTAÇÃO DE FUNÇÕES ---

/* Limpa caracteres restantes no buffer de entrada até '\n' */
void limpar_buffer(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {}
}

/* Remove a quebra de linha '\n' ao final de uma string */
void remover_quebra_linha(char *str) {
    size_t len = strlen(str);
    if (len > 0 && str[len - 1] == '\n') {
        str[len - 1] = '\0';
    }
}

/* Lê e valida uma nota entre 0 e 10 */
float ler_nota(int numero_nota) {
    float nota;
    while (1) {
        printf("Nota %d (0 a 10): ", numero_nota);
        if (scanf("%f", &nota) == 1 && nota >= 0.0f && nota <= 10.0f) {
            limpar_buffer();
            return nota;
        }
        printf("Nota invalida! Digite um valor entre 0 e 10.\n");
        limpar_buffer();
    }
}

/* Cadastra um novo aluno e grava no arquivo alunos.txt */
void cadastrar_aluno(const char *nome_arquivo) {
    Aluno a;

    printf("\n--- Novo Cadastro de Aluno ---\n");
    printf("Nome completo: ");
    if (fgets(a.nome, MAX_NOME, stdin) == NULL) {
        return;
    }
    remover_quebra_linha(a.nome);

    while (1) {
        printf("Idade: ");
        if (scanf("%d", &a.idade) == 1 && a.idade > 0 && a.idade < 130) {
            limpar_buffer();
            break;
        }
        printf("Idade invalida. Digite um numero inteiro positivo.\n");
        limpar_buffer();
    }

    a.nota1 = ler_nota(1);
    a.nota2 = ler_nota(2);
    a.nota3 = ler_nota(3);
    a.media = (a.nota1 + a.nota2 + a.nota3) / 3.0f;

    FILE *arq = fopen(nome_arquivo, "a");
    if (arq == NULL) {
        perror("Erro ao abrir o arquivo para escrita");
        return;
    }

    /* Grava o nome entre aspas para permitir nomes compostos com espaços */
    fprintf(arq, "\"%s\" %d %.2f %.2f %.2f %.2f\n",
            a.nome, a.idade, a.nota1, a.nota2, a.nota3, a.media);
    fclose(arq);

    printf("Aluno cadastrado com sucesso! Media final: %.2f\n", a.media);
}

/* Lê o próximo registro de aluno do arquivo; retorna 1 se leu 6 campos, 0 caso contrário */
int ler_proximo_aluno(FILE *arq, Aluno *a) {
    return fscanf(arq, " \"%99[^\"]\" %d %f %f %f %f",
                  a->nome, &a->idade, &a->nota1, &a->nota2, &a->nota3, &a->media) == 6;
}

/* Exibe os dados de um aluno na tela */
void imprimir_aluno(const Aluno *a) {
    printf("Nome: %-25s | Idade: %2d | N1: %5.2f | N2: %5.2f | N3: %5.2f | Media: %5.2f\n",
           a->nome, a->idade, a->nota1, a->nota2, a->nota3, a->media);
}

/* Opção (A): Lista todos os alunos cadastrados no arquivo */
void listar_alunos(const char *nome_arquivo) {
    FILE *arq = fopen(nome_arquivo, "r");
    if (arq == NULL) {
        printf("\nNenhum aluno cadastrado ainda (arquivo '%s' nao encontrado).\n", nome_arquivo);
        return;
    }

    Aluno a;
    int total = 0;

    printf("\n=== (A) Lista de Alunos Cadastrados ===\n");
    while (ler_proximo_aluno(arq, &a)) {
        imprimir_aluno(&a);
        total++;
    }

    if (total == 0) {
        printf("Nenhum registro encontrado no arquivo.\n");
    } else {
        printf("Total de alunos cadastrados: %d\n", total);
    }

    fclose(arq);
}

/* Compara duas strings ignorando letras maiúsculas e minúsculas */
int compara_sem_case(const char *s1, const char *s2) {
    while (*s1 && *s2) {
        unsigned char c1 = (unsigned char)tolower((unsigned char)*s1);
        unsigned char c2 = (unsigned char)tolower((unsigned char)*s2);
        if (c1 != c2) {
            return (int)c1 - (int)c2;
        }
        s1++;
        s2++;
    }
    return (int)(unsigned char)tolower((unsigned char)*s1) -
           (int)(unsigned char)tolower((unsigned char)*s2);
}

/* Opção (B): Busca um aluno pelo nome e exibe seus dados */
void buscar_aluno(const char *nome_arquivo) {
    FILE *arq = fopen(nome_arquivo, "r");
    if (arq == NULL) {
        printf("\nArquivo '%s' nao encontrado. Cadastre alunos primeiro.\n", nome_arquivo);
        return;
    }

    char busca[MAX_NOME];
    printf("\n=== (B) Buscar Aluno ===\n");
    printf("Digite o nome completo do aluno: ");
    if (fgets(busca, MAX_NOME, stdin) == NULL) {
        fclose(arq);
        return;
    }
    remover_quebra_linha(busca);

    Aluno a;
    int encontrado = 0;

    while (ler_proximo_aluno(arq, &a)) {
        if (compara_sem_case(a.nome, busca) == 0) {
            if (!encontrado) {
                printf("\nAluno encontrado:\n");
            }
            imprimir_aluno(&a);
            encontrado = 1;
        }
    }

    if (!encontrado) {
        printf("Aluno \"%s\" nao foi encontrado no arquivo.\n", busca);
    }

    fclose(arq);
}

/* Opção (C): Encontra e exibe o(s) aluno(s) com maior média final */
void maior_media_final(const char *nome_arquivo) {
    FILE *arq = fopen(nome_arquivo, "r");
    if (arq == NULL) {
        printf("\nArquivo '%s' nao encontrado.\n", nome_arquivo);
        return;
    }

    Aluno a;
    float maior_media = -1.0f;
    int ha_registros = 0;

    /* Primeira passada: encontra a maior média final */
    while (ler_proximo_aluno(arq, &a)) {
        if (!ha_registros || a.media > maior_media) {
            maior_media = a.media;
            ha_registros = 1;
        }
    }

    if (!ha_registros) {
        printf("\nNenhum aluno cadastrado no arquivo.\n");
        fclose(arq);
        return;
    }

    /* Segunda passada: exibe todos os alunos que atingiram a maior média */
    rewind(arq);
    printf("\n=== (C) Maior Media Final (%.2f) ===\n", maior_media);
    while (ler_proximo_aluno(arq, &a)) {
        if (fabsf(a.media - maior_media) < 0.001f) {
            imprimir_aluno(&a);
        }
    }

    fclose(arq);
}

// --- CÓDIGO PRINCIPAL ---

int main(void) {
    char resposta;

    printf("Deseja cadastrar alunos agora? (s/n): ");
    if (scanf(" %c", &resposta) == 1) {
        limpar_buffer();
        while (tolower((unsigned char)resposta) == 's') {
            cadastrar_aluno(ARQUIVO_ALUNOS);
            printf("Deseja cadastrar outro aluno? (s/n): ");
            if (scanf(" %c", &resposta) != 1) {
                break;
            }
            limpar_buffer();
        }
    }

    char opcao;
    do {
        printf("\n========== MENU PRINCIPAL ==========\n");
        printf("(A) Listar todos os alunos cadastrados\n");
        printf("(B) Buscar um aluno\n");
        printf("(C) Maior media final\n");
        printf("(D) Fim do programa\n");
        printf("Escolha uma opcao: ");

        if (scanf(" %c", &opcao) != 1) {
            limpar_buffer();
            opcao = '\0';
            continue;
        }
        limpar_buffer();

        opcao = (char)toupper((unsigned char)opcao);

        switch (opcao) {
            case 'A':
                listar_alunos(ARQUIVO_ALUNOS);
                break;
            case 'B':
                buscar_aluno(ARQUIVO_ALUNOS);
                break;
            case 'C':
                maior_media_final(ARQUIVO_ALUNOS);
                break;
            case 'D':
                printf("\nEncerrando o programa...\n");
                break;
            default:
                printf("\nOpcao invalida! Escolha A, B, C ou D.\n");
                break;
        }
    } while (opcao != 'D');

    return 0;
}
