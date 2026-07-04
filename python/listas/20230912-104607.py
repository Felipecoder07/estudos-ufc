import uuid
from datetime import datetime, timedelta

# Lista para armazenar tarefas
tarefas = []

def gerar_id_tarefa():
    """Gera um identificador único para cada tarefa."""
    return str(uuid.uuid4())

def validar_dados_tarefa(nome, data_vencimento):
    """Valida os dados obrigatórios da tarefa."""
    if not nome:
        return False, "O nome da tarefa é obrigatório."
    try:
        data_vencimento = datetime.strptime(data_vencimento, "%Y-%m-%d")
        if data_vencimento < datetime.now():
            return False, "A data de vencimento deve ser no futuro."
    except ValueError:
        return False, "A data deve estar no formato AAAA-MM-DD."
    return True, "Validação bem-sucedida."

def criar_tarefa():
    """Cria uma nova tarefa."""
    nome = input("Digite o nome da tarefa: ")
    data_vencimento = input("Digite a data de vencimento (AAAA-MM-DD): ")
    prioridade = input("Digite a prioridade (baixa, média, alta): ").lower()

    valida, mensagem = validar_dados_tarefa(nome, data_vencimento)
    if not valida:
        print(f"Erro: {mensagem}")
        return

    tarefa = {
        "id": gerar_id_tarefa(),
        "nome": nome,
        "data_vencimento": data_vencimento,
        "prioridade": prioridade,
        "notificado": False
    }
    tarefas.append(tarefa)
    print("Tarefa criada com sucesso!")

def listar_tarefas():
    """Lista todas as tarefas."""
    if not tarefas:
        print("Nenhuma tarefa cadastrada.")
        return

    print("\nTarefas cadastradas:")
    for tarefa in tarefas:
        print(f"ID: {tarefa['id']} | Nome: {tarefa['nome']} | Vencimento: {tarefa['data_vencimento']} | Prioridade: {tarefa['prioridade']}")

def notificar_tarefas():
    """Dispara notificações para tarefas que estão para vencer."""
    agora = datetime.now()
    for tarefa in tarefas:
        data_vencimento = datetime.strptime(tarefa["data_vencimento"], "%Y-%m-%d")
        if not tarefa["notificado"] and (data_vencimento - agora).days <= 1:
            print(f"[NOTIFICAÇÃO] A tarefa '{tarefa['nome']}' vence em breve (Data: {tarefa['data_vencimento']}).")
            tarefa["notificado"] = True

def reagendar_tarefas_atrasadas():
    """Reagenda automaticamente tarefas atrasadas para o próximo dia útil."""
    agora = datetime.now()
    for tarefa in tarefas:
        data_vencimento = datetime.strptime(tarefa["data_vencimento"], "%Y-%m-%d")
        if data_vencimento < agora:
            nova_data = agora + timedelta(days=1)
            tarefa["data_vencimento"] = nova_data.strftime("%Y-%m-%d")
            print(f"A tarefa '{tarefa['nome']}' foi reagendada para {tarefa['data_vencimento']}.")

def integrar_google_calendar():
    """Simula integração com o Google Calendar."""
    print("Integração com o Google Calendar em desenvolvimento...")

def menu_principal():
    """Exibe o menu principal do sistema."""
    while True:
        print("\n--- Gerenciador de Tarefas ---")
        print("1. Criar tarefa")
        print("2. Listar tarefas")
        print("3. Notificar tarefas")
        print("4. Reagendar tarefas atrasadas")
        print("5. Integrar com Google Calendar")
        print("6. Sair")
        opcao = input("Escolha uma opção: ")

        if opcao == "1":
            criar_tarefa()
        elif opcao == "2":
            listar_tarefas()
        elif opcao == "3":
            notificar_tarefas()
        elif opcao == "4":
            reagendar_tarefas_atrasadas()
        elif opcao == "5":
            integrar_google_calendar()
        elif opcao == "6":
            print("Saindo do sistema. Até logo!")
            break
        else:
            print("Opção inválida. Tente novamente.")

if __name__ == "__main__":
    menu_principal()
