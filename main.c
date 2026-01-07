#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define TAM 10   // Tamanho da tabela hash

/* Estrutura do Estudante */
typedef struct Estudante {
    int matricula;              // Chave
    char nome[50];              // Valor
    struct Estudante *prox;     // Ponteiro para tratar colisões
} Estudante;

/* Tabela Hash */
Estudante *tabela[TAM];

/* Inicializa a tabela com NULL */
void inicializarTabela() {
    for (int i = 0; i < TAM; i++) {
        tabela[i] = NULL;
    }
}

/* Função Hash */
int funcaoHash(int matricula) {
    return matricula % TAM;
}

/* Inserir estudante na tabela hash */
void inserirEstudante(int matricula, char nome[]) {
    int indice = funcaoHash(matricula);

    Estudante *novo = (Estudante *) malloc(sizeof(Estudante));
    if (novo == NULL) {
        printf("Erro ao alocar memória.\n");
        return;
    }

    novo->matricula = matricula;
    strcpy(novo->nome, nome);

    /* Encadeamento separado */
    novo->prox = tabela[indice];
    tabela[indice] = novo;

    printf("Estudante inserido com sucesso!\n");
}

/* Buscar estudante pela matrícula */
Estudante* buscarEstudante(int matricula) {
    int indice = funcaoHash(matricula);
    Estudante *atual = tabela[indice];

    while (atual != NULL) {
        if (atual->matricula == matricula) {
            return atual;
        }
        atual = atual->prox;
    }

    return NULL;
}

/* Remover estudante da tabela */
void removerEstudante(int matricula) {
    int indice = funcaoHash(matricula);
    Estudante *atual = tabela[indice];
    Estudante *anterior = NULL;

    while (atual != NULL) {
        if (atual->matricula == matricula) {
            if (anterior == NULL) {
                tabela[indice] = atual->prox;
            } else {
                anterior->prox = atual->prox;
            }
            free(atual);
            printf("Estudante removido com sucesso!\n");
            return;
        }
        anterior = atual;
        atual = atual->prox;
    }

    printf("Estudante não encontrado.\n");
}

/* Mostrar conteúdo da tabela hash */
void mostrarTabela() {
    for (int i = 0; i < TAM; i++) {
        printf("[%d]: ", i);
        Estudante *atual = tabela[i];
        while (atual != NULL) {
            printf("(%d - %s) -> ", atual->matricula, atual->nome);
            atual = atual->prox;
        }
        printf("NULL\n");
    }
}

/* Função principal */
int main() {
    int opcao, matricula;
    char nome[50];
    Estudante *resultado;

    inicializarTabela();

    do {
        printf("\n==== MENU ====\n");
        printf("1. Inserir estudante\n");
        printf("2. Buscar estudante\n");
        printf("3. Remover estudante\n");
        printf("4. Mostrar tabela hash\n");
        printf("0. Sair\n");
        printf("Escolha uma opcao: ");
        scanf("%d", &opcao);

        switch (opcao) {
            case 1:
                printf("Matricula: ");
                scanf("%d", &matricula);
                printf("Nome: ");
                scanf(" %[^\n]", nome);
                inserirEstudante(matricula, nome);
                break;

            case 2:
                printf("Matricula para buscar: ");
                scanf("%d", &matricula);
                resultado = buscarEstudante(matricula);
                if (resultado != NULL) {
                    printf("Encontrado: %s\n", resultado->nome);
                } else {
                    printf("Estudante nao encontrado.\n");
                }
                break;

            case 3:
                printf("Matricula para remover: ");
                scanf("%d", &matricula);
                removerEstudante(matricula);
                break;

            case 4:
                mostrarTabela();
                break;

            case 0:
                printf("Encerrando programa...\n");
                break;

            default:
                printf("Opcao invalida.\n");
        }

    } while (opcao != 0);

    return 0;
}
