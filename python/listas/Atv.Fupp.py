while True:
    print ("Menu")
    print ("[1] número decimal para conversão binária")
    print ("[2] número binário para conversão decimal")
    print ("[28092023]  Encerrar")

    num_digit = int(input("Escolha uma opção: "))

    if num_digit == 1:
        decimal = int(input("Insira um valor decimal: "))
        binario = bin(decimal)
        print(F" O número convertido é {binario} ")
    elif num_digit == 2:
        binario = (input("Insira um valor binário: "))
        decimal = int(binario, 2)
        print (f"O número convertido é {decimal} ")
    elif num_digit == 28092023:
        int(input("Programa encerrado"))
        break
    else:
        print("Opção inválido ")   
        
