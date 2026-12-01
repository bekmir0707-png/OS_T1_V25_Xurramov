
# Operatsion tizimlar — 1-topshiriq

## Variant: 25
## Mavzu: C tili asoslari, kompilyatsiya va pointerlar

### Loyiha haqida
Ushbu loyihada C dasturlash tilida Hello World dasturining kompilyatsiya bosqichlari hamda pointerlardan foydalanilgan bankomat simulyatsiyasi ishlab chiqilgan.

### A qism — Kompilyatsiya bosqichlari

```bash
gcc -E hello.c -o hello.i
gcc -S hello.i -o hello.s
gcc -c hello.s -o hello.o
gcc hello.o -o hello
./hello
```

### B qism — Bankomat dasturi

Kompilyatsiya:

```bash
gcc -Wall -Wextra -std=c11 main.c -o bankomat
```

Ishga tushirish:

```bash
./bankomat
```

Sinov PIN kodi: `1234`

Boshlang'ich balans: 1 000 000 so'm.

### Pointer funksiyalari

- `yech(double *balans, double summa)` — balansdan pul yechadi.
- `qoy(double *balans, double summa)` — balansga pul qo'shadi.

### Valgrind tekshiruvi

```bash
valgrind --leak-check=full ./bankomat
```

Natija: ERROR SUMMARY: 0 errors.

### Ishlatilgan texnologiyalar

- Kali Linux
- GCC
- C11
- Valgrind
- Git va GitHub
