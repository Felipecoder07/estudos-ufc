vet = [0]*15
par = 0
for i in range(15):
    n = int(input('Insira o valor: '))
    vet[i] = n
    
    if n % 2 == 0:
        par += 1
    
        
print(f'''{vet} 
{par}''')
    
    
    
    