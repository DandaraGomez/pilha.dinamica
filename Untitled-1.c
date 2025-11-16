#include <stdio.h>
#include <stdlib.h>

typedef struct No {
    int valor;
    struct No *proximo;
} No;

No *topo = NULL; 

void inserirElemPilhaPUSH(int novoValor) {
    No *novoNo = (No*) malloc(sizeof(No));
    
    if (novoNo == NULL) {
        printf("Erro de memoria! PUSH falhou.\n");
        return;
    }
    novoNo->valor = novoValor;

    novoNo->proximo = topo; 
    topo = novoNo;
    printf("PUSH: O valor %d foi adicionado ao topo.\n", novoValor);
}

void excluirElemPilhaPOP() {
    if (topo == NULL) {
        printf("POP: A Pilha esta vazia, nao ha o que remover.\n");
        return;
    }
    
    No *noRemovido = topo;
    int valorRemovido = noRemovido->valor;

    topo = topo->proximo;
    
    free(noRemovido);
    printf("POP: O valor %d foi removido do topo.\n", valorRemovido);
}

void exibirPilha() {
    if (topo == NULL) {
        printf("Pilha vazia.\n");
        return;
    }
    
    printf("\n--- Conteudo da Pilha ---\n");
    No *atual = topo;
    
    while (atual != NULL) {
        printf("| %d | <-- Topo\n", atual->valor);
        atual = atual->proximo;
    }
    printf("-------------------------\n");
}

int verificarTamanhoPilha() {
    int count = 0;
    No *atual = topo;
    while (atual != NULL) {
        count++;
        atual = atual->proximo;
    }
    return count;
}

void reinicializarPilha() {
    No *atual = topo;
    No *proximo;
    while (atual != NULL) {
        proximo = atual->proximo;
        free(atual);
        atual = proximo; 
    }
    topo = NULL;
    printf("Pilha completamente reinicializada (limpa).\n");
}

int main() {
    int opcao, valor;
    
    do {
        printf("\n========= MENU PILHA DINAMICA =========\n");
        printf("1) (Ja inicializada)\n");
        printf("2) verificar Tamanho Pilha\n");
        printf("3) exibir Pilha\n");
        printf("4) PUSH (Inserir)\n");
        printf("5) POP (Excluir)\n");
        printf("6) reinicializar Pilha\n");
        printf("0) Sair\n");
        printf("Escolha: ");
        scanf("%d", &opcao);

        switch (opcao) {
            case 2:
                printf("Tamanho atual: %d elementos.\n", verificarTamanhoPilha());
                break;
            case 3:
                exibirPilha();
                break;
            case 4:
                printf("Valor para PUSH: ");
                scanf("%d", &valor);
                inserirElemPilhaPUSH(valor);
                break;
            case 5:
                excluirElemPilhaPOP();
                break;
            case 6:
                reinicializarPilha();
                break;
            case 0:
                printf("Saindo do programa. Liberando memoria restante...\n");
                reinicializarPilha();
                break;
            default:
                printf("Opcao invalida.\n");
        }
    } while (opcao != 0);
    
    return 0;
}