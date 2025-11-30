#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

typedef struct {
    char nome[30];
    char tipo[20];
    int quantidade;
    int prioridade;
} Item;

void limparBufferEntrada() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

//Funções lista-sequencial
void inserirItem(Item mochila[], int *tamanho);
void removerItem(Item mochila[], int *tamanho);
int retornarPosicao(Item mochila[], char nome[], int tamanho);
void listarItens(Item mochila[], int tamanho);
void trocarItens(Item *primeiro, Item *segundo);
void bubbleSort(Item mochila[], int tamanho, int *contador, double *tempo);
void insertionSort(Item mochila[], int tamanho, int *contador, double *tempo);
void selectionSort(Item mochila[], int tamanho, int *contador, double *tempo);
void ordenarItens(Item mochila[], int tamanho);
int ordemAlfabetica(Item *mochila, int tamanho);
void buscaBinaria(Item *mochila, int tamanho);


int main() {
    int opcao;
    int tamanhoMochila = 0;
    Item mochila[20] = {};

    do {
        printf("\n======================================\n MOCHILA DE SOBREVIVENCIA - CODIGO DA ILHA \n======================================\n");
        printf("Itens na mochila: %d/20\n", tamanhoMochila);

        printf("\n1. Adicionar componente\n");
        printf("2. Descartar componente\n");
        printf("3. Listar componentes (inventario)\n");
        printf("4. Organizar mochila (ordernar componentes)\n");
        printf("5. Busca binaria por componente-chave (por nome)\n");
        printf("0. ATIVAR TORRE DE FUGA (sair)\n");

        printf("------------------------------------- \nEscolha uma opcao: ");
        scanf("%d", &opcao);
        limparBufferEntrada();

        switch (opcao) {
            case 0:
                printf("\nSaindo...\n");
                break;

            case 1:
                inserirItem(mochila, &tamanhoMochila);
                break;
                
            case 2:
                removerItem(mochila, &tamanhoMochila);
                break;

            case 3:
                listarItens(mochila, tamanhoMochila);
                break;

            case 4:
                ordenarItens(mochila, tamanhoMochila);
                break;

            case 5:
                buscaBinaria(mochila, tamanhoMochila);
                break;
            
            default:
                printf("\nOpcao invalida, tente novamente.\n");
                break;
        }
    } while (opcao != 0);

    return 0;
}

void listarItens(Item mochila[], int tamanho) {
    printf("\n--- ITENS NA MOCHILA (%d/20) ---\n", tamanho);
    printf("------------------------------------------------------------------------------------------------\n");
    printf("NOME \t\t\t| TIPO \t\t\t| QUANTIDADE \t\t| PRIORIDADE\n");
    printf("------------------------------------------------------------------------------------------------\n");

    for (int i = 0; i < tamanho; i++) {
        printf("%s \t\t\t| %s \t\t\t| %d \t\t\t| %d\n", mochila[i].nome, mochila[i].tipo, mochila[i].quantidade, mochila[i].prioridade);
    }
}

void inserirItem(Item mochila[], int *tamanho) {
    if (*tamanho >= 20) {
        printf("Mochila cheia! Descarte um item primeiro.\n");
        return;
    }

    printf("\n--- Adicionar novo Componente ---\n");
    printf("Nome: ");
    scanf("%s", mochila[*tamanho].nome);

    printf("Tipo (eletronico, estrutural, energia): ");
    scanf("%s", mochila[*tamanho].tipo);

    printf("Quantidade: ");
    scanf("%d", &mochila[*tamanho].quantidade);

    printf("Prioridade de Montagem (1-5): ");
    scanf("%d", &mochila[*tamanho].prioridade);

    printf("\nItem %s adicionado com sucesso!\n", mochila[*tamanho].nome);
    (*tamanho)++;

    return;
}

void removerItem(Item mochila[], int *tamanho) {
    char itemNome[30];
    int itemPosicao = 0;
    printf("\n--- Remover Item ---\n");
    printf("Digite o nome do item a ser removido: ");
    scanf("%s", itemNome);

    itemPosicao = retornarPosicao(mochila, itemNome, *tamanho);
    if (itemPosicao == -1) {
        printf("\nItem %s nao encontrado.\n", itemNome);
        return;
    }

    for (int i = itemPosicao; i < *tamanho; i++) {
        mochila[i] = mochila[i+1];
    }   
    (*tamanho)--;
    listarItens(mochila, *tamanho);
}

int retornarPosicao(Item mochila[], char nome[], int tamanho) {
    for (int i = 0; i < tamanho; i++) {
        if (strcmp(mochila[i].nome, nome) == 0) {
            return i;
        }
    }
    //retorna -1 caso não encontre a str
    return -1;
}

void trocarItens(Item *primeiro, Item *segundo) {
    Item aux = *primeiro;
    *primeiro = *segundo;
    *segundo = aux;
}

void bubbleSort(Item mochila[], int tamanho, int *contador, double *tempo) {
    clock_t t_inicial = clock();
    for (int i = 0; i < tamanho - 1; i++) {
        for (int j = 0; j < tamanho - 1 - i; j++) {
            if (strcmp(mochila[j].nome, mochila[j+1].nome) > 0) {
                trocarItens(&mochila[j], &mochila[j+1]);
            }
            (*contador)++;
        }
    }
    clock_t t_final = clock();
    *tempo = (double)(t_final - t_inicial) / CLOCKS_PER_SEC;
}

void insertionSort(Item mochila[], int tamanho, int *contador, double *tempo) {
    clock_t t_inicial = clock();
    for (int i = 1; i < tamanho; i++) {
        Item chave = mochila[i];
        int j = i - 1;

        while (j >= 0 && strcmp(mochila[j].nome, chave.nome) > 0 ) {
            mochila[j+1] = mochila[j];
            j--;
            (*contador)++;
        }
        mochila[j+1] = chave;
    }
    clock_t t_final = clock();
    *tempo = (double)(t_final - t_inicial) / CLOCKS_PER_SEC;
}

void selectionSort(Item mochila[], int tamanho, int *contador, double *tempo) {
    clock_t t_inicial = clock();
    for (int i = 0; i < tamanho - 1; i++){
        int maiorIndice = i;
        for (int j = i + 1; j < tamanho; j++){
            if (mochila[maiorIndice].prioridade < mochila[j].prioridade) maiorIndice = j;
            (*contador)++;
        }

        if (maiorIndice != i) trocarItens(&mochila[maiorIndice], &mochila[i]);
    }
    clock_t t_final = clock();
    *tempo = (double)(t_final - t_inicial) / CLOCKS_PER_SEC;
}

void ordenarItens(Item mochila[], int tamanho) {
    int opcao;
    int contador_comp = 0;
    double t_total;

    printf("\n--- Estrategia de Organizacao ---\n");
    
    printf("Como deseja ordenar os componentes?\n");
    printf("1. Por Nome (ordem alfabetica)\n");
    printf("2. Por Tipo\n");
    printf("3. Por Prioridade de Montagem\n");
    printf("0. Cancelar\n");

    printf("Escolha o criterio: ");
    scanf("%d", &opcao);

    switch (opcao) {
        case 1: //NOME
            bubbleSort(mochila, tamanho, &contador_comp, &t_total);
            printf("Mochila organizada por NOME.\n");
            printf("Analise de Desempenho: Foram necessarias %d comparacoes.\n", contador_comp);
            printf("Tempo gasto: %lf", t_total);
            break;

        case 2: //TIPO
            insertionSort(mochila, tamanho, &contador_comp, &t_total);
            printf("Mochila organizada por TIPO.\n");
            printf("Analise de Desempenho: Foram necessarias %d comparacoes.\n", contador_comp);
            printf("Tempo gasto: %lf", t_total);
            break;

        case 3: //PRIORIDADE
            selectionSort(mochila, tamanho, &contador_comp, &t_total);
            printf("Mochila organizada por PRIORIDADE.\n");
            printf("Analise de Desempenho: Foram necessarias %d comparacoes.\n", contador_comp);
            printf("Tempo gasto: %lf", t_total);
            break;

        default:
            printf("\nRetornando.\n");
            break;
    }
}

int ordemAlfabetica(Item *mochila, int tamanho) {
    for (int i = 0; i < tamanho - 1; i++) {
        if (strcmp(mochila[i].nome, mochila[i+1].nome) > 0 ) {
            return -1; //Retorna -1 caso não esteja ordenada
        }
    }

    return 1;
}

void buscaBinaria(Item *mochila, int tamanho) {
    int inicio = 0;
    int fim = tamanho - 1;
    char chave[30];

    if (ordemAlfabetica(mochila, tamanho) == -1) {
        printf("ALERTA: A busca binaria requer que a mochila esteja ordenada por NOME.\n");
        printf("Use a opcao 4 para organizar a mochila primeiro.\n");
        return;
    }

    printf("\n--- Busca Binaria por Componente-Chave ---\n");

    printf("Nome do componente a buscar: ");
    scanf("%s", chave);

    while (inicio <= fim) {
        int meio = (inicio+fim) / 2;

        if (strcmp(mochila[meio].nome, chave) == 0) {
            printf("\n--- Componente-Chave encontrado! ---\n");
            printf("Nome: %s, Tipo: %s, Qtd: %d, Prio: %d\n", mochila[meio].nome, mochila[meio].tipo, mochila[meio].quantidade, mochila[meio].prioridade);
            break;
        } else if (strcmp(mochila[meio].nome, chave) < 0) {
            inicio = meio + 1;
        } else {
            fim = meio - 1;
        }
    }
}