//
// Created by yael on 11/5/25.
//

#ifndef TPSEMAPHORE_SEMAPHORE__CLIENT_H
#define TPSEMAPHORE_SEMAPHORE__CLIENT_H
#include "segdef.h"
#endif //TPSEMAPHORE_SEMAPHORE__CLIENT_H
struct ids {
    int semid;
    int segid;
};
struct client_infos {
    struct ids ids;
    void* data_ptr;
};
struct ids getIds();
struct client_infos client_init();
void* attach(int segid);
void fill_tab(long tab[maxval] );
long average_tab( long* tab) ;
void client_loop(struct client_infos client);
void client_dispose(struct client_infos client);