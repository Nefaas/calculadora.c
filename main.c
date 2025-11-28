#include <stdio.h>
#include <stdlib.h>
#include "expressao.h"

int main() {
    //testes pedidos 
    const char *testes[] = {
        "3 4 + 5 *",                     // 35
        "7 2 * 4 +",                     // 18
        "8 5 2 4 + * +",                 // 38
        "6 2 / 3 + 4 *",                 // 24
        "9 5 2 8 * 4 + * +",             // 109
        "2 3 + log 5 /",                 // ~0.14
        "10 log 3 ^ 2 +",                // 3
        "45 60 + 30 cos *",              // ~90.93
        "0.5 45 sen 2 ^ +"               // 1
    };
    //testes novos
    const char *extras[] = {
        "30 sen 2 *",                    // 2 * sen(30°) = 1
        "8 log 60 cos +"                 // log10(8) + cos(60°) ≈ 1.403
    };

    int n = sizeof(testes) / sizeof(testes[0]);
    int e = sizeof(extras) / sizeof(extras[0]);

    for (int i = 0; i < n; i++) {

        char *inf = getFormaInFixa((char*)testes[i]);
        float val = getValorPosFixa((char*)testes[i]);

        printf("=== TESTE %d (PDF) ===\n", i+1);
        printf("Pos-fixa: %s\n", testes[i]);

        if (inf)
            printf("Infixa  : %s\n", inf);
        else
            printf("Infixa  : ERRO\n");

        printf("Valor   : %.6f\n\n", val);

        if (inf) free(inf);
    }

    for (int i = 0; i < e; i++) {

        char *inf = getFormaInFixa((char*)extras[i]);
        float val = getValorPosFixa((char*)extras[i]);

        printf("=== TESTES EXTRAS %d ===\n", i+1);
        printf("Pos-fixa: %s\n", extras[i]);

        if (inf)
            printf("Infixa  : %s\n", inf);
        else
            printf("Infixa  : ERRO\n");

        printf("Valor   : %.6f\n\n", val);

        if (inf) free(inf);
    }

    return 0;
}