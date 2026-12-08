#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define ARQUIVO_PALAVRAS "palavras.txt"
#define MAX_PALAVRA 50
#define MAX_LISTA 200
#define MAX_TENTATIVAS 6
#define ALFABETO 26

/* Cria um arquivo padrão de palavras caso ele ainda não exista */
void garantir_arquivo_palavras(const char *nome_arquivo) {
    FILE *teste = fopen(nome_arquivo, "r");
    if (teste != NULL) {
        fclose(teste);
        return;
    }

    FILE *criacao = fopen(nome_arquivo, "w");
    if (criacao == NULL) {
        perror("Erro ao criar arquivo padrao de palavras");
        return;
    }

    const char *padrao[] = {
        "algoritmo",
        "ponteiro",
        "compilador",
        "estrutura",
        "biblioteca",
        "recursao",
        "memoria",
        "variavel"
    };

    size_t qtd = sizeof(padrao) / sizeof(padrao[0]);
    for (size_t i = 0; i < qtd; i++) {
        fprintf(criacao, "%s\n", padrao[i]);
    }

    fclose(criacao);
}

/* Carrega todas as palavras válidas do arquivo para uma matriz */
int carregar_palavras(const char *nome_arquivo, char lista[][MAX_PALAVRA], int max_palavras) {
    FILE *arq = fopen(nome_arquivo, "r");
    if (arq == NULL) {
        return 0;
    }

    int count = 0;
    while (count < max_palavras && fscanf(arq, "%49s", lista[count]) == 1) {
        if (strlen(lista[count]) > 0) {
            for (size_t i = 0; lista[count][i] != '\0'; i++) {
                lista[count][i] = (char)tolower((unsigned char)lista[count][i]);
            }
            count++;
        }
    }

    fclose(arq);
    return count;
}

/* Sorteia 'qtd' palavras distintas do arquivo e copia para 'selecionadas' */
int sortear_varias_palavras(const char *nome_arquivo,
                           char selecionadas[][MAX_PALAVRA],
                           int qtd) {
    char todas[MAX_LISTA][MAX_PALAVRA];
    int usadas[MAX_LISTA] = {0};

    int total = carregar_palavras(nome_arquivo, todas, MAX_LISTA);
    if (total <= 0) {
        return 0;
    }

    if (qtd > total) {
        printf("\nAviso: ha apenas %d palavras disponiveis em %s. Serão selecionadas %d.\n",
               total, nome_arquivo, total);
        qtd = total;
    }

    int sorteadas = 0;
    while (sorteadas < qtd) {
        int idx = rand() % total;
        if (!usadas[idx]) {
            usadas[idx] = 1;
            strcpy(selecionadas[sorteadas], todas[idx]);
            sorteadas++;
        }
    }

    return sorteadas;
}

/* Inicializa a palavra mascarada com '_' */
void inicializar_mascara(const char *secreta, char *mascara) {
    size_t len = strlen(secreta);
    for (size_t i = 0; i < len; i++) {
        mascara[i] = isalpha((unsigned char)secreta[i]) ? '_' : secreta[i];
    }
    mascara[len] = '\0';
}

/* Desenha a forca e uma barra visual de chances restantes */
void desenhar_forca(int erros, int max_erros) {
    int restantes = max_erros - erros;
    if (restantes < 0) {
        restantes = 0;
    }

    printf("\n +---+\n");
    printf(" |   |\n");
    printf(" %c   |\n", (erros >= 1) ? 'O' : ' ');
    printf("%c%c%c  |\n",
           (erros >= 3) ? '/' : ' ',
           (erros >= 2) ? '|' : ' ',
           (erros >= 4) ? '\\' : ' ');
    printf(" %c %c |\n",
           (erros >= 5) ? '/' : ' ',
           (erros >= 6) ? '\\' : ' ');
    printf("     |\n");
    printf("=========\n");

    printf("Chances: [");
    for (int i = 0; i < max_erros; i++) {
        printf("%c", (i < restantes) ? '*' : '.');
    }
    printf("] (%d/%d restantes)\n", restantes, max_erros);
}

/* Exibe o estado atual da palavra mascarada e letras já tentadas */
void exibir_estado(const char *mascara, const int *letras_usadas) {
    printf("\nPalavra: ");
    for (size_t i = 0; mascara[i] != '\0'; i++) {
        printf("%c ", mascara[i]);
    }
    printf("\n");

    printf("Letras tentadas: ");
    int alguma = 0;
    for (int i = 0; i < ALFABETO; i++) {
        if (letras_usadas[i]) {
            printf("%c ", (char)('a' + i));
            alguma = 1;
        }
    }
    if (!alguma) {
        printf("nenhuma");
    }
    printf("\n");
}

/* Verifica se a letra existe na palavra secreta; atualiza máscara e erros via ponteiros */
int processar_palpite(const char *secreta, char *mascara, char letra,
                      int *letras_usadas, int *erros) {
    int idx = letra - 'a';
    if (letras_usadas[idx]) {
        printf("Voce ja tentou a letra '%c'. Tente outra!\n", letra);
        return -1;
    }

    letras_usadas[idx] = 1;
    int acertou = 0;

    /* Percorre a palavra secreta e a máscara usando aritmética de ponteiros */
    const char *p_sec = secreta;
    char *p_masc = mascara;
    while (*p_sec != '\0') {
        if (*p_sec == letra) {
            *p_masc = letra;
            acertou = 1;
        }
        p_sec++;
        p_masc++;
    }

    if (acertou) {
        printf("Boa! A letra '%c' esta na palavra.\n", letra);
        return 1;
    } else {
        (*erros)++;
        printf("Ops! A letra '%c' nao esta na palavra.\n", letra);
        return 0;
    }
}

/* Verifica se todas as letras foram descobertas */
int palavra_completa(const char *mascara) {
    for (size_t i = 0; mascara[i] != '\0'; i++) {
        if (mascara[i] == '_') {
            return 0;
        }
    }
    return 1;
}

/* Lê uma única letra válida (a-z) do usuário */
char ler_letra(void) {
    char entrada[32];
    while (1) {
        printf("Digite uma letra (a-z): ");
        if (scanf("%31s", entrada) == 1) {
            char c = (char)tolower((unsigned char)entrada[0]);
            if (strlen(entrada) == 1 && isalpha((unsigned char)c)) {
                int ch;
                while ((ch = getchar()) != '\n' && ch != EOF) {}
                return c;
            }
        }
        printf("Entrada invalida! Digite apenas uma letra de A a Z.\n");
        int ch;
        while ((ch = getchar()) != '\n' && ch != EOF) {}
    }
}

/* Lê quantas palavras serão sorteadas para a rodada */
int ler_quantidade_palavras(int total_disponivel) {
    int qtd = 0;
    while (1) {
        printf("\nQuantas palavras deseja sortear (1 a %d)? ", total_disponivel);
        if (scanf("%d", &qtd) == 1 && qtd >= 1 && qtd <= total_disponivel) {
            int ch;
            while ((ch = getchar()) != '\n' && ch != EOF) {}
            return qtd;
        }
        printf("Quantidade invalida! Digite um numero entre 1 e %d.\n", total_disponivel);
        int ch;
        while ((ch = getchar()) != '\n' && ch != EOF) {}
    }
}

int main(void) {
    srand((unsigned int)time(NULL));
    garantir_arquivo_palavras(ARQUIVO_PALAVRAS);

    char jogar_novamente;
    do {
        char lista_temp[MAX_LISTA][MAX_PALAVRA];
        int total_arquivo = carregar_palavras(ARQUIVO_PALAVRAS, lista_temp, MAX_LISTA);

        if (total_arquivo <= 0) {
            printf("Nao foi possivel carregar palavras de %s.\n", ARQUIVO_PALAVRAS);
            return 1;
        }

        int qtd_palavras = ler_quantidade_palavras(total_arquivo);
        char palavras_sorteadas[MAX_LISTA][MAX_PALAVRA];
        int sorteadas = sortear_varias_palavras(ARQUIVO_PALAVRAS, palavras_sorteadas, qtd_palavras);

        if (sorteadas <= 0) {
            printf("Erro ao sortear palavras.\n");
            return 1;
        }

        printf("\n==============================\n");
        printf("   BEM-VINDO AO JOGO DA FORCA\n");
        printf("   Palavras sorteadas: %d\n", sorteadas);
        printf("==============================\n");

        for (int r = 0; r < sorteadas; r++) {
            char palavra_secreta[MAX_PALAVRA];
            char mascara[MAX_PALAVRA];
            int letras_usadas[ALFABETO] = {0};
            int erros = 0;

            strcpy(palavra_secreta, palavras_sorteadas[r]);
            inicializar_mascara(palavra_secreta, mascara);

            printf("\n--- Palavra %d de %d ---\n", r + 1, sorteadas);

            while (erros < MAX_TENTATIVAS && !palavra_completa(mascara)) {
                desenhar_forca(erros, MAX_TENTATIVAS);
                exibir_estado(mascara, letras_usadas);
                char palpite = ler_letra();
                processar_palpite(palavra_secreta, mascara, palpite, letras_usadas, &erros);
            }

            desenhar_forca(erros, MAX_TENTATIVAS);
            exibir_estado(mascara, letras_usadas);

            if (palavra_completa(mascara)) {
                printf("\nPARABENS! Voce acertou a palavra: %s\n", palavra_secreta);
            } else {
                printf("\nFIM DE JOGO NESTA PALAVRA! A palavra era: %s\n", palavra_secreta);
            }
        }

        printf("\nDeseja jogar novamente? (s/n): ");
        if (scanf(" %c", &jogar_novamente) != 1) {
            break;
        }
        int ch;
        while ((ch = getchar()) != '\n' && ch != EOF) {}
    } while (tolower((unsigned char)jogar_novamente) == 's');

    printf("Obrigado por jogar!\n");
    return 0;
}