
A = int(input("Insira o valor do lado A: "))
B = int(input("Insira o valor do lado B: "))
C = int(input("Insira o valor do lado C: "))


if A + B > C and B + C > A and A + C > B:
    if A == B == C:
        print("Este é um triângulo equilátero.")
    elif A == B or B == C or C == A:
        print("Este é um triângulo isósceles. ")
    else:
        print("Este é um triângulo escaleno. ")
else:
    print("Não é possível formar um triângulo. ")    

