vet = [0]*15
vet2 = []
for i in range(15):
    n = int(input('Insira o valor: '))
    vet[i] = n
    
    if n % 2 == 1:
        vet2.append(n)
        
print(f'''Numeros Digitados{vet}
Numeros Impar{vet2}''')
    
    
    
    