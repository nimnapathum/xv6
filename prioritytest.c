#include "types.h"
#include "stat.h"
#include "user.h"

int
main(void)
{
    printf(1, "I'm running with ordinary priority\n");

    printf(1, "Setting priority to %d\n", setpriority(1));

    sleep(20);

    printf(1, "I'm running with priority 1\n");

    printf(1, "Setting priority to %d\n", setpriority(2));

    sleep(20);

    // This line should never execute
    printf(1, "I'm running with priority 2\n");

    exit();
}