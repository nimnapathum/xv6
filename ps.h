#ifndef PS_H
#define PS_H

#include "types.h"

struct procinfo {
    int pid;
    int ppid;
    int state;
    uint memory;
    int killed;
    char name[16];
};

#endif