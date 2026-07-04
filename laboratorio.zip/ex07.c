#include <stdio.h>

int main() {
    float peso, altura, imc;

    printf("Digite o peso em kg: ");
    scanf("%f", &peso);

    printf("Digite a altura em metros: ");
    scanf("%f", &altura);

    imc = peso / (altura * altura);

    printf("O IMC é: %.2f\n", imc);

    // Prof tem que digitar a altura com ponto, sem isso ele bugakkkkkkkkkk
    if (imc < 18.5) {
        printf("Faixa: abaixo do peso\n");
    } 
    else if (imc >= 18.5 && imc <= 24.9) {
        printf("Faixa: peso normal\n");
    } 
    else if (imc >= 25.0 && imc <= 29.9) {
        printf("Faixa: sobrepeso\n");
    } 
    else if (imc >= 30.0 && imc <= 34.9) {
        printf("Faixa: obesidade grau I\n");
    } 
    else if (imc >= 35.0 && imc <= 39.9) {
        printf("Faixa: obesidade grau II\n");
    } 
    else {
        printf("Faixa: obesidade grau III\n");
    }

    return 0;
}
