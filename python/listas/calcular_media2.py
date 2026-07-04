nota1 = float (input("Digite a sua primeira nota: "))
nota2 = float (input("Digite a sua segunda nota: "))
média = (nota1 + nota2)/2
if (média >= 7):
    print ("O aluno foi aprovado com a média %f " %média)
elif (média >=4):
    print ("Prova final ")
    nf = float (input("Insira sua nota final "))
    mf = (nf+ média)/2
    if (mf >= 5 and nf >= 4):
        print ("aprovado")
    else:
        print ("reprovado")    
else:
    print ("O aluno foi reprovado com a média %f " %média )
    