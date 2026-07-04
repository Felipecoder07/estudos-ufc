vet1 = []
vet2 = []
vetip = []

for i in range(10):
    n = int(input(f'Insira o {i + 1}° '))
    vet1.append(n)
    
for i in range(10):
    n = int(input(f'Insira o {i + 1}° '))
    vet2.append(n)
    
for i in range(10):
    if i % 2 == 0:
        vetip.append(vet1[i])
      
    else:
        vetip.append(vet2[i])
  
print(vet1, vet2, vetip)          
    