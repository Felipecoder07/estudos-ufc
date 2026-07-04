#Usando if e elif , escreva um programa que leia um inteiro entre 1 e 7 e imprima o dia da semana
#correspondente a este numero. Isto é, domingo se 1, segunda-feira se 2, e assim por diante.  

dia_semana = int(input("Insira um número para saber o dia da semana correspondente: "))

if dia_semana == 1:
    print("Domingo")
elif dia_semana ==2 :
    print("Segunda")
elif dia_semana == 3:        
    print("Terça")
elif dia_semana == 4:
    print("Quarta")
elif dia_semana == 5:
    print("Quinta")
elif dia_semana == 6:
    print("Sexta")
elif dia_semana == 7:
    print("Sábado")
else:
    print("Numero inválido")                    
    



