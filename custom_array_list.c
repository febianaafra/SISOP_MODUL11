/* custom_array_list.c - Array dinamis (ArrayList) berbasis malloc/realloc/free.
 * Diuji bebas leak dengan Valgrind. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    int    *data;
    size_t  size;       /* jumlah elemen terpakai */
    size_t  capacity;   /* kapasitas alokasi */
} ArrayList;

int al_init(ArrayList *al, size_t cap)
{
    if (cap == 0) cap = 4;
    al->data = malloc(cap * sizeof *al->data);
    if (!al->data) return -1;
    al->size = 0;
    al->capacity = cap;
    return 0;
}

int al_push(ArrayList *al, int value)
{
    if (al->size == al->capacity) {              /* penuh -> gandakan */
        size_t newcap = al->capacity * 2;
        int *tmp = realloc(al->data, newcap * sizeof *tmp);
        if (!tmp) return -1;                     /* data lama tetap utuh */
        al->data = tmp;
        al->capacity = newcap;
    }
    al->data[al->size++] = value;
    return 0;
}

int al_get(const ArrayList *al, size_t idx, int *out)
{
    if (idx >= al->size) return -1;              /* cek batas */
    *out = al->data[idx];
    return 0;
}

int al_remove_at(ArrayList *al, size_t idx)
{
    if (idx >= al->size) return -1;
    memmove(&al->data[idx], &al->data[idx + 1],
            (al->size - idx - 1) * sizeof *al->data);
    al->size--;
    return 0;
}

void al_free(ArrayList *al)
{
    free(al->data);
    al->data = NULL;                             /* cegah dangling pointer */
    al->size = al->capacity = 0;
}

int main(void)
{
    ArrayList al;
    if (al_init(&al, 2) != 0) { perror("al_init"); return 1; }

    for (int i = 0; i < 1000; i++)
        if (al_push(&al, i * 2) != 0) { perror("al_push"); al_free(&al); return 1; }
    printf("setelah push: size=%zu capacity=%zu\n", al.size, al.capacity);

    int v;
    al_get(&al, 10, &v);
    printf("al_get(10) = %d (harus 20)\n", v);

    al_remove_at(&al, 0);                        /* buang elemen pertama */
    al_get(&al, 0, &v);
    printf("setelah remove_at(0): size=%zu, al_get(0) = %d (harus 2)\n", al.size, v);

    printf("al_get(99999) -> %s\n", al_get(&al, 99999, &v) ? "ditolak (di luar batas)" : "SALAH");

    al_free(&al);
    printf("selesai, memori dibebaskan.\n");
    return 0;
}
