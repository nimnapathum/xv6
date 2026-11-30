#include "types.h"
#include "user.h"

int main(void){
    int result = mysyscall();
    printf(1, "System call returned : %d\n", result);
    exit();
}