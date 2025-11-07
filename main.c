#include <stdio.h>
#include "segdef.h"
#include "semaphore_client.h"
int main(void) {
    printf("Hello, World!\n");
    struct client_infos client= client_init();
    client_loop(client);
    client_dispose(client);
    return 0;
}