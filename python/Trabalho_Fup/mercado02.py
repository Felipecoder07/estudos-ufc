nomeloja = 'Meu Mercado é Show'
produtos = [] 
quantidade_produtos = 0
arquivo_produtos = "produtos.txt"
total_compra = 0


def menu():
    return print(f'''
* ━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━ * 
〡       O que deseja fazer?          〡
〡                                    〡
〡 [1] Para consultar produtos        〡
〡 [2] Para ver o estoque disponivel  〡
〡 [3] Para fazer compras             〡
〡 [0] Para sair                      〡      
* ━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━ *        
        
    ''')


def menu_cadastrar():
    return print(f'''
    *  ↦ {nomeloja} ↤  *
* ━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━ *
〡      ↦ {nomeloja} ↤               〡     
〡 [1] Cadastrar produtos             〡
〡 [2] Mostrar produtos cadastrados   〡
〡 [3] Excluir produtos               〡
〡 [0] Sair                           〡     
* ━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━ *      ''')

def cadastrar_produto():
    print('''* Cadastrar dados do produto *''')

    codigo = str(input('Digite o código do produto: '))
    if verificaProduto(codigo):
        print("Erro! Produto já cadastrado!!")
        return False

    nome = input('Digite o nome do produto: ')

    preco = float(input('Digite o preço do produto: '))
    while preco < 0 :
        print('Digite um valor positivo')
        preco = float(input('Digite o preço do produto: '))

    quantidade = int(input('Digite a quantidade em estoque do produto: '))
    while quantidade < 0 :
        print('Digite um valor positivo')
        quantidade = int(input('Digite a quantidade em estoque do produto: '))

    valor_sugerido = preco + (preco * 0.3)
    produto = {'codigo': codigo, 'nome': nome, 'preco': preco, 'valor_sugerido': valor_sugerido, 'quantidade': quantidade}
    produtos.append(produto)

    global quantidade_produtos
    quantidade_produtos += 1
        
    with open(arquivo_produtos, "w") as arquivo:
        linha = f"{produto['codigo']}/{produto['nome']}/{produto['preco']}/{produto['valor_sugerido']}/{produto['quantidade']}\n"
        arquivo.write(linha)

    return True


def verificaProduto(codigo):
    for produto in produtos:
        if codigo == produto["codigo"]:
            return produto
    return False

def mostrarProdutos():
    print("Código : Nome : Preço : Valor sugerido : Quantidade")
    for produto in produtos:
        print(f"{produto['codigo']} : {produto['nome']} : {produto['preco']:.2f} : {produto['valor_sugerido']:.2f} : {produto['quantidade']}")
        
        
def mostrarProdutos_Usuario():
    print("Código : Nome :  Valor : Quantidade")
    for produto in produtos:
        print(f"{produto['codigo']} : {produto['nome']} : {produto['valor_sugerido']:.2f} : {produto['quantidade']}")


def excluir_produto(codigo):
    for produto in produtos:
        if codigo == produto["codigo"]:
            produtos.remove(produto) #vai remover o produto
            global quantidade_produtos #torna a variavel global
            quantidade_produtos -= 1
            
            with open(arquivo_produtos, "w") as arquivo: #vai reescrever os produtos depois de excluir
                for p in produtos: 
                    linha = f"{p['codigo']}/{p['nome']}/{p['preco']}/{p['valor_sugerido']}/{p['quantidade']}\n"
                    arquivo.write(linha)
                    
            print(f"Produto com código {codigo} removido com sucesso!")
            break
    
    print(f"Produto com código {codigo} não encontrado.")


def carregar_produtos_do_arquivo():
    with open(arquivo_produtos, 'r') as arquivo:
        linhas = arquivo.readlines()
        produtos_carregados = []

        for linha in linhas:
            parte = linha.strip().split('/')
            produto = {'codigo': parte[0], 'nome': parte[1], 'preco': float(parte[2]), 'valor_sugerido': float(parte[3]), 'quantidade': int(parte[4])}
            produtos_carregados.append(produto)

            return produtos_carregados
    return []

print(f"Bem-vindo a {nomeloja}!")

produtos = carregar_produtos_do_arquivo()


def gerar_tabela_compra(carrinho):
    print("\n=== Tabela de Produtos Comprados ===")
    print("Número | Nome | Quantidade | Valor Unitário | Valor Total")
    
    for numero, item in enumerate(carrinho, start=1):
        produto = item['produto']
        quantidade = item['quantidade']
        valor_unitario = produto['valor_sugerido']
        valor_total = valor_unitario * quantidade

        print(f"{numero:6} | {produto['nome']:4} | {quantidade:11} | {valor_unitario:14.2f} | {valor_total:11.2f}")
    
    print("===================================")

# Exemplo de utilização:
# Suponha que você tenha um carrinho preenchido (lista de dicionários com informações do produto e quantidade):
# carrinho = [{'produto': {'nome': 'Produto1', 'valor_sugerido': 10.0}, 'quantidade': 2}, ...]

# Chame a função para gerar a tabela:
# gerar_tabela_compra(carrinho)



def fazer_compra():
    print("=== Fazer Compra ===")
    
    global total_compra  # valor total da compra
    carrinho = []  # lista com os produtos
    
    while True:
        mostrarProdutos_Usuario()
        codigo_produto = input("Digite o código do produto que deseja comprar (ou 0 para finalizar a compra): ")

        if codigo_produto == '0':
            break
        
        produto = verificaProduto(codigo_produto)
        
        if produto:
            quantidade_disponivel = produto['quantidade']
            
            if quantidade_disponivel == 0:
                print("Produto indisponível em estoque.")
                print('')
                adicionar_novo = input("Deseja escolher outro produto para comprar? (s/n): ").lower()
                
                if adicionar_novo == 's':
                    continue  # chama a função fazer_compra() novamente
                else:
                    break  # interrompe a compra se o usuário optar por não escolher outro produto
            
            quantidade_desejada = int(input(f"Digite a quantidade desejada para o produto {produto['nome']} (disponível: {quantidade_disponivel}): "))
            if quantidade_desejada < 1:
                print('Digite um valor positivo')
                print('')

                continue
            if quantidade_desejada > quantidade_disponivel:
                print("Quantidade indisponível em estoque. Escolha uma quantidade menor.")
                print('')

                continue

            carrinho.append({'produto': produto, 'quantidade': quantidade_desejada})

            total_compra += produto['valor_sugerido'] * quantidade_desejada

            print(f"Produto adicionado ao carrinho. Total da compra: R${total_compra:.2f}")                       

        else:
            print(f"Produto com código {codigo_produto} não encontrado.")

    if total_compra > 0:
        print(f"Total da compra: R${total_compra:.2f}")
        
        forma_pagamento(fazer_compra)


def forma_pagamento():
    global total_compra

    while True:
        pagamento = input("Escolha a forma de pagamento (1 - Cartão, 2 - Dinheiro): ")

        if pagamento == '1':
            num_parcelas = int(input("Digite o número de parcelas (máximo 4): "))
            if 1 <= num_parcelas <= 4:
                total_compra *= 1.0357  # Multiplicando o valor global pela taxa de 3,57%
                print(f"Total a ser pago: R${total_compra:.2f} em {num_parcelas} parcelas de {(total_compra/num_parcelas):.2f} cada.")
                
                confirmacao = input("Deseja confirmar a compra? (s/n): ").lower()
                
                while True:
                        
                    if confirmacao == 's':
                    
                        
                        # Atualiza o arquivo com a quantidade de produtos após a compra
                        with open(arquivo_produtos, "w") as arquivo:
                            for p in produtos:
                                linha = f"{p['codigo']}/{p['nome']}/{p['preco']}/{p['valor_sugerido']}/{p['quantidade']}\n"
                                arquivo.write(linha)
                        
                        print("Compra realizada com sucesso!")
                        
                        total_compra = 0
                        break
                        
                    else:
                        print("Compra cancelada.")
                        break
                break
                        
                       
                    
            else:
                print("Escolha uma opção válida!")

        elif pagamento == '2':
            valor_pago = float(input("Digite o valor pago em dinheiro: "))
            troco = valor_pago - total_compra
            while True:
                if troco >= 0:
                    print(f"Compra realizada com sucesso! Troco: R${troco:.2f}")
                

                    # Atualiza o arquivo com a quantidade de produtos após a compra
                    with open(arquivo_produtos, "w") as arquivo:
                        for p in produtos:
                            linha = f"{p['codigo']}/{p['nome']}/{p['preco']}/{p['valor_sugerido']}/{p['quantidade']}\n"
                            arquivo.write(linha)

                    return False
                else:
                    print("Valor pago insuficiente. Compra cancelada.")
                    break
                
                    
                
        else:
            print("Opção de pagamento inválida.")
            forma_pagamento()
            break


while True: #laço de repetição com as funções 
            #preciso nem explicar né
    menu()
    
    opcao = str(input("Digite uma opção:"))

    if opcao == '0' :
        print(f"Obrigado por comprar no {nomeloja}!")
        break
    elif opcao == '1' :
        menu_cadastrar()
        sub_opcao = str(input("Digite uma opção:"))

        if sub_opcao == '1' :
            cadastrar_produto()
        elif sub_opcao == '2' :
            mostrarProdutos()
        elif sub_opcao == '3' :
            codigo_a_excluir = str(input("Digite o código do produto a ser excluído: "))
            if excluir_produto(codigo_a_excluir):
                mostrarProdutos()
            else:
                print("Falha ao excluir o produto.")
    elif opcao == '2' :
        mostrarProdutos()
    elif opcao == '3' :
        fazer_compra()
    else:
        print("Digite uma opção válida, por gentileza!")