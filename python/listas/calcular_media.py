nota1 = float (input("Digite a sua primeira nota: "))
nota2 = float (input("Digite a sua segunda nota: "))
média = (nota1 + nota2)/2
if (média >= 7):
    print ("O aluno foi aprovado com a média %f " %média)
elif (média >=4):
    print ("Prova final ")
else:
    print ("O aluno foi reprovado com a média %f " %média )
