#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "expressao.h"

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

static float grausParaRad(float a) {
    return a * M_PI / 180.0f;
}

float getValorPosFixa(char *Str) {

    if (Str == NULL || Str[0] == '\0') {
        printf("Erro: expressao vazia.\n");
        return 0.0f;
    }

    float pilha[256];
    int topo = -1;

    char token[64];
    int pos = 0;

    for (int i = 0; ; i++) {

        char c = Str[i];

        if (c == ' ' || c == '\0') {

            if (pos > 0) {
                token[pos] = '\0';
                pos = 0;

                int ehOpBinario =
                    strcmp(token, "+") == 0 ||
                    strcmp(token, "-") == 0 ||
                    strcmp(token, "*") == 0 ||
                    strcmp(token, "/") == 0 ||
                    strcmp(token, "%") == 0 ||
                    strcmp(token, "^") == 0;

                if (ehOpBinario) {
                    if (topo < 1) {
                        printf("Erro: operandos insuficientes.\n");
                        return 0.0f;
                    }

                    float b = pilha[topo--];
                    float a = pilha[topo--];

                    if (strcmp(token, "+") == 0) pilha[++topo] = a + b;
                    if (strcmp(token, "-") == 0) pilha[++topo] = a - b;
                    if (strcmp(token, "*") == 0) pilha[++topo] = a * b;
                    if (strcmp(token, "/") == 0) pilha[++topo] = a / b;
                    if (strcmp(token, "%") == 0) pilha[++topo] = fmodf(a, b);
                    if (strcmp(token, "^") == 0) pilha[++topo] = powf(a, b);

                    if (c == '\0') break;
                    continue;
                }

                int ehFunc =
                    strcmp(token, "sen")  == 0 ||
                    strcmp(token, "cos")  == 0 ||
                    strcmp(token, "tg")   == 0 ||
                    strcmp(token, "log")  == 0 ||
                    strcmp(token, "raiz") == 0;

                if (ehFunc) {
                    if (topo < 0) {
                        printf("Erro: argumento insuficiente.\n");
                        return 0.0f;
                    }

                    float a = pilha[topo--];

                    if (strcmp(token, "sen") == 0)  pilha[++topo] = sinf(grausParaRad(a));
                    if (strcmp(token, "cos") == 0)  pilha[++topo] = cosf(grausParaRad(a));
                    if (strcmp(token, "tg")  == 0)  pilha[++topo] = tanf(grausParaRad(a));
                    if (strcmp(token, "log") == 0)  pilha[++topo] = log10f(a);
                    if (strcmp(token, "raiz") == 0) pilha[++topo] = sqrtf(a);

                    if (c == '\0') break;
                    continue;
                }

                pilha[++topo] = atof(token);
            }

            if (c == '\0') break;
        }
        else {
            if (pos < 63) token[pos++] = c;
        }
    }

    if (topo != 0) {
        printf("Erro: expressao invalida.\n");
        return 0.0f;
    }

    return pilha[0];
}

#define PREC(op) ( \
    (op=='+'||op=='-') ? 1 : \
    (op=='*'||op=='/'||op=='%') ? 2 : \
    (op=='^') ? 3 : \
    10 \
)

char *getFormaInFixa(char *Str) {

    if (Str == NULL || Str[0] == '\0') return NULL;

    char *expr[256];
    int prec[256];
    int topo = -1;

    char token[64];
    int pos = 0;

    for (int i = 0; ; i++) {

        char c = Str[i];

        if (c == ' ' || c == '\0') {

            if (pos > 0) {

                token[pos] = '\0';
                pos = 0;

                int ehOp =
                    strcmp(token, "+") == 0 ||
                    strcmp(token, "-") == 0 ||
                    strcmp(token, "*") == 0 ||
                    strcmp(token, "/") == 0 ||
                    strcmp(token, "%") == 0 ||
                    strcmp(token, "^") == 0;

                if (ehOp) {
                    if (topo < 1) return NULL;

                    char *b = expr[topo];
                    int pb = prec[topo--];

                    char *a = expr[topo];
                    int pa = prec[topo--];

                    int p = PREC(token[0]);

                    char A[512], B[512];

                    if (pa < p) sprintf(A, "(%s)", a);
                    else        sprintf(A, "%s", a);

                    if (pb < p || (pb == p && (token[0]=='-' || token[0]=='/')))
                        sprintf(B, "(%s)", b);
                    else
                        sprintf(B, "%s", b);

                    char temp[1024];
                    sprintf(temp, "%s%s%s", A, token, B);

                    free(a);
                    free(b);

                    expr[++topo] = strdup(temp);
                    prec[topo] = p;

                    if (c == '\0') break;
                    continue;
                }

                int ehFunc =
                    strcmp(token,"sen")==0 ||
                    strcmp(token,"cos")==0 ||
                    strcmp(token,"tg")==0  ||
                    strcmp(token,"log")==0 ||
                    strcmp(token,"raiz")==0;

                if (ehFunc) {
                    if (topo < 0) return NULL;

                    char *a = expr[topo--];

                    char temp[1024];
                    sprintf(temp, "%s(%s)", token, a);

                    free(a);

                    expr[++topo] = strdup(temp);
                    prec[topo] = 4;

                    if (c == '\0') break;
                    continue;
                }
                expr[++topo] = strdup(token);
                prec[topo] = 10;
            }
            if (c == '\0') break;
        }
        else {
            if (pos < 63) token[pos++] = c;
        }
    }
    
    if (topo != 0) return NULL;

    return expr[0];
}