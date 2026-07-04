

número = float(input("Insira um número para obter a raiz: "))

if número >= 0:
    raiz = número ** 0.5
    raiz_formatada = "%.2f" % raiz
    print("A raiz do número escolhido é : ", raiz_formatada )
else:
    print ("número inválido")
        

