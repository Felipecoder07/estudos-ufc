#Faça um programa que leia 3 notas, verique se as notas são válidas e exiba na tela a média destas
#notas com duas casas decimais. Uma nota válida deve ser, obrigatoriamente, um valor entre 0.00 e
#10.00, onde caso a nota não possua valor válido, este fato deve ser informado ao usuário e o programa
#termina.

nota1 = float(input("Insira a primeira nota: "))
nota2 = float(input("Insira a segunda nota: "))
nota3 = float(input("Insira a terceira nota: "))
média = (nota1+nota2+nota3)/3
if média <= 10:
    print (f" A sua média é: {média:.2f} ")
else :
    print ("Valor inválido")   