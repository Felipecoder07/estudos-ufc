Ratos = int(input("Insira o valor de DepuRatos que votaram a favor do golpe: "))
Roedores= int(input("Insira o valor de SenaRoedores que votaram a favor do golpe: "))

if Ratos < 342 :
    print("Colocaram Fogo na Câmara dos DepuRatos e Evitaram o Golpe")
elif Ratos >= 342 and Roedores < 54 :
    print("Homens Bombas Explodiram o Senado Federal e Evitaram o Golpe. ")
elif Ratos >= 342 and Roedores >= 54 :
    print("Nem Goku, nem Naruto e muitos menos os Vingadores. Tome Golpe. ")
else:
    print("Tá pagando de doido?")    