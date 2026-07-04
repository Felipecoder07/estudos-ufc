vet = [0]*5

for i in range(5):
    n = int(input('Insira o valor: '))
    vet[i] = n
    
    if n < 0:
        vet[i] = 0
print(vet)