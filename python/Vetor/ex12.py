vet = []*12
neg = 0
soma = 0
for i in range(12):
    n = int(input('Insira o valor: '))
    vet.append(n)
    
for cont in range(12):
    if vet[cont] < 0:
        neg +=1
    else:
        soma += vet[cont]
    
print(f'''O vetor {vet}
Quantos numeros negativos tem {neg}
Soma de numeros positivos = {soma}''')