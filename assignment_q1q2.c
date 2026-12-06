/* assignment_q1q2.c - Packt ch5 assignments Q1 & Q2 (versi bug) dan perbaikannya */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* Q1 (BUG): mengembalikan alamat variabel lokal (stack) -> use-after-return */
char *bar(void)
{
    char theanswer[128];
    strncpy(theanswer, "THE ANSWER IS 42!", 127);
    return theanswer;
}

/* Q2 (BUG): malloc tidak pernah di-free -> memory leak */
char *bar2(void)
{
    char *theanswer = malloc(128);
    strncpy(theanswer, "THE ANSWER IS 42!", 127);
    return theanswer;
}

/* FIX Q1: pemanggil menyediakan buffer */
void bar_fixed(char *buf, size_t n)
{
    strncpy(buf, "THE ANSWER IS 42!", n - 1);
    buf[n - 1] = '\0';
}

int main(int argc, char **argv)
{
    int t = (argc > 1) ? atoi(argv[1]) : 3;
    if (t == 1) printf("1. the ans = %s\n", bar());          /* bug */
    if (t == 2) printf("2. the ans = %s\n", bar2());         /* bug: leak */
    if (t == 3) {
        char buf[128];
        bar_fixed(buf, sizeof buf);
        printf("1-fixed. the ans = %s\n", buf);
        char *p = malloc(128);                               /* Q2 fix: free */
        if (p) { strncpy(p, "THE ANSWER IS 42!", 127); p[127] = '\0';
                 printf("2-fixed. the ans = %s\n", p); free(p); }
    }
    return 0;
}
