/* segfault_demo.c - NULL pointer dereference untuk latihan GDB backtrace */
#include <stdio.h>

void crash_function(int *ptr)
{
    *ptr = 42;              /* crash: ptr == NULL */
}

void middle_function(int *ptr)
{
    crash_function(ptr);
}

int main(void)
{
    int *p = NULL;
    printf("Memanggil middle_function(NULL)...\n");
    middle_function(p);
    printf("tidak akan tercetak\n");
    return 0;
}
