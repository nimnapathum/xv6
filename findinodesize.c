#include "types.h"
#include "stat.h"
#include "user.h"

int main(void)
{
    mkdir("home");
    mkdir("home/ucsc");
    int size = getinodesize("home/ucsc");
    printf(1, "Size of home/ucsc: %d bytes\n",
           size);
    exit();
}

