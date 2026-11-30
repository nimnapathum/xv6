#include "types.h"
#include "stat.h"
#include "user.h"

int main(void)
{
    printf(1, "Kernel Start Virtual Address : 0x%x\n", getkernelstartaddr());
    printf(1, "Kernel End Virtual Address   : 0x%x\n", getkernelendaddr());
    printf(1, "Kernel Variable Address      : 0x%x\n", getkernelvariaddr());
    printf(1, "sys_fork System Call Address : 0x%x\n", getsyscalladdr());
    exit();
}