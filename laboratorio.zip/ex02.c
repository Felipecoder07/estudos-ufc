#include <stdio.h>

int main() {
    int n1, n2;
    
    printf("Digite o primeiro número inteiro: ");
    scanf("%d", &n1);
    
    printf("Digite o segundo número inteiro: ");
    scanf("%d", &n2);
    
    if ((n1 >= 50 && n1 <= 200) && (n2 >= -1 && n2 <= 9)) {
        printf("n1 está entre 50 e 200, e n2 está entre -1 e 9.\n");
    } else {
        printf("A situação não ocorre para os números informados.\n");
    }
    
    return 0;
}
