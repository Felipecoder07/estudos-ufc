vet = []
vet2 = []
veti= []

print('''[0] finalizar o programa
[1] Vetor ordem direta
[2] Vetor ordem inversa''')

n = int(input('Qual operação ira fazer? '))

while n != 0:
    
    if n == 1:
        for i in range(10):
            n = int(input('Insira os valores: '))
            vet.append(n)
        print(f'Vetor na ordem direta {vet}')
    elif n == 2:
        for i in range(10):
             n = int(input('Insira os valores: '))
             vet2.append(n)
        veti = vet2[::-1]
        print(f'Vetor na ordem inversa {veti}')
    else:
        print('Codigo invalido')
    
    n = int(input('Qual operação deseja fazer? '))
    
print('Programa finalizado')
                
            
            