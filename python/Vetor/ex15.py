vet = []
mult = []
cont = 0
for i in range(10):
    n = int(input('Insira o valor: '))
    vet.append(n)
      
x = int(input('Insira o valor de X: '))

for i in range(10):
    if vet[i] % x == 0:
        mult.append(vet[i])
        cont += 1
        
print(f'''{vet}
{mult}
{cont}''')
        
    