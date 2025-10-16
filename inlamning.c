#include <stdio.h>
#include <math.h>

#define MAX 1000   // Max antal värden i listan

// ==================== Funktionsprototyper ====================
void laggTill(double lista[], int *antal);
void visaStatistik(double lista[], int antal);
void sokVarde(double lista[], int antal);
void sortera(double lista[], int antal, int stigande);
void rensaBuffert(void);

// ==================== Huvudprogram ====================
int main() {
    double lista[MAX];   // Array som sparar talen
    int antal = 0;       // Antal värden i listan
    int val;             // Variabel för menyval
    int stigande = 1;    // Sorteringsordning: 1 = stigande, 0 = fallande

    do {
        // ======= Visa meny =======
        printf("\n--- MENY ---\n");
        printf("1. Lägg till värden\n");
        printf("2. Visa statistik\n");
        printf("3. Sök värde\n");
        printf("4. Sortera lista\n");
        printf("5. Avsluta\n");
        printf("Val: ");

        // Läs in användarens val och kontrollera att det är ett heltal
        if (scanf("%d", &val) != 1) {
            printf("Felaktig inmatning.\n");
            rensaBuffert();
            continue;
        }

        // ======= Hantera menyval =======
        if (val == 1) {
            laggTill(lista, &antal);
        } else if (val == 2) {
            visaStatistik(lista, antal);
        } else if (val == 3) {
            sokVarde(lista, antal);
        } else if (val == 4) {
            printf("1 = stigande, 0 = fallande: ");
            scanf("%d", &stigande);
            sortera(lista, antal, stigande);
        } else if (val == 5) {
            printf("Avslutar...\n");
        } else {
            printf("Ogiltigt val.\n");
        }

    } while (val != 5);

    return 0;
}

// ==================== Funktioner ====================

// Lägg till nya värden i listan
void laggTill(double lista[], int *antal) {
    int n;
    printf("Hur många värden vill du lägga till? ");
    if (scanf("%d", &n) != 1 || n <= 0) {
        printf("Felaktig inmatning.\n");
        rensaBuffert();
        return;
    }

    for (int i = 0; i < n && *antal < MAX; i++) {
        printf("Värde %d: ", *antal + 1);
        if (scanf("%lf", &lista[*antal]) != 1) {
            printf("Felaktig inmatning.\n");
            rensaBuffert();
            return;
        }
        (*antal)++;
    }
}

// Visa statistik om listan
void visaStatistik(double lista[], int antal) {
    if (antal == 0) {
        printf("Listan är tom.\n");
        return;
    }

    double sum = 0;
    double min = lista[0];
    double max = lista[0];

    for (int i = 0; i < antal; i++) {
        sum += lista[i];
        if (lista[i] < min) min = lista[i];
        if (lista[i] > max) max = lista[i];
    }

    double medel = sum / antal;
    double var = 0;

    for (int i = 0; i < antal; i++)
        var += (lista[i] - medel) * (lista[i] - medel);

    var /= antal;
    double std = sqrt(var);

    printf("\n--- Statistik ---\n");
    printf("Antal: %d\n", antal);
    printf("Summa: %.2f\n", sum);
    printf("Medelvärde: %.2f\n", medel);
    printf("Min: %.2f\n", min);
    printf("Max: %.2f\n", max);
    printf("Varians: %.4f\n", var);
    printf("Standardavvikelse: %.4f\n", std);
}

// Sök efter ett specifikt värde
void sokVarde(double lista[], int antal) {
    if (antal == 0) {
        printf("Listan är tom.\n");
        return;
    }

    double s;
    printf("Ange värde att söka: ");
    if (scanf("%lf", &s) != 1) {
        printf("Felaktig inmatning.\n");
        rensaBuffert();
        return;
    }

    int hittad = 0;
    for (int i = 0; i < antal; i++) {
        if (lista[i] == s) {
            printf("Värdet %.2f hittades på plats %d.\n", s, i + 1);
            hittad = 1;
        }
    }

    if (!hittad)
        printf("Värdet %.2f hittades inte.\n", s);
}

// Sortera listan (bubble sort)
void sortera(double lista[], int antal, int stigande) {
    if (antal == 0) {
        printf("Listan är tom.\n");
        return;
    }

    for (int i = 0; i < antal - 1; i++) {
        for (int j = 0; j < antal - i - 1; j++) {
            if ((stigande && lista[j] > lista[j + 1]) ||
                (!stigande && lista[j] < lista[j + 1])) {
                double temp = lista[j];
                lista[j] = lista[j + 1];
                lista[j + 1] = temp;
            }
        }
    }

    printf("Listan sorterad %s:\n", stigande ? "stigande" : "fallande");
    for (int i = 0; i < antal; i++)
        printf("%.2f ", lista[i]);
    printf("\n");
}

// Rensa tangentbordsbufferten
void rensaBuffert(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}
