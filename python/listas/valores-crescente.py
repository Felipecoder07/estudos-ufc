#Leia o salário de um trabalhador e o valor da prestação de um empréstimo. Se a prestação for maior
#que 20% do salário então imprima: Empréstimo não concedido, caso contrário imprima: Empréstimo
#concedido.

valor1 = int(input("Digite o primeiro valor:  "))
valor2= int(input("Digite o segundo valor:  "))
valor3 = int(input("Digite o terceiro valor:  "))

valores = [valor1, valor2, valor3]

valores.sort()

print ("valores em ordem crescente: ", valores)
