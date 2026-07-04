#Leia o salário de um trabalhador e o valor da prestação de um empréstimo. Se a prestação for maior
#que 20% do salário então imprima: Empréstimo não concedido, caso contrário imprima: Empréstimo
#concedido.

salario = float(input("Digite o valor do seu salário:  "))
prestação= float(input("Digite o valor da prestação:  "))

valor = salario * 0.20

if prestação > valor :
    print ("Empréstimo não concedido!")
    
else :
    print ("Empréstimo concedido!")    
    