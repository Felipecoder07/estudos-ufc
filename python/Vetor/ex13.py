vet = []*5

for i in range(5):
    n = int(input('Insira um valor: '))
    vet.append(n)
    
repet = []
for i in range(5):
    for cont in range(i + 1, 5):
        if vet[i] == vet[cont]:
            if vet[i] not in repet:
                repet.append(vet[i])
                
print(vet,repet)
        