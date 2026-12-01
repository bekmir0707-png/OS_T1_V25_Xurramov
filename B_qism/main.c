
#include <stdio.h>
#include <stdlib.h>

#define TOGRI_PIN 1234
#define MAX_URINISH 3

int yech(double *balans, double summa);
void qoy(double *balans, double summa);
void menyu(void);
int sonKirit(double *son);

int main(void)
{
    int pin;
    int urinish = 0;
    int tanlov;
    double balans = 1000000.0;
    double summa;

    printf("================================\n");
    printf("       BANKOMAT TIZIMI\n");
    printf("================================\n");

    while (urinish < MAX_URINISH) {
        printf("PIN kodni kiriting: ");

        if (scanf("%d", &pin) != 1) {
            printf("Xato: PIN faqat raqamlardan iborat bo'lishi kerak!\n");
            return 1;
        }

        if (pin == TOGRI_PIN) {
            printf("\nPIN kod to'g'ri. Xush kelibsiz!\n");
            break;
        }

        urinish++;
        printf("PIN kod noto'g'ri! Qolgan urinish: %d\n",
               MAX_URINISH - urinish);
    }

    if (urinish == MAX_URINISH) {
        printf("\nHisob bloklandi. Dastur tugadi.\n");
        return 0;
    }

    do {
        menyu();
        printf("Tanlovingiz: ");

        if (scanf("%d", &tanlov) != 1) {
            printf("Xato: menyu uchun butun son kiriting!\n");
            return 1;
        }

        switch (tanlov) {
            case 1:
                printf("\nJoriy balans: %.2f so'm\n", balans);
                printf("Balans manzili: %p\n", (void *)&balans);
                break;

            case 2:
                printf("Yechiladigan summani kiriting: ");

                if (!sonKirit(&summa)) {
                    printf("Xato: summa raqam bo'lishi kerak!\n");
                    return 1;
                }

                if (yech(&balans, summa)) {
                    printf("Pul muvaffaqiyatli yechildi.\n");
                    printf("Qolgan balans: %.2f so'm\n", balans);
                } else {
                    printf("Xato: summa musbat bo'lishi va "
                           "balansdan oshmasligi kerak!\n");
                }
                break;

            case 3:
                printf("Qo'yiladigan summani kiriting: ");

                if (!sonKirit(&summa)) {
                    printf("Xato: summa raqam bo'lishi kerak!\n");
                    return 1;
                }

                if (summa <= 0) {
                    printf("Xato: summa musbat bo'lishi kerak!\n");
                } else {
                    qoy(&balans, summa);
                    printf("Pul hisobga muvaffaqiyatli qo'yildi.\n");
                    printf("Yangi balans: %.2f so'm\n", balans);
                }
                break;

            case 0:
                printf("\nXizmatimizdan foydalanganingiz uchun rahmat!\n");
                break;

            default:
                printf("Noto'g'ri tanlov! Qaytadan urinib ko'ring.\n");
        }

    } while (tanlov != 0);

    return 0;
}

int yech(double *balans, double summa)
{
    if (balans == NULL || summa <= 0 || summa > *balans) {
        return 0;
    }

    *balans -= summa;
    return 1;
}

void qoy(double *balans, double summa)
{
    if (balans != NULL && summa > 0) {
        *balans += summa;
    }
}

void menyu(void)
{
    printf("\n========== BANKOMAT MENYUSI ==========\n");
    printf("1. Balansni ko'rish\n");
    printf("2. Pul yechish\n");
    printf("3. Pul qo'yish\n");
    printf("0. Chiqish\n");
    printf("======================================\n");
}

int sonKirit(double *son)
{
    return scanf("%lf", son) == 1;
}
