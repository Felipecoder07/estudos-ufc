cont = 0
valor = 0

while cont < 10:
    num = int(input('Insira um valor: '))
    if num > 0:
        valor += num
        media = valor/10
        cont +=1
    else:
        print('O valor digitado é negativo, insira um valor positivo')  
print(f'A média dos valores digitados é {media}')          
        