def primo(n):
    vet = [0]*n
    cont = 0
    for i in range(2, n):
        vet[i] = i
        for c in range(2, i):
            if i % c == 0:
                break 
            
        else:
             cont += 1
                
            
    print(f'Tem {cont} numeros primos')


n = int(input('Insira um valor: '))
primo(n)                                                                          