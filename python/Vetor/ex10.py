vet = []*15
notas = 0
for i in range(15):
    n = int(input('Insira a nota: '))
    vet.append(n)
    notas += n
    media = notas / 15
print(f'''VETOR {vet}
MEDIA DA TURMA {media}''')