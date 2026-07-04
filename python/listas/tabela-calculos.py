# Faça um programa que receba dois números e execute as operações listadas a seguir de acordo com
#a escolha do usuário.  
    
def média (num1, num2):
    return (num1 + num2)/2
    
def diferença (num1, num2):
    return (num1 - num2)
    
def multiplicação (num1, num2):
    return (num1 * num2)
    
def divisão (num1, num2):
    if num2 != 0:
        return (num1 / num2)
    else :
        return ("Erro não é possível dividir por zero")
        
operação = int(input("Escolha a operação (1 - Média, 2 - Diferença, 3 - Produto, 4 - Divisão): "))

num1 = float(input("Digite o primeiro valor"))
num2 = float(input("Digite o segundo valor"))

if operação == 1:
    resultado = média(num1, num2)
    print(f"A média entre {num1} e {num2} é {resultado}")
elif operação == 2:
    resultado = diferença(max(num1, num2), min(num1, num2))
    print (f"A diferença entre o menor e o maior é {resultado}")
elif operação == 3:
    resultado = multiplicação(num1, num2)
    print (f"A multiplicação entre {num1} e {num2} é {resultado}")
elif operação == 4:
    resultado = divisão(num1, num2)
    print (f"A divisão entre {num1} e {num2} é {resultado}")
else:
    print ("OPÇÃO INVALIDA!!!?")       
          
    
            
   


