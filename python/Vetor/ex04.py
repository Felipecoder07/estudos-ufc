vet = [0]*10
vet2 = [0]*10

for i in range(10):
    n = int(input('Insira um valor: '))
    vet[i] = n
    vet2[i] = n**n
    
print(f'''{vet} 
{vet2}''')