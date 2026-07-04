def list(*num):
    if n1 and n2 > 0:
        if n1 < n2:
            soma = 0
            vet = []
            for i in range(n1 + 1,n2):
                vet.append(i)
                soma += i
            print(f'A soma dos numeros entre eles é {soma} um vetor com os numeros entre eles {vet}')
            
        if n1 > n2:
            soma = 0
            vet = []
            for i in range(n2 + 1,n1):
                vet.append(i)
                soma += i
            print(f'A soma dos numeros entre eles é {soma} um vetor com os numeros entre eles {vet}')
    else:
        print('Não pode usar numero negativo irmão')            
                
        
n1 = int(input('Insira o primeiro valor: '))
n2 = int(input('Insira o segundo valor: '))

list()