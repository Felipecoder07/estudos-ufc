valor = 0
while valor != 5:
     print('1 - adição')
     print('2 - subtração')
     print('3 - multiplicação')
     print('4 - divisão')
     print('5 - sair')

     valor = int(input('Escolha uma operação: '))    
     if valor == 1:
        num1 = int(input('Insira o primeiro valor: '))
        num2 = int(input('Insira o segundo valor: '))
        Soma = num1 + num2
        print(f'O resultado da soma é {Soma}')
     elif valor == 2:
        num1 = int(input('Insira o primeiro valor: '))
        num2 = int(input('Insira o segundo valor: '))
        Sub = num1 - num2
        print(f'O resultado da Subtração é {Sub}')
     elif valor == 3:
        num1 = int(input('Insira o primeiro valor: '))
        num2 = int(input('Insira o segundo valor: '))
        Mult = num1 * num2
        print(f'O resultado da Multiplicação é {Mult}')
     elif valor == 4:
        num1 = int(input('Insira o primeiro valor: '))
        num2 = int(input('Insira o segundo valor: '))
        Div = num1 / num2
        print(f'O resultado da Multiplicação é {Div}') 
     elif valor == 5:
        print('Saindo do programa')
            