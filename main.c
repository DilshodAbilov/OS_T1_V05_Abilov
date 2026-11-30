#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <limits.h>

#define MAX 100
#define BUF 2048

static int satr_oqi(char *buf, int hajm)
{
    if (fgets(buf, hajm, stdin) == NULL)
        return -1;

    char *nl = strchr(buf, '\n');
    if (nl != NULL) {
        *nl = '\0';
        if (nl > buf && *(nl - 1) == '\r')
            *(nl - 1) = '\0';
        return 1;
    }

    int c;
    while ((c = getchar()) != '\n' && c != EOF)
        ;
    return 0;
}

static int son_ajrat(const char *s, char **oxiri, int *qiymat)
{
    errno = 0;
    long v = strtol(s, oxiri, 10);

    if (*oxiri == s)
        return 0;
    if (errno == ERANGE || v < INT_MIN || v > INT_MAX)
        return 0;

    *qiymat = (int)v;
    return 1;
}

static int faqat_boshliq(const char *s)
{
    while (*s == ' ' || *s == '\t' || *s == '\r')
        s++;
    return *s == '\0';
}

static int olcham_oqi(int *n)
{
    char buf[BUF];
    char *oxiri;

    printf("Massiv o'lchami N (1..%d): ", MAX);
    int r = satr_oqi(buf, BUF);
    if (r == -1)
        return -1;
    if (r == 0) {
        printf("Xato: kiritilgan satr juda uzun.\n");
        return 0;
    }

    if (!son_ajrat(buf, &oxiri, n) || !faqat_boshliq(oxiri)) {
        printf("Xato: N butun son bo'lishi kerak (\"%s\" son emas).\n", buf);
        return 0;
    }
    if (*n < 1 || *n > MAX) {
        printf("Xato: N = %d. N 1 dan %d gacha bo'lishi kerak.\n", *n, MAX);
        return 0;
    }
    return 1;
}

static int massiv_oqi(int a[], int n)
{
    char buf[BUF];
    char *p, *oxiri;
    int soni = 0;

    printf("%d ta butun sonni bo'shliq bilan kiriting: ", n);
    int r = satr_oqi(buf, BUF);
    if (r == -1)
        return -1;
    if (r == 0) {
        printf("Xato: kiritilgan satr juda uzun.\n");
        return 0;
    }

    p = buf;
    while (!faqat_boshliq(p)) {
        int x;
        if (!son_ajrat(p, &oxiri, &x) ||
            (*oxiri != ' ' && *oxiri != '\t' && *oxiri != '\r' && *oxiri != '\0')) {
            printf("Xato: %d-element butun son emas yoki int chegarasidan katta.\n",
                   soni + 1);
            return 0;
        }
        if (soni == n) {
            printf("Xato: %d tadan ko'p element kiritildi.\n", n);
            return 0;
        }
        a[soni++] = x;
        p = oxiri;
    }

    if (soni < n) {
        printf("Xato: %d ta element kerak edi, %d ta kiritildi.\n", n, soni);
        return 0;
    }
    return 1;
}

static void chiqar_oddiy(const int a[], int n)
{
    for (int i = 0; i < n; i++)
        printf("%d ", a[i]);
    printf("\n");
}

static int pufakcha_oddiy(int a[], int n)
{
    int soni = 0;

    for (int i = 0; i < n - 1; i++) {
        int almashdi = 0;
        for (int j = 0; j < n - 1 - i; j++) {
            if (a[j] > a[j + 1]) {
                int t = a[j];
                a[j] = a[j + 1];
                a[j + 1] = t;
                soni++;
                almashdi = 1;
            }
        }
        if (!almashdi)
            break;
    }
    return soni;
}

static void masala1(void)
{
    int a[MAX];
    int n;

    printf("\n--- 1-masala: pufakchali saralash (indekslar bilan) ---\n");
    if (olcham_oqi(&n) != 1 || massiv_oqi(a, n) != 1)
        return;

    printf("Asl massiv:        ");
    chiqar_oddiy(a, n);

    int soni = pufakcha_oddiy(a, n);

    printf("Saralangan massiv: ");
    chiqar_oddiy(a, n);
    printf("Almashtirishlar soni: %d\n", soni);
}

void almashtir(int *x, int *y)
{
    int t = *x;
    *x = *y;
    *y = t;
}

static void chiqar_pointer(const int *a, int n)
{
    for (const int *p = a; p < a + n; p++)
        printf("%d ", *p);
    printf("\n");
}

static void pufakcha_pointer(int *a, int n, int *soni)
{
    *soni = 0;

    for (int *chegara = a + n - 1; chegara > a; chegara--) {
        int almashdi = 0;
        for (int *p = a; p < chegara; p++) {
            if (*p > *(p + 1)) {
                almashtir(p, p + 1);
                (*soni)++;
                almashdi = 1;
            }
        }
        if (!almashdi)
            break;
    }
}

static void masala2(void)
{
    int a[MAX];
    int n;
    int soni;

    printf("\n--- 2-masala: pufakchali saralash (pointerlar bilan) ---\n");
    if (olcham_oqi(&n) != 1 || massiv_oqi(a, n) != 1)
        return;

    printf("Asl massiv:        ");
    chiqar_pointer(a, n);

    pufakcha_pointer(a, n, &soni);

    printf("Saralangan massiv: ");
    chiqar_pointer(a, n);
    printf("Almashtirishlar soni: %d\n", soni);

    printf("\nManzillar (%%p):\n");
    printf("  &soni      = %p\n", (void *)&soni);
    printf("  a (a[0])   = %p\n", (void *)a);
    int k = n < 3 ? n : 3;
    for (int *p = a; p < a + k; p++)
        printf("  a + %ld      = %p  (qiymat %d)\n", (long)(p - a), (void *)p, *p);
    printf("  sizeof(int) = %zu bayt\n", sizeof(int));
}

int main(void)
{
    char buf[BUF];

    for (;;) {
        printf("\n===== 5-variant =====\n");
        printf("1 - 1-masala (C asoslari)\n");
        printf("2 - 2-masala (pointerlar)\n");
        printf("0 - chiqish\n");
        printf("Tanlang: ");

        int r = satr_oqi(buf, BUF);
        if (r == -1)
            break;
        if (r == 1 && strcmp(buf, "1") == 0)
            masala1();
        else if (r == 1 && strcmp(buf, "2") == 0)
            masala2();
        else if (r == 1 && strcmp(buf, "0") == 0)
            break;
        else
            printf("Xato: faqat 0, 1 yoki 2 kiriting.\n");
    }

    printf("Dastur tugadi.\n");
    return 0;
}
