vet = [0]*10

for i in range(10):
    n = int(input('Insira o valor: '))
    vet[i] = n
    
maior = max(vet)
menor = min(vet)

print(f'Dentro do vetor {vet} o maior valor é o {maior} e o menor é {menor}')