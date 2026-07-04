#include <stdio.h>

int main() {
    int a, b, c, d;
    int menor, segundo_menor, terceiro_menor;
    int soma_tres_menores;

    printf("Digite o primeiro número: ");
    scanf("%d", &a);

    printf("Digite o segundo número: ");
    scanf("%d", &b);

    printf("Digite o terceiro número: ");
    scanf("%d", &c);

    printf("Digite o quarto número: ");
    scanf("%d", &d);

    menor = a;
    segundo_menor = b;
    terceiro_menor = c;

    if (b < menor) {
        segundo_menor = menor;
        menor = b;
    } else {
        if (b < segundo_menor) {
            segundo_menor = b;
        }
    }

    if (c < menor) {
        terceiro_menor = segundo_menor;
        segundo_menor = menor;
        menor = c;
    } else {
        if (c < segundo_menor) {
            terceiro_menor = segundo_menor;
            segundo_menor = c;
        } else {
            if (c < terceiro_menor) {
                terceiro_menor = c;
            }
        }
    }

    if (d < menor) {
        terceiro_menor = segundo_menor;
        segundo_menor = menor;
        menor = d;
    } else {
        if (d < segundo_menor) {
            terceiro_menor = segundo_menor;
            segundo_menor = d;
        } else {
            if (d < terceiro_menor) {
                terceiro_menor = d;
            }
        }
    }

    soma_tres_menores = menor + segundo_menor + terceiro_menor;

    printf("A soma dos três menores números é: %d\n", soma_tres_menores);

    return 0;
}
