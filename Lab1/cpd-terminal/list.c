/*
 * list.c - implementation of the integer list functions 
 */


#include <stdlib.h>
#include <stdio.h>
#include <time.h>
#include "list.h"



list_t* lst_new()
{
   list_t *list;
   list = (list_t*) malloc(sizeof(list_t));
   list->first = NULL;
   return list;
}


void lst_destroy(list_t *list)
{
	struct lst_iitem *item, *nextitem;

	item = list->first;
	while (item != NULL){
		nextitem = item->next;
		free(item);
		item = nextitem;
	}
	free(list);
}


void insert_new_process(list_t *list, int pid, time_t starttime)
{
	lst_iitem_t *item;

	item = (lst_iitem_t *) malloc (sizeof(lst_iitem_t));
	item->pid = pid;
	item->starttime = starttime;
	item->endtime = 0;
	item->next = list->first;
	list->first = item;
}

//-----------------AQUI-----------------//

void update_terminated_process(list_t *list, int pid, time_t endtime)
{
    lst_iitem_t *atual = list->first;
    
    /* Percorre a lista ligada para encontrar o processo */
    while (atual != NULL) {
        if (atual->pid == pid) {
            atual->endtime = endtime;
            printf("Processo %d atualizado com o tempo de fim.\n", pid);
            return; /* Sai da função assim que for encontrado */
        }
        atual = atual->next; /* Avança para o próximo elemento */
    }
    
    /* Opcional: Se o processo não for encontrado */
    printf("Processo com pid: %d não encontrado na lista.\n", pid);
}

//-----------------FIM AQUI-----------------//

void lst_print(list_t *list)
{
	lst_iitem_t *item;

	printf("Process list with start and end time:\n");
	item = list->first;
	/*while(1){*/ /* use it only to demonstrate gdb potencial */
	while (item != NULL){
		printf("%d\t%s", item->pid, ctime(&(item->starttime)));
		printf("\t%s", ctime(&(item->endtime)));
		item = item->next;
	}
	printf("-- end of list.\n");
}
