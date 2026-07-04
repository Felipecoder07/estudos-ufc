rep = int(input("Digite a quantidade de repetições: "))

cont = 0
while cont < rep:
    
    PN = float(input("Digite a posição inicial de Naruto: "))
    PS = float(input("Digite a posição inicial de Sasuke: "))
    VN = float(input("Digite a velocidade de Naruto: "))
    VS = float(input("Digite a velocidade de Sasuke: "))
    if VN == VS:
        if PN == PS:
            print("Naruto e Sasuke estão na mesma posição inicial.")
        else:
            print("Sasuke Chegou no Esconderijo do Orochimaru")
    else:
        tempo = (PS - PN) / (VN - VS)
        if tempo < 0:
            print("Sasuke Chegou no Esconderijo do Orochimaru")
        else:
            posicao = PN + VN * tempo
            print(f"Naruto e Sasuke se encontrarão na posição {posicao:.2f}")
    cont += 1
    