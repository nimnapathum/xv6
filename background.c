
#include "types.h"
#include "stat.h"
#include "user.h"

int main(void)
{
    printf(1, "Background service started...\n");

    if (fork() > 0)
        exit(); // parent returns control to init

    while (1) // child: the actual service
        sleep(5);
}
