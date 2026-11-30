#include "types.h"
#include "stat.h"
#include "user.h"
#include "ps.h"

#define MAX_PROCS 64

char * state_name(int state) {
    switch (state){
    case 0:
        return "UNUSED";
    case 1:
        return "EMBRYO";
    case 2:
        return "SLEEPING";
    case 3:
        return "RUNNABLE";
    case 4:
        return "RUNNING";
    case 5:
        return "ZOMBIE";
    default:
        return "UNKNOWN";
    }
}

int main(void) {
    struct procinfo processes[MAX_PROCS];
    int count;
    int i;

    count = getprocs(processes, MAX_PROCS);

    if (count < 0){
        printf(2, "ps: failed to get process information\n");
        exit();
    }

    printf(1, "PID\tSTATE\t\tNAME\n");

    for (i = 0; i < count; i++){
        printf(1, "%d\t%s\t%s\n",
               processes[i].pid,
               state_name(processes[i].state),
               processes[i].name);
    }
    exit();
}


