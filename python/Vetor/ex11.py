vet = []*30
soma = 0
baixo = 0
for i in range(30):
    n = int(input('Insira uma nota: '))
    vet.append(n)
    soma += n
    media = soma / 30
for cont in range(30):
    if vet[cont] < media:
        baixo += 1

print(f''' Vetor {vet} 
{baixo}''')
    
        
    

    
    