from flask import Flask, request
from twilio.twiml.messaging_response import MessagingResponse
import sqlite3
import requests

# Configuração do Flask
app = Flask(__name__)

# Configurações do Twilio
TWILIO_ACCOUNT_SID = "OU5d0890b02d1d535dccb390d638574f52"
TWILIO_AUTH_TOKEN = "71df4c4a3f7025fc733ed8d40c42d286"
TWILIO_WHATSAPP_NUMBER = "whatsapp:+5589994562346"

# Simulação de pagamento online
PAGAMENTO_URL = "https://pagamento-fake.com/api"

# Criar Banco de Dados (SQLite)
def init_db():
    conn = sqlite3.connect("pizzaria.db")
    cursor = conn.cursor()
    cursor.execute('''CREATE TABLE IF NOT EXISTS pedidos (
                        id INTEGER PRIMARY KEY AUTOINCREMENT,
                        cliente TEXT,
                        pedido TEXT,
                        status TEXT
                    )''')
    conn.commit()
    conn.close()

init_db()

# Cardápio
CARDAPIO = {
    "1": {"nome": "Pizza de Calabresa", "preco": 30.0},
    "2": {"nome": "Pizza de Quatro Queijos", "preco": 35.0},
    "3": {"nome": "Pizza de Frango com Catupiry", "preco": 32.0},
}

# Fluxo do Bot
def processar_mensagem(mensagem, cliente):
    mensagem = mensagem.strip().lower()

    if mensagem in ["oi", "olá", "menu", "cardápio"]:
        resposta = "🍕 *Bem-vindo à Pizzaria!* 🍕\nEscolha uma opção:\n"
        for codigo, pizza in CARDAPIO.items():
            resposta += f"{codigo} - {pizza['nome']} - R$ {pizza['preco']}\n"
        resposta += "\nDigite o número da pizza para fazer o pedido."
        return resposta

    elif mensagem in CARDAPIO:
        pizza = CARDAPIO[mensagem]
        salvar_pedido(cliente, pizza["nome"])
        return f"✅ Pedido confirmado: *{pizza['nome']}* por R$ {pizza['preco']}\nDigite 'status' para ver o status do pedido."

    elif mensagem == "status":
        status = verificar_status(cliente)
        return f"📦 Status do seu pedido: {status}"

    elif mensagem == "pagar":
        return processar_pagamento(cliente)

    elif mensagem == "cancelar":
        cancelar_pedido(cliente)
        return "❌ Seu pedido foi cancelado."

    return "❓ Não entendi. Digite 'menu' para ver o cardápio."

# Funções do Banco de Dados
def salvar_pedido(cliente, pedido):
    conn = sqlite3.connect("pizzaria.db")
    cursor = conn.cursor()
    cursor.execute("INSERT INTO pedidos (cliente, pedido, status) VALUES (?, ?, ?)", (cliente, pedido, "Em preparo"))
    conn.commit()
    conn.close()

def verificar_status(cliente):
    conn = sqlite3.connect("pizzaria.db")
    cursor = conn.cursor()
    cursor.execute("SELECT status FROM pedidos WHERE cliente = ? ORDER BY id DESC LIMIT 1", (cliente,))
    resultado = cursor.fetchone()
    conn.close()
    return resultado[0] if resultado else "Nenhum pedido encontrado."

def cancelar_pedido(cliente):
    conn = sqlite3.connect("pizzaria.db")
    cursor = conn.cursor()
    cursor.execute("DELETE FROM pedidos WHERE cliente = ?", (cliente,))
    conn.commit()
    conn.close()

# Simulação de Pagamento
def processar_pagamento(cliente):
    conn = sqlite3.connect("pizzaria.db")
    cursor = conn.cursor()
    cursor.execute("SELECT pedido FROM pedidos WHERE cliente = ? ORDER BY id DESC LIMIT 1", (cliente,))
    pedido = cursor.fetchone()
    
    if pedido:
        pedido = pedido[0]
        pagamento = requests.post(PAGAMENTO_URL, json={"cliente": cliente, "pedido": pedido, "valor": 30.0})
        if pagamento.status_code == 200:
            cursor.execute("UPDATE pedidos SET status = 'Pago' WHERE cliente = ?", (cliente,))
            conn.commit()
            conn.close()
            return f"💰 Pagamento confirmado para {pedido}. Seu pedido está a caminho!"
        else:
            return "⚠️ Erro no pagamento. Tente novamente."
    
    return "⚠️ Nenhum pedido encontrado para pagamento."

# Rota do WhatsApp Webhook
@app.route("/whatsapp", methods=["POST"])
def whatsapp():
    numero_cliente = request.form.get("From")
    mensagem_recebida = request.form.get("Body")

    resposta_texto = processar_mensagem(mensagem_recebida, numero_cliente)
    
    resposta = MessagingResponse()
    resposta.message(resposta_texto)

    return str(resposta)

# Iniciar Servidor
if __name__ == "__main__":
    app.run(debug=True)
