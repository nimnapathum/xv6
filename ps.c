#include "types.h"
#include "stat.h"
#include "user.h"
#include "ps.h"

#define MAX_PROCS 64

char *
state_name(int state)
{
    switch (state)
    {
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

int main(void)
{
    struct procinfo processes[MAX_PROCS];
    int count;
    int i;

    count = getprocs(processes, MAX_PROCS);

    if (count < 0)
    {
        printf(2, "ps: failed to retrieve process information\n");
        exit();
    }

    printf(1, "\n");
    printf(1, "PID\tPPID\tSTATE\t\tMEMORY\tKILLED\tNAME\n");

    printf(1, "---------------------------------------------------------------\n");

    for (i = 0; i < count; i++)
    {

        char *st = state_name(processes[i].state);
        int pad;

        printf(1, "%d\t%d\t%s", processes[i].pid, processes[i].ppid, st);

        // xv6 printf has no field widths: pad STATE to 16 columns manually
        for (pad = strlen(st); pad < 16; pad++)
            printf(1, " ");

        printf(1, "%d\t%s\t%s\n",
               (int)processes[i].memory,
               processes[i].killed ? "YES" : "NO",
               processes[i].name);
    }

    exit();
}