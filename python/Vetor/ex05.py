vet = [0]*15

for i in range(15):
    n = int(input('Insira os valores: ')) 

    vet[i] = n

x = int(input('Insira a posição: '))   
y = int(input('Insira a posição: '))

soma = vet[x] + vet[y]

   
print(f''' VETOR {vet}
SOMA {soma}''')