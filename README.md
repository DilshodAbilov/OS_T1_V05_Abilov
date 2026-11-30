# OS 1-topshiriq, 5-variant

C tili asoslari, kompilyatsiya bosqichlari va pointerlar.

## A qism: Hello World ni 4 bosqichda kompilyatsiya qilish

```bash
gcc -E hello.c -o hello.i   # 1. Preprotsessor: #include va makroslar ochiladi
gcc -S hello.i -o hello.s   # 2. Kompilyatsiya: assembler kodi
gcc -c hello.s -o hello.o   # 3. Assemblerlash: mashina kodi (obyekt fayl)
gcc hello.o -o hello        # 4. Linking: bajariluvchi fayl
./hello
```

Fayllar hajmini ko'rish:

```bash
ls -l hello.c hello.i hello.s hello.o hello
```

## B qism: pufakchali saralash

- **1-masala:** N ta elementli massivni (1 ≤ N ≤ 100) pufakchali saralash bilan saralaydi va almashtirishlar sonini chiqaradi.
- **2-masala:** xuddi shu saralash, lekin `void almashtir(int *x, int *y)` funksiyasi bilan. Elementlarga faqat pointerlar orqali murojaat qilinadi.

Kompilyatsiya va ishga tushirish:

```bash
gcc -Wall -Wextra -o main main.c
./main
```

Dastur menyu ko'rsatadi: `1` – 1-masala, `2` – 2-masala, `0` – chiqish.
N alohida satrda, elementlar esa bitta satrda bo'shliq bilan kiritiladi.

Rad etiladigan kiritishlar:

- N son emas (masalan, `abc`), N ≤ 0 yoki N > 100;
- element son emas (masalan, `5 x 3`) yoki `int` chegarasidan katta;
- elementlar N tadan kam yoki ko'p.
