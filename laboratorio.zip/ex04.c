#include <stdio.h>

int main() {
    int n1, n2, resto, resultado;

    printf("Digite o primeiro número inteiro: ");
    scanf("%d", &n1);

    printf("Digite o segundo número inteiro: ");
    scanf("%d", &n2);

    resto = n1 % n2;
    resultado = resto * n1;

    if (resultado % 2 == 0) {
        resultado /= 2;
        printf("O resultado dividido por 2: %d\n", resultado);
    } else {
        printf("O resultado: %d\n", resultado);
    }

    return 0;
}
