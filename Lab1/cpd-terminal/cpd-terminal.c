#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>
#include <pthread.h>
#include <time.h>
#include "../commandlinereader/commandlinereader.h"
#include "list.h"

#define MAX_ARGS 7 /* 1 comando + até 5 argumentos + 1 NULL obrigatório */
#define BUFFER_SIZE 256

/* --- VARIÁVEIS PARTILHADAS (Global) --- */
list_t *lista_processos;
int numChildren = 0;   /* Conta os processos em execução */
int a_sair = 0;        /* Flag (bandeira) para avisar a monitora que queremos fechar */

/* Trinco (Mutex) para proteger as variáveis partilhadas */
pthread_mutex_t trinco;

/* --- TAREFA MONITORA --- */
void* tarefa_monitora(void* arg) {
    int estado_filho;
    pid_t pid_terminado;

    while (1) {
        /* Trancamos o trinco para ler as variáveis partilhadas com segurança */
        pthread_mutex_lock(&trinco);
        int num_atuais = numChildren;
        int sair_agora = a_sair;
        pthread_mutex_unlock(&trinco);

        /* Se o utilizador escreveu 'exit' E já não há processos a correr, a monitora termina */
        if (num_atuais == 0 && sair_agora == 1) {
            break; 
        }

        if (num_atuais == 0) {
            /* Se não há filhos a correr, dorme 1 segundo para evitar espera ativa que gasta CPU */
            sleep(1); 
        } else {
            /* Fica à espera que QUALQUER processo filho termine */
            pid_terminado = wait(&estado_filho); 
            
            if (pid_terminado > 0) {
                time_t tempo_fim = time(NULL); /* Regista o tempo exato em que terminou */
                
                /* Trancamos para atualizar a lista e o contador */
                pthread_mutex_lock(&trinco);
                update_terminated_process(lista_processos, pid_terminado, tempo_fim);
                numChildren--;
                pthread_mutex_unlock(&trinco);
            }
        }
    }
    return NULL;
}

/* --- TAREFA PRINCIPAL (MAIN) --- */
int main() {
    char buffer[BUFFER_SIZE];
    char *argumentos[MAX_ARGS];
    pthread_t monitor_tid; /* ID da thread monitora */

    /* Inicializações */
    lista_processos = lst_new();
    pthread_mutex_init(&trinco, NULL); /* Inicia o trinco */

    /* Cria a Tarefa Monitora em segundo plano */
    if (pthread_create(&monitor_tid, NULL, tarefa_monitora, NULL) != 0) {
        perror("Erro ao criar a tarefa monitora");
        exit(1);
    }

    printf("Bem-vindo ao cpd-terminal!\n");
    printf("Introduza um comando (ex: fibonacci 1000) ou 'exit' para sair.\n");

    /* Ciclo Principal de leitura de comandos */
    while (1) {
        printf("cpd-terminal> ");
        int numArgs = readLineArguments(argumentos, MAX_ARGS, buffer, BUFFER_SIZE);

        if (numArgs <= 0 || argumentos[0] == NULL) continue; /* Enter vazio */

        if (strcmp(argumentos[0], "exit") == 0) {
            /* Avisa a tarefa monitora para se preparar para sair */
            pthread_mutex_lock(&trinco);
            a_sair = 1;
            pthread_mutex_unlock(&trinco);
            break; /* Sai do ciclo do teclado */
        }

        /* Se for um comando normal, criamos um Processo Filho */
        pid_t pid = fork();

        if (pid < 0) {
            /* Erro no fork */
            fprintf(stderr, "Erro ao criar processo filho.\n");
        } 
        else if (pid == 0) {
            /* CÓDIGO DO FILHO: Executa o programa pedido */
            execvp(argumentos[0], argumentos);
            
            /* Se o execvp falhar (ex: programa não existe), dá erro e o filho MORRE (não fechar o terminal pai) */
            fprintf(stderr, "Erro: Comando '%s' não encontrado.\n", argumentos[0]);
            exit(1); 
        } 
        else {
            /* CÓDIGO DO PAI: Regista o novo processo na lista */
            time_t tempo_inicio = time(NULL);
            
            pthread_mutex_lock(&trinco);
            insert_new_process(lista_processos, pid, tempo_inicio);
            numChildren++; /* Aumenta o contador de filhos a correr */
            pthread_mutex_unlock(&trinco);
        }
    }

    /* --- FASE DE ENCERRAMENTO (EXIT) --- */
    printf("A aguardar que os processos pendentes terminem...\n");
    
    /* O pai espera que a tarefa monitora termine de vigiar os últimos filhos */
    pthread_join(monitor_tid, NULL); 

    /* Imprimir o relatório final pedido no guião */
    printf("\n--- RELATÓRIO FINAL DE EXECUÇÃO ---\n");
    lst_iitem_t *atual = lista_processos->first;
    while (atual != NULL) {
        double tempo_total = difftime(atual->endtime, atual->starttime);
        printf("PID: %d | Tempo de Execução: %.0f segundos\n", atual->pid, tempo_total);
        atual = atual->next;
    }

    /* Limpeza de memória final */
    lst_destroy(lista_processos);
    pthread_mutex_destroy(&trinco);
    
    printf("cpd-terminal encerrado com sucesso.\n");
    return 0;
}