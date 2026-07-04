#Identificador de Maior Número:
#Solicite ao usuário três números e determine qual deles é o maior.

valor1 = int(input("Insira o primeiro valor: " ))
valor2 = int(input("Insira o segundo valor: " ))
valor3 = int(input("Insira o terceiro valor: " ))

if valor1 >= valor2 and valor1 >= valor3:
    maior = valor1
elif   valor2 >= valor1 and valor2 >= valor3:
    maior = valor2
else:
    maior = valor3
    
print ("O maior número digitado foi o ", maior )   