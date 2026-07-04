cont = 0
valor = 0

valor1 = int(input('Insira o primeiro valor: '))
maior = valor1
menor = valor1
cont +=1   

while cont < 10:
    num = int(input(f'Insira o {cont + 1} valor: '))
    valor += num
    cont += 1
    if num > maior:
        maior = num
    if num < menor:
        menor = num  
print(f'O maior valor digitado foi {maior} e o menor foi {menor}')          
        
    