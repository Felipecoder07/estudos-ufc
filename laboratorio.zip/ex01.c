#include <stdio.h>

int main() {
    int n;
    
    printf("Digite um número inteiro: ");
    scanf("%d", &n);

    if (n % 3 == 1) {
        printf("O resto da divisão de %d por 3 é igual a 1.\n", n);
    } else {
        printf("O resto da divisão de %d por 3 não é igual a 1.\n", n);
    }
    
    if (n % 5 == 0) {
        printf("%d é divisível por 5.\n", n);
    } else {
        printf("%d não é divisível por 5.\n", n);
    }
    
    return 0;
}
