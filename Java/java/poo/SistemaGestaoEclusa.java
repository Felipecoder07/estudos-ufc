import java.util.ArrayList;
import java.util.HashMap;
import java.util.List;
import java.util.Map;
import java.util.Scanner;


// MODELO (Model)


class Eclusa {
    private String tamanho;
    private double capacidadeMaxima; // Capacidade máxima em m³
    private double capacidadeMinima; // Capacidade mínima em m³
    private double vazao; // Vazão em m³/min
    private String status;
    private double porcentagemOperacao;
    private int tempoOperacao;
    private Comporta comportaJusante;
    private Comporta comportaMontante;
    private SensorNivelAgua sensor;
    private AlarmeSeguranca alarme;
    private RegistroEventos registro;
    private boolean nivelAlto;
    private double comprimento;
    private double largura;
    private double tempoDecorrido; // Tempo decorrido em minutos


    public Eclusa(String tamanho, double capacidadeMaxima, double capacidadeMinima, double vazao, int tempoOperacao, double comprimento, double largura) {
        this.tamanho = tamanho;
        this.capacidadeMaxima = capacidadeMaxima;
        this.capacidadeMinima = capacidadeMinima;
        this.vazao = vazao;
        this.tempoOperacao = tempoOperacao;
        this.status = "Parada";
        this.porcentagemOperacao = 0.0;
        this.comportaJusante = new Comporta("Jusante");
        this.comportaMontante = new Comporta("Montante");
        this.sensor = new SensorNivelAgua();
        this.alarme = new AlarmeSeguranca();
        this.registro = new RegistroEventos();
        this.nivelAlto = false;
        this.comprimento = comprimento;
        this.largura = largura;
        this.tempoDecorrido = 0;
    }


    // Método para calcular o tempo de enchimento
    public double calcularTempoEnchimento() {
        double volumeEnchimento = capacidadeMaxima - capacidadeMinima;
        return volumeEnchimento / vazao;
    }


    // Método para calcular o tempo de esvaziamento
    public double calcularTempoEsvaziamento() {
        double volumeEsvaziamento = capacidadeMaxima - capacidadeMinima;
        return volumeEsvaziamento / vazao;
    }


    // Método para atualizar a porcentagem de progresso
    public void atualizarProgresso(int progresso) {
        this.porcentagemOperacao = progresso;
        System.out.println(">>> Progresso: " + progresso + "%");
    }


    // Método para exibir o tempo de operação
    public void exibirTempoOperacao(String operacao) {
        double tempo;
        if (operacao.equalsIgnoreCase("encher")) {
            tempo = calcularTempoEnchimento();
            System.out.println(">>> Tempo estimado para encher a eclusa: " + tempo + " minutos.");
        } else if (operacao.equalsIgnoreCase("esvaziar")) {
            tempo = calcularTempoEsvaziamento();
            System.out.println(">>> Tempo estimado para esvaziar a eclusa: " + tempo + " minutos.");
        } else {
            System.out.println("!!! Operação inválida.");
        }
    }


    public void iniciarOperacao() {
        this.status = "Em operação";
        this.porcentagemOperacao = 100.0;
        System.out.println(">>> Eclusa iniciando operação...");
        registro.registrarEvento("Eclusa iniciada.");
    }


    public void operarEclusa(List<Embarcacao> embarcacoes, FilaDeEsperaController filaController) {
        // Verifica se a eclusa está em operação
        if (!this.status.equalsIgnoreCase("Em operação")) {
            System.out.println("!!! A eclusa não está em operação. Operação cancelada.");
            registro.registrarEvento("Tentativa de operação com eclusa parada.");


            // Devolve todas as embarcações para a fila de espera
            for (Embarcacao embarcacao : embarcacoes) {
                filaController.adicionarEmbarcacao(embarcacao);
            }
            return;
        }


        if (embarcacoes.isEmpty()) {
            System.out.println(">>> Nenhuma embarcação para processar.");
            return;
        }


        // Verifica se todas as embarcações têm o mesmo sentido
        String sentidoPrimeiraEmbarcacao = embarcacoes.get(0).getSentido();
        for (int i = 1; i < embarcacoes.size(); i++) {
            if (!embarcacoes.get(i).getSentido().equalsIgnoreCase(sentidoPrimeiraEmbarcacao)) {
                // Se houver embarcações com sentidos diferentes, processa apenas a primeira
                System.out.println(">>> Embarcações com sentidos diferentes detectadas. Processando apenas a primeira embarcação.");
                registro.registrarEvento("Embarcações com sentidos diferentes detectadas. Processando apenas a primeira embarcação.");


                // Devolve as embarcações restantes para a fila de espera
                for (int j = 1; j < embarcacoes.size(); j++) {
                    filaController.adicionarEmbarcacao(embarcacoes.get(j));
                }


                // Processa apenas a primeira embarcação
                processarEmbarcacao(embarcacoes.get(0), filaController);
                return;
            }
        }


        // Se todas as embarcações têm o mesmo sentido, processa todas
        processarEmbarcacoes(embarcacoes, filaController);
    }


    private void processarEmbarcacao(Embarcacao embarcacao, FilaDeEsperaController filaController) {
        List<Embarcacao> embarcacaoUnica = new ArrayList<>();
        embarcacaoUnica.add(embarcacao);
        processarEmbarcacoes(embarcacaoUnica, filaController);
    }


    private void processarEmbarcacoes(List<Embarcacao> embarcacoes, FilaDeEsperaController filaController) {
        // Verifica se todas as embarcações pagaram
        for (Embarcacao embarcacao : embarcacoes) {
            if (!embarcacao.isPago()) {
                System.out.println("!!! Embarcação " + embarcacao.getCodigoIdentificacao() + " não efetuou o pagamento. Operação cancelada.");
                registro.registrarEvento("Pagamento não efetuado para embarcação " + embarcacao.getCodigoIdentificacao());


                // Devolve todas as embarcações para a fila de espera
                for (Embarcacao e : embarcacoes) {
                    filaController.adicionarEmbarcacao(e);
                }
                System.out.println(">>> Todas as embarcações devolvidas à fila de espera.");
                return;
            }
        }


        // Verifica se o nível da água está adequado para o sentido das embarcações
        String sentido = embarcacoes.get(0).getSentido();
        if (!sensor.verificarNivelAdequado(sentido, nivelAlto)) {
            ajustarNivelAgua(sentido);
        }


        // Realiza a operação da eclusa com base no sentido das embarcações
        if (sentido.equalsIgnoreCase("ascendente")) {
            operarSentidoAscendente(embarcacoes);
        } else if (sentido.equalsIgnoreCase("descendente")) {
            operarSentidoDescendente(embarcacoes);
        } else {
            System.out.println("!!! Sentido inválido. Operação cancelada.");
            registro.registrarEvento("Sentido inválido para embarcações.");
            return;
        }
    }


    private void ajustarNivelAgua(String sentido) {
        if (sentido.equalsIgnoreCase("ascendente")) {
            // Para o sentido ascendente, a eclusa deve estar vazia (nível baixo)
            System.out.println(">>> Ajustando nível da água: Esvaziando a eclusa.");
            nivelAlto = false;
            registro.registrarEvento("Eclusa esvaziando para nível baixo.");
        } else if (sentido.equalsIgnoreCase("descendente")) {
            // Para o sentido descendente, a eclusa deve estar cheia (nível alto)
            System.out.println(">>> Ajustando nível da água: Enchendo a eclusa.");
            nivelAlto = true;
            registro.registrarEvento("Eclusa enchendo para nível alto.");
        }
    }


    private void operarSentidoAscendente(List<Embarcacao> embarcacoes) {
        System.out.println(">>> Iniciando operação para embarcações (sentido ascendente).");
        comportaJusante.fechar();
        registro.registrarEvento("Comporta jusante fechada.");


        double tempoTotal = 4.0; // 4 segundos
        System.out.println(">>> Tempo estimado para encher a eclusa: " + tempoTotal + " segundos.");


        tempoDecorrido = 0;
        while (tempoDecorrido < tempoTotal) {
            try {
                Thread.sleep(100); // Simula o tempo de operação
                tempoDecorrido += 0.1;
                int progresso = (int) ((tempoDecorrido / tempoTotal) * 100);
                atualizarProgresso(progresso); // Atualiza o progresso
            } catch (InterruptedException e) {
                System.out.println("!!! Operação interrompida.");
                return;
            }
        }


        System.out.println(">>> Eclusa cheia. Elevando as embarcações.");
        nivelAlto = true;
        registro.registrarEvento("Eclusa enchendo para nível alto.");


        comportaMontante.abrir();
        registro.registrarEvento("Comporta montante aberta. Embarcações liberadas.");


        // Reinicia a barra de progresso
        atualizarProgresso(0);
    }


    private void operarSentidoDescendente(List<Embarcacao> embarcacoes) {
        System.out.println(">>> Iniciando operação para embarcações (sentido descendente).");
        comportaMontante.fechar();
        registro.registrarEvento("Comporta montante fechada.");


        double tempoTotal = 4.0; // 4 segundos
        System.out.println(">>> Tempo estimado para esvaziar a eclusa: " + tempoTotal + " segundos.");


        tempoDecorrido = 0;
        while (tempoDecorrido < tempoTotal) {
            try {
                Thread.sleep(100); // Simula o tempo de operação
                tempoDecorrido += 0.1;
                int progresso = (int) ((tempoDecorrido / tempoTotal) * 100);
                atualizarProgresso(progresso); // Atualiza o progresso
            } catch (InterruptedException e) {
                System.out.println("!!! Operação interrompida.");
                return;
            }
        }


        System.out.println(">>> Eclusa vazia. Baixando as embarcações.");
        nivelAlto = false;
        registro.registrarEvento("Eclusa esvaziando para nível baixo.");


        comportaJusante.abrir();
        registro.registrarEvento("Comporta jusante aberta. Embarcações liberadas.");


        // Reinicia a barra de progresso
        atualizarProgresso(0);
    }


    public boolean podeAcomodarEmbarcacoes(List<Embarcacao> embarcacoes) {
        double somaComprimentos = 0;
        double larguraMaxima = 0;


        for (Embarcacao embarcacao : embarcacoes) {
            // Soma os comprimentos das embarcações
            somaComprimentos += embarcacao.getComprimento();
            // Verifica a largura máxima entre as embarcações
            if (embarcacao.getLargura() > larguraMaxima) {
                larguraMaxima = embarcacao.getLargura();
            }
        }


        // Verifica se as embarcações cabem na eclusa
        return somaComprimentos <= this.comprimento && larguraMaxima <= this.largura;
    }




    private void realizarManutencaoAgua() {
        System.out.println(">>> Realizando manutenção de água da eclusa...");
        registro.registrarEvento("Manutenção de água realizada.");
    }


    public String getStatus() {
        return status;
    }


    public double getPorcentagemOperacao() {
        return porcentagemOperacao;
    }


    public int getTempoOperacao() {
        return tempoOperacao;
    }


    public String exibirEventos() {
        StringBuilder eventosStr = new StringBuilder();
        eventosStr.append("\n========== Registro de Eventos ==========\n");
        for (String evento : registro.getEventos()) {
            eventosStr.append(evento).append("\n");
        }
        eventosStr.append("===========================================\n");
        return eventosStr.toString();
    }
}


class Comporta {
    private String localizacao;
    private String estado; // "aberta" ou "fechada"


    public Comporta(String localizacao) {
        this.localizacao = localizacao;
        this.estado = "fechada";
    }


    public void abrir() {
        estado = "aberta";
        System.out.println(">>> Comporta " + localizacao + " aberta.");
    }


    public void fechar() {
        estado = "fechada";
        System.out.println(">>> Comporta " + localizacao + " fechada.");
    }


    public String getEstado() {
        return estado;
    }
}


class SensorNivelAgua {
    public boolean verificarNivelAdequado(String sentido, boolean nivelAlto) {
        boolean nivelAdequado;
        if (sentido.equalsIgnoreCase("ascendente")) {
            // Para o sentido ascendente, a eclusa deve estar vazia (nível baixo) ao entrar
            nivelAdequado = !nivelAlto;
        } else if (sentido.equalsIgnoreCase("descendente")) {
            // Para o sentido descendente, a eclusa deve estar cheia (nível alto) ao entrar
            nivelAdequado = nivelAlto;
        } else {
            // Sentido inválido
            nivelAdequado = false;
        }
        System.out.println(">>> Sensor de nível: " + (nivelAdequado ? "Nível adequado para sentido " + sentido : "Nível inadequado para sentido " + sentido));
        return nivelAdequado;
    }
}


class AlarmeSeguranca {
    public void ativarAlarme() {
        System.out.println("!!! Alarme de segurança ativado! Nível de água inadequado.");
    }
}


class RegistroEventos {
    private List<String> eventos = new ArrayList<>();


    public List<String> getEventos() {
        return eventos;
    }


    public void registrarEvento(String evento) {
        eventos.add(evento);
        System.out.println(">>> Evento registrado: " + evento);
    }


    public void exibirEventos() {
        System.out.println("\n========== Registro de Eventos ==========");
        for (String e : eventos) {
            System.out.println(e);
        }
        System.out.println("===========================================");
    }
}


abstract class Embarcacao {
    protected String codigoIdentificacao;
    protected String capitao;
    protected String portoOrigem;
    protected String portoDestino;
    protected String pais;
    protected String sentido;
    protected boolean pago;


    public Embarcacao(String codigoIdentificacao, String capitao, String portoOrigem, String portoDestino, String pais, String sentido) {
        this.codigoIdentificacao = codigoIdentificacao;
        this.capitao = capitao;
        this.portoOrigem = portoOrigem;
        this.portoDestino = portoDestino;
        this.pais = pais;
        this.sentido = sentido;
        this.pago = false;
    }


    public abstract double calcularTaxa();


    public String getCodigoIdentificacao() {
        return codigoIdentificacao;
    }


    public boolean isPago() {
        return pago;
    }


    public void setPago(boolean pago) {
        this.pago = pago;
    }


    public String getCapitao() {
        return capitao;
    }


    public String getPortoOrigem() {
        return portoOrigem;
    }


    public String getPortoDestino() {
        return portoDestino;
    }


    public String getPais() {
        return pais;
    }


    public String getSentido() {
        return sentido;
    }


    // Adicionando métodos para comprimento e largura
    public abstract double getComprimento();
    public abstract double getLargura();
}


class NavioCarga extends Embarcacao {
    private double tonelagem;
    private double comprimento;
    private double largura;


    public NavioCarga(String codigo, String capitao, String origem, String destino, String pais, String sentido, double tonelagem, double comprimento, double largura) {
        super(codigo, capitao, origem, destino, pais, sentido);
        this.tonelagem = tonelagem;
        this.comprimento = comprimento;
        this.largura = largura;
    }


    @Override
    public double calcularTaxa() {
        return 500 + (tonelagem * 2);
    }


    @Override
    public double getComprimento() {
        return comprimento;
    }


    @Override
    public double getLargura() {
        return largura;
    }
}


class NavioPassageiros extends Embarcacao {
    private int numeroPassageiros;
    private double comprimento;
    private double largura;


    public NavioPassageiros(String codigo, String capitao, String origem, String destino, String pais, String sentido, int numeroPassageiros, double comprimento, double largura) {
        super(codigo, capitao, origem, destino, pais, sentido);
        this.numeroPassageiros = numeroPassageiros;
        this.comprimento = comprimento;
        this.largura = largura;
    }


    @Override
    public double calcularTaxa() {
        return 1000 + (numeroPassageiros * 5);
    }


    @Override
    public double getComprimento() {
        return comprimento;
    }


    @Override
    public double getLargura() {
        return largura;
    }
}


class Iate extends Embarcacao {
    private double comprimento;
    private double largura;


    public Iate(String codigo, String capitao, String origem, String destino, String pais, String sentido, double comprimento, double largura) {
        super(codigo, capitao, origem, destino, pais, sentido);
        this.comprimento = comprimento;
        this.largura = largura;
    }


    @Override
    public double calcularTaxa() {
        return 1500 + (comprimento * 10);
    }


    @Override
    public double getComprimento() {
        return comprimento;
    }


    @Override
    public double getLargura() {
        return largura;
    }
}


class FilaDeEspera {
    private List<Embarcacao> listaEmbarcacoes = new ArrayList<>();


    public double calcularTempoTotalAtendimento(Eclusa eclusa) {
        double tempoTotal = 0;


        for (Embarcacao embarcacao : listaEmbarcacoes) {
            // Tempo de operação da eclusa (encher ou esvaziar)
            double tempoOperacao;
            if (embarcacao.getSentido().equalsIgnoreCase("ascendente")) {
                tempoOperacao = eclusa.calcularTempoEnchimento();
            } else if (embarcacao.getSentido().equalsIgnoreCase("descendente")) {
                tempoOperacao = eclusa.calcularTempoEsvaziamento();
            } else {
                tempoOperacao = 0; // Sentido inválido
            }


            // Adiciona tempo adicional para abertura/fechamento das comportas e manobras
            tempoOperacao += 5; // 5 minutos adicionais por operação


            // Acumula o tempo total
            tempoTotal += tempoOperacao;
        }


        return tempoTotal;
    }


    public void adicionarEmbarcacao(Embarcacao embarcacao) {
        listaEmbarcacoes.add(embarcacao);
    }


    public void removerEmbarcacao(Embarcacao embarcacao) {
        listaEmbarcacoes.remove(embarcacao);
    }


    public double calcularPrevisaoAtendimento() {
        return listaEmbarcacoes.size() * 10.0;
    }


    public Embarcacao proximaEmbarcacao() {
        if (!listaEmbarcacoes.isEmpty()) {
            return listaEmbarcacoes.remove(0);
        }
        return null;
    }


    public Embarcacao buscarEmbarcacao(String codigo) {
        for (Embarcacao embarcacao : listaEmbarcacoes) {
            if (embarcacao.getCodigoIdentificacao().equals(codigo)) {
                return embarcacao;
            }
        }
        return null;
    }


    public List<Embarcacao> getListaEmbarcacoes() {
        return listaEmbarcacoes;
    }
}


class Pagamento {
    private double totalApuradoDia;
    private double totalApuradoMes;
    private double totalApuradoAno;
    private Map<String, Double> paymentRecords = new HashMap<>();


    public boolean registrarPagamento(String codigo, double valor, double taxa) {
        if (valor < taxa) {
            System.out.println("!!! Pagamento insuficiente. Faltam: " + (taxa - valor));
            return false;
        }
        double troco = valor - taxa;
        if (troco > 0) {
            System.out.println(">>> Pagamento registrado. Troco: " + troco);
        } else {
            System.out.println(">>> Pagamento registrado sem troco.");
        }
        totalApuradoDia += taxa;
        totalApuradoMes += taxa;
        totalApuradoAno += taxa;
        paymentRecords.put(codigo, taxa);
        return true;
    }


    public void exibirTotais() {
        System.out.println("========== Totais de Pagamento ==========");
        System.out.println("Dia: " + totalApuradoDia);
        System.out.println("Mês: " + totalApuradoMes);
        System.out.println("Ano: " + totalApuradoAno);
        System.out.println("=========================================");
    }
}


// CONTROLADOR (Controller)


class EclusaController {
    private Eclusa eclusa;


    public EclusaController(Eclusa eclusa) {
        this.eclusa = eclusa;
    }


    public Eclusa getEclusa() {
        return eclusa;
    }


    public void iniciarOperacao() {
        eclusa.iniciarOperacao();
    }


    public void operarEclusa(List<Embarcacao> embarcacoes, FilaDeEsperaController filaController) {
        eclusa.operarEclusa(embarcacoes, filaController);
    }


    public String getStatus() {
        return eclusa.getStatus();
    }


    public String exibirEventos() {
        return eclusa.exibirEventos();
    }
}


class PagamentoController {
    private Pagamento pagamento;


    public PagamentoController(Pagamento pagamento) {
        this.pagamento = pagamento;
    }


    public boolean registrarPagamento(Embarcacao embarcacao, double valor) {
        double taxa = embarcacao.calcularTaxa();
        boolean sucesso = pagamento.registrarPagamento(embarcacao.getCodigoIdentificacao(), valor, taxa);
        if (sucesso) {
            embarcacao.setPago(true);
        }
        return sucesso;
    }


    public void exibirTotais() {
        pagamento.exibirTotais();
    }
}


class FilaDeEsperaController {
    private FilaDeEspera filaDeEspera;


    public FilaDeEsperaController(FilaDeEspera filaDeEspera) {
        this.filaDeEspera = filaDeEspera;
    }


    // Método para calcular o tempo total de atendimento
    public double calcularTempoTotalAtendimento(Eclusa eclusa) {
        return filaDeEspera.calcularTempoTotalAtendimento(eclusa);
    }


    public void adicionarEmbarcacao(Embarcacao embarcacao) {
        filaDeEspera.adicionarEmbarcacao(embarcacao);
    }


    public void removerEmbarcacao(Embarcacao embarcacao) {
        filaDeEspera.removerEmbarcacao(embarcacao);
    }


    public Embarcacao obterProximaEmbarcacao() {
        return filaDeEspera.proximaEmbarcacao();
    }


    public double getPrevisaoAtendimento() {
        return filaDeEspera.calcularPrevisaoAtendimento();
    }


    public Embarcacao buscarEmbarcacao(String codigo) {
        return filaDeEspera.buscarEmbarcacao(codigo);
    }


    public List<Embarcacao> getListaEmbarcacoes() {
        return filaDeEspera.getListaEmbarcacoes();
    }
}


// VISÃO (View)


class InterfaceGrafica {
    private Scanner scanner = new Scanner(System.in);


    public void menu(EclusaController eclusaController, FilaDeEsperaController filaController, PagamentoController pagamentoController) {
        while (true) {
            System.out.println("\n========================================");
            System.out.println("       SISTEMA DE GESTÃO DA ECLUSA       ");
            System.out.println("========================================");
            System.out.println("1. Iniciar Operação da Eclusa");
            System.out.println("2. Adicionar Embarcação à Fila");
            System.out.println("3. Registrar Pagamento de Embarcação");
            System.out.println("4. Exibir Status da Eclusa");
            System.out.println("5. Exibir Previsão de Atendimento");
            System.out.println("6. Exibir Totais de Pagamento");
            System.out.println("7. Processar próxima(s) embarcação(ões) na fila (Operar Eclusa)");
            System.out.println("8. Exibir Registro de Eventos");
            System.out.println("9. Exibir Lista de Embarcações na Fila");
            System.out.println("10. Sair");
            System.out.println("========================================");
            System.out.print("Opção: ");
            int opcao = scanner.nextInt();
            scanner.nextLine();


            switch (opcao) {
                case 1:
                    eclusaController.iniciarOperacao();
                    break;
                case 2:
                    System.out.println("Escolha o tipo de embarcação:");
                    System.out.println("1. Navio de Carga");
                    System.out.println("2. Navio de Passageiros");
                    System.out.println("3. Iate");
                    int tipo = scanner.nextInt();
                    scanner.nextLine();
                    System.out.print("Código da embarcação: ");
                    String codigo = scanner.nextLine();
                    System.out.print("Nome do Capitão: ");
                    String capitao = scanner.nextLine();
                    System.out.print("Porto de Origem: ");
                    String portoOrigem = scanner.nextLine();
                    System.out.print("Porto de Destino: ");
                    String portoDestino = scanner.nextLine();
                    System.out.print("País: ");
                    String pais = scanner.nextLine();
                    System.out.print("Sentido (ascendente/descendente): ");
                    String sentido = scanner.nextLine();


                    Embarcacao embarcacao = null;
                    if (tipo == 1) {
                        System.out.print("Tonelagem do Navio de Carga: ");
                        double tonelagem = scanner.nextDouble();
                        System.out.print("Comprimento do Navio de Carga: ");
                        double comprimento = scanner.nextDouble();
                        System.out.print("Largura do Navio de Carga: ");
                        double largura = scanner.nextDouble();
                        embarcacao = new NavioCarga(codigo, capitao, portoOrigem, portoDestino, pais, sentido, tonelagem, comprimento, largura);
                    } else if (tipo == 2) {
                        System.out.print("Número de Passageiros: ");
                        int passageiros = scanner.nextInt();
                        System.out.print("Comprimento do Navio de Passageiros: ");
                        double comprimento = scanner.nextDouble();
                        System.out.print("Largura do Navio de Passageiros: ");
                        double largura = scanner.nextDouble();
                        embarcacao = new NavioPassageiros(codigo, capitao, portoOrigem, portoDestino, pais, sentido, passageiros, comprimento, largura);
                    } else if (tipo == 3) {
                        System.out.print("Comprimento do Iate: ");
                        double comprimento = scanner.nextDouble();
                        System.out.print("Largura do Iate: ");
                        double largura = scanner.nextDouble();
                        embarcacao = new Iate(codigo, capitao, portoOrigem, portoDestino, pais, sentido, comprimento, largura);
                    }


                    if (embarcacao != null) {
                        filaController.adicionarEmbarcacao(embarcacao);
                        System.out.println(">>> Embarcação adicionada à fila!");
                    } else {
                        System.out.println(">>> Tipo de embarcação inválido!");
                    }
                    break;
                case 3:
                    System.out.print("Código da embarcação para pagamento: ");
                    String codPagamento = scanner.nextLine();
                    Embarcacao barcoParaPagar = filaController.buscarEmbarcacao(codPagamento);
                    if (barcoParaPagar == null) {
                        System.out.println(">>> Embarcação não encontrada na fila ou já processada.");
                    } else {
                        System.out.println("Taxa a pagar: " + barcoParaPagar.calcularTaxa());
                        System.out.print("Valor do pagamento: ");
                        double valor = scanner.nextDouble();
                        scanner.nextLine();
                        boolean sucesso = pagamentoController.registrarPagamento(barcoParaPagar, valor);
                        if (sucesso) {
                            System.out.println(">>> Pagamento efetuado para a embarcação " + codPagamento);
                        }
                    }
                    break;
                case 4:
                    System.out.println(">>> Status da Eclusa: " + eclusaController.getStatus());
                    break;
                case 5:
                    double tempoTotal = filaController.calcularTempoTotalAtendimento(eclusaController.getEclusa());
                    System.out.println(">>> Previsão de Atendimento: " + tempoTotal + " minutos para todas as embarcações na fila.");
                    break;
                case 6:
                    pagamentoController.exibirTotais();
                    break;
                case 7:
                    List<Embarcacao> embarcacoesParaProcessar = new ArrayList<>();
                    Embarcacao prox = filaController.obterProximaEmbarcacao();
                    while (prox != null) {
                        // Tenta adicionar a embarcação à lista de processamento
                        embarcacoesParaProcessar.add(prox);


                        // Verifica se as embarcações cabem na eclusa (em série)
                        if (!eclusaController.getEclusa().podeAcomodarEmbarcacoes(embarcacoesParaProcessar)) {
                            // Remove a última embarcação adicionada, pois não cabe
                            embarcacoesParaProcessar.remove(embarcacoesParaProcessar.size() - 1);
                            System.out.println(">>> Embarcação " + prox.getCodigoIdentificacao() + " não cabe na eclusa. Devolvida à fila.");
                            filaController.adicionarEmbarcacao(prox); // Devolve a embarcação à fila
                            break;
                        }
                        prox = filaController.obterProximaEmbarcacao();
                    }


                    if (!embarcacoesParaProcessar.isEmpty()) {
                        eclusaController.operarEclusa(embarcacoesParaProcessar, filaController);
                    } else {
                        System.out.println(">>> Nenhuma embarcação na fila ou não há espaço na eclusa!");
                    }
                    break;
                case 8:
                    eclusaController.exibirEventos();
                    break;
                case 9:
                    List<Embarcacao> embarcacoesNaFila = filaController.getListaEmbarcacoes();
                    if (embarcacoesNaFila.isEmpty()) {
                        System.out.println(">>> Nenhuma embarcação na fila de espera.");
                    } else {
                        System.out.println("\n========== Lista de Embarcações na Fila ==========");
                        // Calcula o tempo total de atendimento para todas as embarcações na fila
                        double tempoTotalFila = filaController.calcularTempoTotalAtendimento(eclusaController.getEclusa()); // Renomeado para tempoTotalFila


                        for (Embarcacao embarcacaoNaFila : embarcacoesNaFila) {
                            System.out.println("Código: " + embarcacaoNaFila.getCodigoIdentificacao());
                            System.out.println("Capitão: " + embarcacaoNaFila.getCapitao());
                            System.out.println("Porto de Origem: " + embarcacaoNaFila.getPortoOrigem());
                            System.out.println("Porto de Destino: " + embarcacaoNaFila.getPortoDestino());
                            System.out.println("País: " + embarcacaoNaFila.getPais());
                            System.out.println("Sentido: " + embarcacaoNaFila.getSentido());
                            System.out.println("Pagamento: " + (embarcacaoNaFila.isPago() ? "Pago" : "Pendente"));
                            System.out.println("Tempo estimado para atendimento: " + tempoTotalFila + " minutos"); // Usando tempoTotalFila
                            System.out.println("---------------------------------------------");
                        }
                        System.out.println("=================================================");
                    }
                    break;
                case 10:
                    System.out.println(">>> Encerrando sistema...");
                    return;
                default:
                    System.out.println(">>> Opção inválida!");
            }
        }
    }
}


//MAIN


public class SistemaGestaoEclusa {
    public static void main(String[] args) {
        Eclusa eclusa = new Eclusa("Grande", 5000, 1000, 100, 10, 150, 20); // Comprimento: 150m, Largura: 20m
        FilaDeEspera filaDeEspera = new FilaDeEspera();
        Pagamento pagamento = new Pagamento();


        EclusaController eclusaController = new EclusaController(eclusa);
        FilaDeEsperaController filaController = new FilaDeEsperaController(filaDeEspera);
        PagamentoController pagamentoController = new PagamentoController(pagamento);


        InterfaceGrafica interfaceGrafica = new InterfaceGrafica();
        interfaceGrafica.menu(eclusaController, filaController, pagamentoController);
    }
}





