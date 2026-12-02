
#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int qator;
    int ustun;
    int qiymat;
} Element;

typedef struct {
    int qatorlar;
    int ustunlar;
    int soni;
    Element *elementlar;
} SparseMatrix;

int xotiraAjratish(SparseMatrix *m, int n)
{
    m->elementlar = NULL;
    m->soni = 0;

    if (n == 0)
        return 1;

    m->elementlar = malloc((size_t)n * sizeof(Element));

    if (m->elementlar == NULL) {
        printf("Xatolik: xotira ajratilmadi!\n");
        return 0;
    }

    m->soni = n;
    return 1;
}

int matritsaKiritish(SparseMatrix *m, int tartib)
{
    printf("\n%d-matritsa uchun qatorlar soni: ", tartib);

    if (scanf("%d", &m->qatorlar) != 1 || m->qatorlar <= 0)
        return 0;

    printf("%d-matritsa uchun ustunlar soni: ", tartib);

    if (scanf("%d", &m->ustunlar) != 1 || m->ustunlar <= 0)
        return 0;

    if (m->qatorlar > 10000 || m->ustunlar > 10000 ||
        m->qatorlar > 1000000 / m->ustunlar) {
        printf("Matritsa o'lchami juda katta!\n");
        return 0;
    }

    int jami = m->qatorlar * m->ustunlar;

    int *vaqtinchalik = malloc((size_t)jami * sizeof(int));

    if (vaqtinchalik == NULL) {
        printf("Xotira ajratishda xatolik!\n");
        return 0;
    }

    int n = 0;

    printf("%d-matritsa elementlarini kiriting:\n", tartib);

    for (int i = 0; i < m->qatorlar; i++) {
        for (int j = 0; j < m->ustunlar; j++) {
            printf("[%d][%d] = ", i + 1, j + 1);

            if (scanf("%d", &vaqtinchalik[i * m->ustunlar + j]) != 1) {
                free(vaqtinchalik);
                return 0;
            }

            if (vaqtinchalik[i * m->ustunlar + j] != 0)
                n++;
        }
    }

    if (!xotiraAjratish(m, n)) {
        free(vaqtinchalik);
        return 0;
    }

    int k = 0;

    for (int i = 0; i < m->qatorlar; i++) {
        for (int j = 0; j < m->ustunlar; j++) {
            int qiymat = vaqtinchalik[i * m->ustunlar + j];

            if (qiymat != 0) {
                m->elementlar[k].qator = i;
                m->elementlar[k].ustun = j;
                m->elementlar[k].qiymat = qiymat;
                k++;
            }
        }
    }

    free(vaqtinchalik);
    return 1;
}

int qoshish(SparseMatrix *a, SparseMatrix *b, SparseMatrix *natija)
{
    if (a->qatorlar != b->qatorlar ||
        a->ustunlar != b->ustunlar) {
        return 0;
    }

    natija->qatorlar = a->qatorlar;
    natija->ustunlar = a->ustunlar;

    int jami = a->soni + b->soni;

    if (!xotiraAjratish(natija, jami))
        return 0;

    natija->soni = a->soni;

    for (int i = 0; i < a->soni; i++)
        natija->elementlar[i] = a->elementlar[i];

    for (int i = 0; i < b->soni; i++) {
        int topildi = 0;

        for (int j = 0; j < natija->soni; j++) {
            if (natija->elementlar[j].qator == b->elementlar[i].qator &&
                natija->elementlar[j].ustun == b->elementlar[i].ustun) {
                natija->elementlar[j].qiymat += b->elementlar[i].qiymat;
                topildi = 1;
                break;
            }
        }

        if (!topildi) {
            natija->elementlar[natija->soni] = b->elementlar[i];
            natija->soni++;
        }
    }

    int k = 0;

    for (int i = 0; i < natija->soni; i++) {
        if (natija->elementlar[i].qiymat != 0)
            natija->elementlar[k++] = natija->elementlar[i];
    }

    natija->soni = k;
    return 1;
}

void chiqarish(SparseMatrix *m)
{
    printf("\nSiyrak matritsa elementlari:\n");

    for (int i = 0; i < m->soni; i++) {
        printf("Qator: %d, Ustun: %d, Qiymat: %d\n",
               m->elementlar[i].qator + 1,
               m->elementlar[i].ustun + 1,
               m->elementlar[i].qiymat);
    }

    printf("Noldan farqli elementlar soni: %d\n", m->soni);
}

void xotiraniBoshatish(SparseMatrix *m)
{
    free(m->elementlar);
    m->elementlar = NULL;
    m->soni = 0;
}

int main(void)
{
    SparseMatrix a = {0, 0, 0, NULL};
    SparseMatrix b = {0, 0, 0, NULL};
    SparseMatrix natija = {0, 0, 0, NULL};

    printf("=== SIYRAK MATRITSALARNI QO'SHISH ===\n");

    if (!matritsaKiritish(&a, 1))
        goto xatolik;

    if (!matritsaKiritish(&b, 2))
        goto xatolik;

    if (!qoshish(&a, &b, &natija)) {
        printf("Xatolik: matritsa o'lchamlari mos emas!\n");
        goto yakun;
    }

    printf("\n=== 1-MATRITSA ===\n");
    chiqarish(&a);

    printf("\n=== 2-MATRITSA ===\n");
    chiqarish(&b);

    printf("\n=== YIG'INDI MATRITSA ===\n");
    chiqarish(&natija);

    goto yakun;

xatolik:
    printf("Kiritishda yoki xotira ajratishda xatolik yuz berdi!\n");

yakun:
    xotiraniBoshatish(&a);
    xotiraniBoshatish(&b);
    xotiraniBoshatish(&natija);

    printf("\nBarcha dinamik xotira bo'shatildi.\n");

    return 0;
}
