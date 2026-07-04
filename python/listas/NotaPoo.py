#  PARTE 1 
pt1_teorica = 4.2
pt1_pratica = 0
exerc_ind1 = 9.8
exerc_grupo1 = 7.7

media_prova1 = (2 * pt1_teorica + pt1_pratica) / 3
media_parte1 = (2 * media_prova1 + 2 * exerc_ind1 + exerc_grupo1) / 5

#  PARTE 2 
pt2_teorica = 8.6
pt2_pratica = 9.7
exerc_ind2 = 8.9
lab = 9.2
apresentacao = 2
codigo = 2

media_prova2 = (pt2_teorica + 3 * pt2_pratica) / 4
media_trabalho = (apresentacao + 2 * codigo) / 3
media_grupo2 = (lab + 2 * media_trabalho) / 3
media_parte2 = (2 * media_prova2 + exerc_ind2 + 2 * media_grupo2) / 5

#  RESULTADO FINAL 
media_final = (media_parte1 + media_parte2) / 2

print(f"Média Parte 1: {media_parte1:.2f}")
print(f"Média Parte 2: {media_parte2:.2f}")
print(f"Média Final: {media_final:.2f}")
