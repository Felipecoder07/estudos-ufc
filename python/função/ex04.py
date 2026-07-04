def quad(num):
    if num > 0:
        raiz = num ** 0.5
        if raiz ** 2 == num:
            print(f'O {num} é um quadrado perfeito')
        else:
            print('Não é um quadrado perfeito')
            
    else:
        print('Não é um quadrado perfeito')



numero = int(input('Insira um numero: '))
quad(numero)