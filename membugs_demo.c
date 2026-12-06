/* membugs_demo.c - Versi sederhana 3 kecacatan memori heap (sesuai modul 11).
 * Pakai argumen: ./membugs_demo 1|2|3  (1=leak, 2=use-after-free, 3=overflow)
 * Tanpa argumen: menjalankan ketiganya. */
#include <stdio.h>
#include <stdlib.h>

void leak_memory(void)
{
    int *ptr = malloc(100 * sizeof(int));   /* 400 byte */
    ptr[0] = 10;
    /* KESALAHAN 1: tidak ada free(ptr) -> Memory Leak */
}

void use_after_free(void)
{
    int *ptr = malloc(10 * sizeof(int));
    free(ptr);
    ptr[0] = 50;   /* KESALAHAN 2: Use-After-Free */
}

void invalid_pointer_write(void)
{
    int *ptr = malloc(5 * sizeof(int));
    ptr[10] = 100; /* KESALAHAN 3: Buffer Overflow (indeks 10 pada array 5) */
    free(ptr);
}

int main(int argc, char **argv)
{
    int which = (argc > 1) ? atoi(argv[1]) : 0;
    if (which == 0 || which == 1) { puts("[1] leak_memory");           leak_memory(); }
    if (which == 0 || which == 2) { puts("[2] use_after_free");        use_after_free(); }
    if (which == 0 || which == 3) { puts("[3] invalid_pointer_write"); invalid_pointer_write(); }
    puts("selesai.");
    return 0;
}
