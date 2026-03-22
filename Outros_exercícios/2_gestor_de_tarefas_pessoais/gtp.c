#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "commandlinereader.h" /* Biblioteca fornecida para leitura de comandos */

#define MAX_PRIORIDADE 5
#define TAMANHO_VETOR 4    /* Máximo de argumentos esperados: comando + até 2 args + NULL */
#define TAMANHO_BUFFER 256

/* Estrutura da Tarefa */
typedef struct tarefa {
    char id[256];
    time_t tempo_criacao;
    struct tarefa *proxima;
} tarefa_t;

/* Array de listas ligadas, uma para cada nível de prioridade (0 a 5) */
tarefa_t* listas_tarefas[MAX_PRIORIDADE + 1] = {NULL};

/* Comando: new <prioridade> <id> */
void new_task(int prioridade, const char* id) {
    if (prioridade < 0 || prioridade > MAX_PRIORIDADE) {
        printf("Erro: A prioridade deve estar entre 0 e %d.\n", MAX_PRIORIDADE);
        return;
    }

    tarefa_t *nova_tarefa = (tarefa_t*)malloc(sizeof(tarefa_t));
    strcpy(nova_tarefa->id, id);
    nova_tarefa->tempo_criacao = time(NULL);
    
    /* Inserir na cabeça (início) da lista para que as mais recentes fiquem primeiro */
    nova_tarefa->proxima = listas_tarefas[prioridade];
    listas_tarefas[prioridade] = nova_tarefa;
    
    printf("Tarefa '%s' adicionada com prioridade %d.\n", id, prioridade);
}

/* Comando: list <prioridade> */
void list_tasks(int min_prioridade) {
    if (min_prioridade < 0 || min_prioridade > MAX_PRIORIDADE) {
        printf("Erro: A prioridade deve estar entre 0 e %d.\n", MAX_PRIORIDADE);
        return;
    }

    /* Imprime da maior prioridade até à min_prioridade indicada */
    for (int p = MAX_PRIORIDADE; p >= min_prioridade; p--) {
        tarefa_t *atual = listas_tarefas[p];
        if (atual != NULL) {
            printf("Prioridade %d:\n", p);
            while (atual != NULL) {
                printf("  - ID: %s (Criada em: %s", atual->id, ctime(&atual->tempo_criacao));
                atual = atual->proxima;
            }
        }
    }
}

/* Comando: complete <id> */
void complete_task(const char* id) {
    for (int p = 0; p <= MAX_PRIORIDADE; p++) {
        tarefa_t *atual = listas_tarefas[p];
        tarefa_t *anterior = NULL;

        while (atual != NULL) {
            if (strcmp(atual->id, id) == 0) {
                /* Tarefa encontrada, removê-la da lista */
                if (anterior == NULL) {
                    listas_tarefas[p] = atual->proxima; /* Era o primeiro elemento (cabeça) */
                } else {
                    anterior->proxima = atual->proxima; /* Estava no meio ou no fim da lista */
                }
                free(atual);
                printf("Tarefa '%s' concluída e removida.\n", id);
                return;
            }
            anterior = atual;
            atual = atual->proxima;
        }
    }
    /* Se o ciclo terminar sem o 'return' acima, significa que a tarefa não foi encontrada */
    printf("TAREFA INEXISTENTE\n"); 
}

int main() {
    char buffer[TAMANHO_BUFFER];
    char *argumentos[TAMANHO_VETOR];

    printf("Gestor de Tarefas Pessoais Iniciado.\n");
    printf("Comandos disponíveis: 'new <prioridade> <id>', 'list <prioridade>', 'complete <id>', 'exit'\n");

    while (1) {
        printf("> ");
        
        /* Lê a linha e divide os argumentos usando a biblioteca fornecida */
        int numArgs = readLineArguments(argumentos, TAMANHO_VETOR, buffer, TAMANHO_BUFFER);

        /* Ignora inputs vazios (apenas carregar no Enter) */
        if (numArgs <= 0 || argumentos[0] == NULL) {
            continue; 
        }

        /* Encaminha a execução com base no comando introduzido */
        if (strcmp(argumentos[0], "new") == 0) {
            if (numArgs >= 3) {
                int prioridade = atoi(argumentos[1]); /* Converte a string da prioridade para inteiro */
                new_task(prioridade, argumentos[2]);
            } else {
                printf("Erro: Faltam argumentos. Uso correto: new <prioridade> <id>\n");
            }
        } 
        else if (strcmp(argumentos[0], "list") == 0) {
            if (numArgs >= 2) {
                int prioridade = atoi(argumentos[1]);
                list_tasks(prioridade);
            } else {
                printf("Erro: Falta argumento. Uso correto: list <prioridade>\n");
            }
        } 
        else if (strcmp(argumentos[0], "complete") == 0) {
            if (numArgs >= 2) {
                complete_task(argumentos[1]);
            } else {
                printf("Erro: Falta argumento. Uso correto: complete <id>\n");
            }
        } 
        else if (strcmp(argumentos[0], "exit") == 0) {
            break; /* Sai do ciclo infinito e termina o programa */
        } 
        else {
            printf("Comando desconhecido.\n");
        }
    }
    
    return 0;
}