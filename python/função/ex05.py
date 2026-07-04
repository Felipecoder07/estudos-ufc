def cateto(*num):
    h = ((a**2) + (b**2)) ** 0.5
    print(f'A = {a} B = {b} HIPOTENUSA = {h}')


a = int(input('Insira o valor de a: '))
b = int(input('Insira o valor de b: '))
cateto(a, b)