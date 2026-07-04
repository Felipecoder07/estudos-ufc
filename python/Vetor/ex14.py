vet = []
vet2= []
for i in range(10):
    n = int(input('Insira o valor: '))
    vet.append(n)
    
for i in range(10):
    if vet[i] not in vet2:
        vet2.append(vet[i])
    

print(vet,vet2)
    
