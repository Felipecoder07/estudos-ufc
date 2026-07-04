import os 



def menu_user():
    global admin_logado
    adm_credenciais = {'adm': 123}
    print(f'''
     *━━━━━━━━━━━━━━━━━━━━━━━━━━━━━*
    〡 {nomeloja}          〡
    〡━━━━━━━━━━━━━━━━━━━━━━━━━━━━━〡
    〡                             〡
    〡 [1] ADMINISTRADOR           〡
    〡 [2] CLIENTE                 〡
    〡 [0] SAIR                    〡
    〡                             〡
     *━━━━━━━━━━━━━━━━━━━━━━━━━━━━━*
        ''')

    user = str(input('Insira a opção desejada: '))
    
    if user == '1':
        adm_user = str(input('Digite o nome de usuário do administrador: '))
        adm_senha = str(input('Digite a senha do administrador: '))

        print(f'Usuário inserido: {adm_user}, Senha inserida: {adm_senha}')

        if adm_user == 'adm' and adm_senha == str(adm_credenciais['adm']):
            print("Login Feito! ")
            print(' ')
            admin_logado = True
            
            return False
        
        else:
            print("Credenciais inválidas. Tente novamente.")
            print(' ')
            menu_user()

    elif user == '2':
        print("Opção 2 selecionada - Cliente")
        cadastro_cliente()

    elif user == '0':
        print("Saindo do programa. Até logo!")

    else:
        print("Opção inválida. Por favor, escolha novamente.")
        menu_user()
        
        
def cadastro_cliente():
    print(f'''
        *━━━━━━━━━━━━━━━━━━━━━━━━*
        〡      {nomeloja}   〡
        〡━━━━━━━━━━━━━━━━━━━━━━━〡
        〡                       〡
        〡  [1] ENTRAR COM LOGIN 〡
        〡  [2] CADASTRAR        〡
        〡  [0] SAIR             〡
        〡                       〡
        *━━━━━━━━━━━━━━━━━━━━━━━━*
            ''')

    cliente_opcao = str(input('Insira a opção desejada: '))
    while True:
        if cliente_opcao == '1':
            cliente_cpf = str(input('Digite o CPF do cliente: '))
            cliente_senha = str(input('Digite a senha do cliente: '))

            if cliente_cpf in clientes and cliente_senha == clientes[cliente_cpf]:
                print("Login Feito! (Cliente)")
                print('')
                
                return False
            
            else:
                print("CPF do cliente não encontrado ou senha incorreta. Tente novamente.")
                print('')
                cadastro_cliente()

        elif cliente_opcao == '2':
            novo_cliente_cpf = str(input('Digite o CPF para o novo cliente: '))
            clientes[novo_cliente_cpf] = str(input('Digite a senha para o novo cliente: '))
            print("Cliente cadastrado com sucesso!")
            cadastro_cliente()
            return False
        
        elif cliente_opcao == '0':
            # Adicione um break para sair do loop ao escolher '0'
            return

        else:
            print("Opção inválida. Por favor, escolha novamente.")

            # Exemplo de uso
            menu_user()



    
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
〡 [4] Relatorio de vendas            〡
〡 [0] Sair                           〡     
* ━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━ *      ''')

def cadastrar_produto():
    print('''* Cadastrar dados do produto *''')

    codigo = str(input('Digite o código do produto: '))
    if verificaProduto(codigo):
        print("Erro! Produto já cadastrado!!")
        return False

    nome = str(input('Digite o nome do produto: '))
    
    preco = float(input('Digite o preço do produto: '))
    while preco < 0:
        print('Digite um valor positivo')
        preco = float(input('Digite o preço do produto: '))

    quantidade = int(input('Digite a quantidade em estoque do produto: '))
    while quantidade < 0:
        print('Digite um valor positivo')
        quantidade = int(input('Digite a quantidade em estoque do produto: '))

    valor_sugerido = preco + (preco * 0.3)
    produto = {'codigo': codigo, 'nome': nome, 'preco': preco, 'valor_sugerido': valor_sugerido, 'quantidade': quantidade}
    produtos.append(produto)

    global quantidade_produtos
    quantidade_produtos += 1

    with open(arquivo_produtos, "w") as arquivo:
        for produto in produtos:
            linha = f"{produto['codigo']}/{produto['nome']}/{produto['preco']}/{produto['valor_sugerido']}/{produto['quantidade']}\n"
            arquivo.write(linha)


    #return True

def verificaProduto(codigo):
    for produto in produtos:
        if codigo == produto["codigo"]:
            return produto
    return False


    
def mostrarProdutos():      
    print("Código : Nome :  Valor : valor sugerido : Quantidade")
    for produto in produtos:
        print(f"{produto['codigo']} : {produto['nome']} : {produto['preco']:.2f} : {produto['valor_sugerido']:.2f} : {produto['quantidade']}")
    

def mostrarProdutos_Usuario():     
    print("Código : Nome : Preço :  Quantidade")
    for produto in produtos:
        print(f"{produto['codigo']} : {produto['nome']} : {produto['valor_sugerido']:.2f} : {produto['quantidade']}")
        

def excluir_produto(codigo):
    for produto in produtos:
        if codigo == produto["codigo"]:
            produtos.remove(produto) 
            global quantidade_produtos 
            quantidade_produtos -= 1
            
            with open(arquivo_produtos, "w") as arquivo: 
                for p in produtos: 
                    linha = f"{p['codigo']}/{p['nome']}/{p['preco']}/{p['valor_sugerido']}/{p['quantidade']}\n"
                    arquivo.write(linha)
                    
            print(f"Produto com código {codigo} removido com sucesso!")
            break
    
    print(f"Produto com código {codigo} não encontrado.")

def carregar_produtos_do_arquivo():
    if os.path.exists(arquivo_produtos):
        with open(arquivo_produtos, 'r') as arquivo:
            linhas = arquivo.readlines()
            produtos_carregados = []

            for linha in linhas:
                parte = linha.strip().split('/')
                produto = {'codigo': parte[0], 'nome': parte[1], 'preco': float(parte[2]), 'valor_sugerido': float(parte[3]), 'quantidade': int(parte[4])}
                produtos_carregados.append(produto)

        return produtos_carregados
    else:
        return []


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

def fazer_compra():
    print("=== Fazer Compra ===")
    
    global total_compra 
    carrinho = [] 
    
    while True:
        mostrarProdutos_Usuario()
        codigo_produto = str(input("Digite o código do produto que deseja comprar (ou 0 para finalizar a compra): "))

        if codigo_produto == '0':
            break
        
        produto = verificaProduto(codigo_produto)
        
        if produto:
            quantidade_disponivel = produto['quantidade']
            
            if quantidade_disponivel == 0:
                print("Produto indisponível em estoque.")
                print()
                adicionar_novo = input("Deseja escolher outro produto para comprar? (s/n): ").lower()
                
                if adicionar_novo == 's':
                    continue  
                else:
                    break  
            
            quantidade_desejada = int(input(f"Digite a quantidade desejada para o produto {produto['nome']} (disponível: {quantidade_disponivel}): "))
            if quantidade_desejada < 1:
                print('Digite um valor positivo')
                print()
                continue
            if quantidade_desejada > quantidade_disponivel:
                print("Quantidade indisponível em estoque. Escolha uma quantidade menor.")
                print()
                continue

            carrinho.append({'produto': produto, 'quantidade': quantidade_desejada})

            total_compra += produto['valor_sugerido'] * quantidade_desejada

            produto['quantidade'] -= quantidade_desejada

            print(f"Produto adicionado ao carrinho. Total da compra: R${total_compra:.2f}")                       

        else:
            print(f"Produto com código {codigo_produto} não encontrado.")

    if total_compra > 0:
        print(f"Total da compra: R${total_compra:.2f}")
        forma_pagamento()
        
        

def forma_pagamento():
    global total_compra

    while True:
        pagamento = input("Escolha a forma de pagamento (1 - Cartão, 2 - Dinheiro): ")

        if pagamento == '1':
            num_parcelas = int(input("Digite o número de parcelas (máximo 4): "))
            if 1 <= num_parcelas <= 4:
                total_compra *= 1.0357  
                print(f"Total a ser pago: R${total_compra:.2f} em {num_parcelas} parcelas de {(total_compra/num_parcelas):.2f} cada.")
                
                confirmacao = input("Deseja confirmar a compra? (s/n): ").lower()
                
                if confirmacao == 's':
                
                    with open(arquivo_produtos, "w") as arquivo:
                        for p in produtos:
                            linha = f"{p['codigo']}/{p['nome']}/{p['preco']}/{p['valor_sugerido']}/{p['quantidade']}\n"
                            arquivo.write(linha)
                    
                    print("Compra realizada com sucesso!")
                    total_compra = 0
                    break
                if confirmacao == 'n' :
                    print("Compra cancelada.")
                    print(' ')
                    fazer_compra()
                    break
                
                else :
                    print('Digite uma opção valida: ')
                
            else:
                print("Escolha uma opção válida!")

        elif pagamento == '2':
            valor_pago = float(input("Digite o valor pago em dinheiro: "))
            if valor_pago < 0:
                while True:
                    valor_positivo = int(input('Digite um valor positivo: '))
                    if valor_positivo > 0:
                        valor_pago = valor_positivo
                        print('')
                        break
                        
            troco = valor_pago - total_compra
            if troco >= 0:
                print(f"Compra realizada com sucesso! Troco: R${troco:.2f}")
            
                with open(arquivo_produtos, "w") as arquivo:
                    for p in produtos:
                        linha = f"{p['codigo']}/{p['nome']}/{p['preco']}/{p['valor_sugerido']}/{p['quantidade']}\n"
                        arquivo.write(linha)
                
                total_compra = 0
                break
            else:
                print("Valor pago insuficiente. Compra cancelada.")
                break
        else:
            print("Opção de pagamento inválida.")
            continue
        with open(arquivo_vendas, "w") as arquivo:            
                        
                        
                            
                        
                   
   
            total_clientes = len(clientes)

   
            with open(arquivo_vendas, "w") as arquivo:
                    arquivo.write(str(total_compra))

   
            with open(arquivo_vendas, "r") as arquivo:
                    conteudo = arquivo.read()
                    linhas = conteudo.split('\n')
            if len(linhas) > 1:
            
                        total_clientes_anterior = int(linhas[1].split(' \ ')[1])
                        total_clientes += total_clientes_anterior

 
            with open(arquivo_vendas, "a") as arquivo:
                    arquivo.write("\n")
                    arquivo.write(f"Total de clientes: {total_clientes}")

                        
                        
                        
                        
                        
                        
                        
                
                    total_compra = 0
                    break
           # else:
            #print("Valor pago insuficiente. Compra cancelada.")
               # break
             #else:
            #print("Opção de pagamento inválida.")
    



    
def registrar_venda(carrinho):
    global usuarios
    usuarios += 1

    with open(arquivo_vendas, 'a') as arquivo:
        arquivo.write(f"Cliente {usuarios}:\n")
        for item in carrinho:
            produto = item['produto']
            quantidade = item['quantidade']
            valor_total = produto['valor_sugerido'] * quantidade
            arquivo.write(f"{produto['nome']} - Quantidade: {quantidade}, Valor Total: R${valor_total:.2f}\n")
        arquivo.write(f"Total da Compra: R${total_compra:.2f}\n\n")
        


def relatorio():
    
    if os.path.exists(arquivo_vendas):
        with open(arquivo_vendas, 'r') as arquivo:
            relatorio_vendas = arquivo.read()
            print(relatorio_vendas)
    else:
        print("Nenhum relatório de vendas disponível.")
        with open(arquivo_vendas, 'w'):
            pass
        
        #with open(arquivo_vendas, 'a+') as arquivo:
         #   arquivo.write("Arquivo de relatório criado.\n")
        


nomeloja = 'MEU MERCADO É SHOW'
produtos = []
quantidade_produtos = 0
arquivo_produtos = 'produtos.txt'
arquivo_vendas = 'relatorio_vendas.txt'
total_compra = 0
clientes = {}
admin_logado = False
usuarios = 0
produtos = carregar_produtos_do_arquivo()

print(f"Bem-vindo a {nomeloja}!")
 
menu_user()

while True:

        menu()
        opcao = str(input("Digite uma opção:"))

        if opcao == '0':
            print(f"Volte sempre ao {nomeloja}!")
            break
        elif opcao == '1':
            if admin_logado:
                menu_cadastrar()
                sub_opcao = str(input("Digite uma opção:"))

                if sub_opcao == '1':
                    cadastrar_produto()
                elif sub_opcao == '2':
                    mostrarProdutos()
                elif sub_opcao == '3':
                    codigo_a_excluir = str(input("Digite o código do produto a ser excluído: "))
                    #if excluir_produto(codigo_a_excluir):
                        excluir_produto()
                        mostrarProdutos()
        
                    else:
                        print("Falha ao excluir o produto.")
                        
                elif sub_opcao == '4':
                    relatorio()
            else:
                print("Você precisa fazer login como administrador para acessar esta opção.")
                
                
                
                
        elif opcao == '2':
            mostrarProdutos_Usuario()
        elif opcao == '3':
            fazer_compra()
            
        else:
            print("Digite uma opção válida, por gentileza!")

