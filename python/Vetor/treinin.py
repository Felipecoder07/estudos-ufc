vet = []
neg = 0
soma = 0
for i in range(5):
    n = int(input('Insira os valores: '))
    vet.append(n)
    
    if n < 0:
        neg += 1
    else :
        soma += n
        
print(vet, neg, soma)
    
    
    
    
    