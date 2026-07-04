

valor1 = int(input("Digite o primeiro valor:  "))
valor2= int(input("Digite o segundo valor:  "))
valor3 = int(input("Digite o terceiro valor:  "))

if valor1 < valor2 and valor1 < valor3 and valor3 > valor2 :
    print ("valores em ordem crescente: ", valor1, valor2, valor3 )
elif valor1 < valor2 and valor1 < valor3 and valor2 > valor3 :
    print ("valores em ordem crescente: ", valor1, valor3, valor2 )   
elif valor2 > valor1 and valor2 > valor3 and valor1 < valor3 :
    print ("valores em ordem crescente: ", valor2, valor3, valor1 )
elif valor2 > valor1 and valor2 > valor3 and valor3 < valor1 :
    print ("valores em ordem crescente: ", valor2, valor1, valor3 )   
elif valor3 > valor1 and valor3 > valor2 and valor1 < valor2 :
    print ("valores em ordem crescente: ", valor3, valor1, valor2)    
else :
    print ("valores em ordem crescente: ", valor3, valor2, valor1)