# GigiQuant

Temă la **Programarea Algoritmilor (PA)**, 2026: o mică bibliotecă de analiză financiară scrisă în C, construită pe structurile de date clasice: liste înlănțuite, stive, arbori binari și matrice de fracții.

Programul primește un fișier de intrare și unul de ieșire. Numărul din numele fișierului de intrare (`dataX.in`) decide ce task se rulează.

## Task-uri

| Task | Teste | Structură de date | Ce face |
|------|-------|-------------------|---------|
| 1 | `data1`–`data5` | Listă simplu înlănțuită | Pentru o serie de prețuri calculează randamentul mediu, volatilitatea și indicele **Sharpe** (cu trunchiere la 3 zecimale). |
| 2 | `data6`–`data10` | Stive | Primește prețurile aceluiași activ în 3 orașe și caută oportunități de **arbitraj**, zi cu zi (`ziua N - profit - oraș`). |
| 3 | `data11`–`data15` | Arbore binar | Codifică evoluția zilnică a 10 acțiuni ca drum în arbore (`+` = dreapta, `-` = stânga) și găsește perechile de acțiuni **„oglindite”** (care au evoluat exact invers). |
| 4 | `data16`–`data20` | Matrice de fracții | Construiește un **lanț Markov** din stările prețurilor și afișează, pentru fiecare zi, probabilitatea de a ajunge în starea țintă, ca fracție ireductibilă (`11/18`). |

## Structura proiectului

```
src/
  main.c       # citirea intrării și alegerea task-ului
  functii.c    # implementarea tuturor task-urilor
  task1.h      # listă: randament, volatilitate, Sharpe
  task2.h      # stive: arbitraj
  task3.h      # arbore binar: acțiuni oglindite
  task4.h      # fracții și lanț Markov
in/, ref/      # teste de intrare și rezultatele de referință
tests.json     # configurația testelor pentru checker
config.json    # căile folosite de checker
Makefile
```

## Compilare și rulare

```bash
gcc -Wall -std=c11 -Isrc src/*.c -o src/tema.exe -lm
./src/tema.exe in/data1.in out/data1.out
diff out/data1.out ref/data1.ref
```

Checker-ul oficial al temei nu este inclus în repo. Dacă îl ai, pune binarul `checker` în rădăcina proiectului și rulează `./checker`. Acesta citește `config.json` și `tests.json` și verifică și memoria cu valgrind.

## Autor

Mateescu Alexandru-Octavian
