cont = 1
maior = menor = int(input('Digite o 1 numero: '))

while cont < 10:
    cont += 1
    numero = int(input(f'Digite o {cont} numero: '))
    if numero > maior:
        maior = numero
    elif numero < menor:
        menor = numero
        
print(f'O maior valor é {maior}') 
print(f'O menor valor é {menor}')   
        
        
    
    
