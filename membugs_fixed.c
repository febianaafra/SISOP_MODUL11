/* membugs_fixed.c - Investigasi 11.1: versi yang sudah diperbaiki (Valgrind clean) */
#include <stdio.h>
#include <stdlib.h>

void leak_memory(void)
{
    int *ptr = malloc(100 * sizeof(int));
    if (!ptr) return;
    ptr[0] = 10;
    free(ptr);              /* FIX 1: bebaskan memori */
    ptr = NULL;
}

void use_after_free(void)
{
    int *ptr = malloc(10 * sizeof(int));
    if (!ptr) return;
    ptr[0] = 50;            /* FIX 2: tulis SEBELUM free */
    free(ptr);
    ptr = NULL;             /* cegah dangling pointer */
}

void invalid_pointer_write(void)
{
    int *ptr = malloc(5 * sizeof(int));
    if (!ptr) return;
    ptr[4] = 100;           /* FIX 3: indeks valid hanya 0..4 */
    free(ptr);
    ptr = NULL;
}

int main(void)
{
    puts("[1] leak_memory");           leak_memory();
    puts("[2] use_after_free");        use_after_free();
    puts("[3] invalid_pointer_write"); invalid_pointer_write();
    puts("selesai.");
    return 0;
}
