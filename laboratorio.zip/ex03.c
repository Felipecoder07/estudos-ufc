#include <stdio.h>

int main() {
    int n, resultado;
    
    printf("Digite um número inteiro: ");
    scanf("%d", &n);
    
    if (n >= 0) {
        resultado = n * 5;
        printf("Resultado: %d\n", resultado);
    } else {
        resultado = n - 3;
        printf("Resultado: %d\n", resultado);
    }
    
    return 0;
}
