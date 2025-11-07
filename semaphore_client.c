

#include "semaphore_client.h"
#include <unistd.h>
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

//----------init
struct client_infos client_init() {
    struct client_infos client;
    client.ids = getIds();
    client.data_ptr = attach(client.ids.segid);
    init_rand();
    return client;
}

struct ids getIds() {
    struct ids ids;

    if ((ids.segid=shmget(cle,sizeof(struct shmseg), 0))==-1){
        perror("shmget");
        exit(-1);
    }
    printf("%s%d\n","L'identifiant segment est ",ids.segid);

    if ((ids.semid=semget(cle,1, 0))==-1){
        perror("semget");
        exit(-1);
    }
    printf("%s%d\n","L'identifiant sémaphore est ",ids.semid);
    return ids;
}

void* attach(int segid) {
    void* ptr = shmat(segid, NULL, 0);
    if(ptr == (void*)-1) {
        perror("shmat");
        exit(-1);
    }
    return ptr;
}
//----------endinit



//---------segment

void fill_segment (struct shmseg* segment) {
    segment->pid=getpid();

    segment->req=1;
    long tab[maxval];
    fill_tab(tab);
    memcpy(segment->tab,tab,sizeof(long)*maxval);
}

void fill_tab(long* tab) {
    for (int i=0 ;i<maxval;i++) {
        tab[i] = getrand();
    }

}
long average_tab( long* tab) {
    long acc=0;
    for (int i=0 ; i<maxval;i++) {
        acc+=tab[i];

    }

    return acc/maxval;
}

//----------server interactions

void client_loop(struct client_infos client) {
    struct shmseg* segment=(struct shmseg*) client.data_ptr;
    long avg;

    acq_sem(client.ids.semid,seg_dispo);

    fill_segment (segment);
    avg=average_tab(segment->tab);

    acq_sem(client.ids.semid,seg_init);
    wait_sem(client.ids.semid,res_ok);
    lib_sem(client.ids.semid,seg_init);
    lib_sem(client.ids.semid,seg_dispo);
    printf("client %ld   |   serveur %ld",avg,segment->result);

}

void client_dispose(struct client_infos client) {
    if (shmdt(client.data_ptr)==-1) {
        perror("shmdt");
        exit(-1);
    }
}