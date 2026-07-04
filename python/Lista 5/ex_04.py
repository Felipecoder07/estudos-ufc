valor = int(input('Insira um valor: '))
maior = valor
menor = maior

for valor in range(valor  - 1):
    num = int(input('Insira um valor: '))
    if num > maior:
        maior = num
    elif num < menor:
        menor = num
        
print(f'O maior valor digitado foi {maior} e o menor valor digitado foi o {menor}')            