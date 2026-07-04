def area(larg, comp):
   a = larg * comp
   print(f'A area de um terreno com {larg} X {comp} é de {a} m2')
   
    
    
print('    CONTROLE DE TERRENOS')
print('-' * 30)
l = float(input('Insira a largura do terreno: '))
c = float(input('Insira o comprimento do terreno: '))
area(l, c)