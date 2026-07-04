

idade = int(input("Insira sua idade: "))
Tempt = int(input("Insira seu tempo de serviço: "))

Aposenta = 0

if idade >= 65:
    Aposenta = 1
elif Tempt >= 25:
    Aposenta = 1
elif idade >= 60 and Tempt >= 25:
    Aposenta = 1
    
if  Aposenta :
    print ("O trabalhador pode se aposentar")
else :
    print ("O trabalhador não pode se aposentar")   
       
    
            
   


