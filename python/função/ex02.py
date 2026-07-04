def mes(nmes):
    meses = [
        'janeiro', 'fevereiro', 'março', 'abriu', 'maio', 'junho', 'julho', 'agosto', 'setembro', 'outubro', 'novembro', 'dezembro'  ]
    return meses[nmes - 1]



dia = int(input('Insira o dia: '))
dmes = int(input('Insira o mes: '))
ano = int(input('Insira o ano: '))

nome_do_mes = mes(mes)

print(f'Data: {dia:02d}/{dmes:02d}/{ano}, imprimir: {dia} de {nome_do_mes} de {ano}')