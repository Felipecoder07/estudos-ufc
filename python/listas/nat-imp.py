from PIL import Image, ImageDraw

# Tamanho da imagem (largura x altura)
largura = 400
altura = 300

# Cria uma nova imagem em branco com a especificação de tamanho
imagem = Image.new("RGB", (largura, altura), "white")

# Cria um objeto ImageDraw para desenhar na imagem
desenho = ImageDraw.Draw(imagem)

# Desenha um retângulo vermelho no centro da imagem
retangulo_cor = (255, 0, 0)  # Vermelho (R, G, B)
retangulo_pos = [(largura // 4, altura // 4), (3 * largura // 4, 3 * altura // 4)]
desenho.rectangle(retangulo_pos, fill=retangulo_cor)

# Salva a imagem como um arquivo
imagem.save("imagem.png")

# Exibe a imagem (opcional)
imagem.show()
    