x = int(input('Insira um valor de x: '))
n = int(input('Insira um valor de n (que não seja negativo): '))

if n < 0:
    print('O valor de n não pode ser negativo')
else:
    result = 1

    for i in range(n):
        result *= x
    print(f'O valor de {x} elevado a {n} é {result}')
    
      