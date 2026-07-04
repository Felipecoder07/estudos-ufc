 #include <stdio.h>

int main() {
    int numero, a;

    
    printf("Digite um número inteiro: ");
    scanf("%d", &numero);

    printf("Tabuada de %d:\n", numero);
    for (a = 1; a <= 10; a++) {
        printf("%d x %d = %d\n", numero, a, numero * a);
    }

    return 0;
}