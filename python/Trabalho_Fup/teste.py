def fazer_compra():
    print("=== Fazer Compra ===")
    
    total_compra = 0  # valor total da compra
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
                
                adicionar_novo = input("Deseja escolher outro produto para comprar? (s/n): ").lower()
                
                if adicionar_novo == 's':
                    continue  # chama a função fazer_compra() novamente
                else:
                    break  # interrompe a compra se o usuário optar por não escolher outro produto
            
            quantidade_desejada = int(input(f"Digite a quantidade desejada para o produto {produto['nome']} (disponível: {quantidade_disponivel}): "))

            if quantidade_desejada > quantidade_disponivel:
                print("Quantidade indisponível em estoque. Escolha uma quantidade menor.")
                continue

            carrinho.append({'produto': produto, 'quantidade': quantidade_desejada})

            total_compra += produto['valor_sugerido'] * quantidade_desejada

            print(f"Produto adicionado ao carrinho. Total da compra: R${total_compra:.2f}")
            
            # Subtrai a quantidade comprada do estoque
            produto['quantidade'] -= quantidade_desejada

        else:
            print(f"Produto com código {codigo_produto} não encontrado.")

    if total_compra > 0:
        print(f"Total da compra: R${total_compra:.2f}")
        
        
        
        
        
        
        
        
        
        
        
        
        
        
        
        def forma_pagamento():
            pagamento = input("Escolha a forma de pagamento (1 - Cartão, 2 - Dinheiro): ")
        
            if forma_pagamento == '1':
                num_parcelas = int(input("Digite o número de parcelas (máximo 4): "))
                if num_parcelas <= 4:
                   total_compra *= 1.0357  # taxa de 3,57% em compras no cartão

                print(f"Total a ser pago: R${total_compra:.2f} em {num_parcelas} parcelas de {(total_compra/num_parcelas):.2f} cada.")
            elif forma_pagamento == '2':
                valor_pago = float(input("Digite o valor pago em dinheiro: "))
                troco = valor_pago - total_compra
        
            if troco >= 0:
                print(f"Compra realizada com sucesso! Troco: R${troco:.2f}")
                gerar_tabela_compra(carrinho)
                
                # Atualiza o arquivo com a quantidade de produtos após a compra
                with open(arquivo_produtos, "w") as arquivo:
                    for p in produtos:
                        linha = f"{p['codigo']}/{p['nome']}/{p['preco']}/{p['valor_sugerido']}/{p['quantidade']}\n"
                        arquivo.write(linha)
                else:
                    print("Valor pago insuficiente. Compra cancelada.")
            else:
                print("Opção de pagamento inválida.")
                
                
                
                
                
                
                
                
                
                
                
                def forma_pagamento():
    pagamento = input("Escolha a forma de pagamento (1 - Cartão, 2 - Dinheiro): ")

    if pagamento == '1':
        num_parcelas = int(input("Digite o número de parcelas (máximo 4): "))
        if num_parcelas <= 4:
            total_compra *= 1.0357  # taxa de 3,57% em compras no cartão

        print(f"Total a ser pago: R${total_compra:.2f} em {num_parcelas} parcelas de {(total_compra/num_parcelas):.2f} cada.")
    elif pagamento == '2':
        valor_pago = float(input("Digite o valor pago em dinheiro: "))
        troco = valor_pago - total_compra

        if troco >= 0:
            print(f"Compra realizada com sucesso! Troco: R${troco:.2f}")
            gerar_tabela_compra(carrinho)

            # Atualiza o arquivo com a quantidade de produtos após a compra
            with open(arquivo_produtos, "w") as arquivo:
                for p in produtos:
                    linha = f"{p['codigo']}/{p['nome']}/{p['preco']}/{p['valor_sugerido']}/{p['quantidade']}\n"
                    arquivo.write(linha)
        else:
            print("Valor pago insuficiente. Compra cancelada.")
    else:
        print("Opção de pagamento inválida.")
    