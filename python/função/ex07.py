def soma(n):
    cont = 0
    centena = n // 100
    dezena = (n % 100) // 10
    unidade = n % 10
    cont += (centena + dezena + unidade)
    print(f'Com o numero {n} {cont}({centena}+{dezena}+{unidade})')




n = int(input('Insira um  valor: '))
soma(n)
