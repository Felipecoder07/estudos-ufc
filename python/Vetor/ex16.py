veta = []
vetb = []
vetc = []

for i in range(10):
    a = int(input(f'Insira o {i + 1}° valor do vetor a: '))
    veta.append(a)
    
for i in range(10):
    b = int(input(f'Insira o {i + 1}° valor do vetor b: '))
    vetb.append(b)
    
for i in range(10):
    vetc.append(veta[i] - vetb[i])
    
    

print(veta,vetb,vetc)    