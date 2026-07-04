teorica1 = 4.8
pratica1 = 0
ai1 = 8.95
ag1 = 8.7

p1 = (((2*teorica1) + pratica1))/3
av1 = (((2*p1) + (2*ai1) + ag1))/5

print(f"Media av1: {av1}")

#######################################

teorica2 = 5.1
pratica2 = 0.6
ai2 = 9.9
atvdLab = 9.7
trabalho = 8  #colocar nota do trabalho aqui
ag2 = (atvdLab + 2*trabalho)/3

p2 = (teorica2 + 3*(pratica2))/4
av2 = ((2*p2) + ai2 + (2*ag2))/5

print(f"Media av2: {av2}")

mediaFinal = (av1+av2)/2

print(f"Media final: {round(mediaFinal,2)}")