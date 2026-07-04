#include <stdio.h>

int main() {
    int n1, n2;
    
    printf("Digite o primeiro número inteiro: ");
    scanf("%d", &n1);
    
    printf("Digite o segundo número inteiro: ");
    scanf("%d", &n2);
    
    if (n1 % 3 == 0 && n2 % 3 == 0) {
        printf("Ambos n1 e n2 são divisíveis por 3.\n");
    } else {
        printf("n1 e n2 não são ambos divisíveis por 3.\n");
    }
    
    if (n1 % 5 == 0 && n2 % 5 == 0) {
        printf("Ambos n1 e n2 são divisíveis por 5.\n");
    } else {
        printf("n1 e n2 não são ambos divisíveis por 5.\n");
    }
    
    return 0;
}
