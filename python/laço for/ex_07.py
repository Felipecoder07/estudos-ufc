cont = 0
media = 0

while cont < 10:
    nota = int(input(f'Insira sua {cont + 1} nota: '))
    media += nota
    resultado = media/10
    cont +=1
print(f'A média foi {resultado}')