package Gerencia;

import java.util.ArrayList;
import java.util.HashMap;
import java.util.Scanner;  // Adicionada a importação do Scanner

// --- Classe Usuário (abstrata) ---
abstract class Usuario {
    private String nome;
    private String email;
    private String senha;

    public Usuario(String nome, String email, String senha) {
        this.nome = nome;
        this.email = email;
        this.senha = senha;
    }

    public abstract boolean login(String email, String senha);
    public abstract void cadastrar();
}

// --- Classe Professor (herda de Usuario) ---
class Professor extends Usuario {
    private String matriculaSiape;
    private ArrayList<PlanoDeEnsino> planosDeEnsinoInseridos;

    public Professor(String nome, String matriculaSiape, String email, String senha) {
        super(nome, email, senha);
        this.matriculaSiape = matriculaSiape;
        this.planosDeEnsinoInseridos = new ArrayList<>();
    }

    @Override
    public boolean login(String email, String senha) {
        return this.email.equals(email) && this.senha.equals(senha);
    }

    @Override
    public void cadastrar() {
        // Cadastro do professor
    }

    public void criarPlanoDeEnsino(PlanoDeEnsino plano) {
        planosDeEnsinoInseridos.add(plano);
        Model.getInstancia().adicionarPlano(plano);
    }

    public void removerPlanoDeEnsino(PlanoDeEnsino plano) {
        if (planosDeEnsinoInseridos.contains(plano)) {
            planosDeEnsinoInseridos.remove(plano);
            Model.getInstancia().removerPlano(plano.getIdentificacao().getCodigoDisciplina());
        }
    }

    public void exibirPlanosDeEnsinoCadastrados() {
        for (PlanoDeEnsino plano : planosDeEnsinoInseridos) {
            System.out.println(plano);
        }
    }
}

// --- Classe PlanoDeEnsino ---
class PlanoDeEnsino {
    private Identificacao identificacao;
    private Objetivos objetivos;
    private Calendario calendario;
    private AvaliacaoSistema avaliacaoSistema;
    private boolean documentoCompleto;

    public PlanoDeEnsino(Identificacao identificacao, Objetivos objetivos, Calendario calendario, AvaliacaoSistema avaliacaoSistema) {
        this.identificacao = identificacao;
        this.objetivos = objetivos;
        this.calendario = calendario;
        this.avaliacaoSistema = avaliacaoSistema;
        this.documentoCompleto = false;
    }

    public void validarPlano() throws PlanoIncompletoException {
        if (!documentoCompleto) {
            throw new PlanoIncompletoException("Plano de ensino incompleto!");
        }
    }

    public Identificacao getIdentificacao() {
        return identificacao;
    }

    @Override
    public String toString() {
        return "Plano de Ensino: " + identificacao.getCodigoDisciplina() + " - " + objetivos.getObjetivoGeral();
    }
}

// --- Classes Auxiliares do PlanoDeEnsino ---
class Identificacao {
    private String codigoDisciplina;
    private String nomeDisciplina;

    public Identificacao(String codigoDisciplina, String nomeDisciplina) {
        this.codigoDisciplina = codigoDisciplina;
        this.nomeDisciplina = nomeDisciplina;
    }

    public String getCodigoDisciplina() {
        return codigoDisciplina;
    }
}

class Objetivos {
    private String objetivoGeral;
    private ArrayList<String> objetivosEspecificos;

    public Objetivos(String objetivoGeral) {
        this.objetivoGeral = objetivoGeral;
        this.objetivosEspecificos = new ArrayList<>();
    }

    public String getObjetivoGeral() {
        return objetivoGeral;
    }
}

class Calendario {
    private String periodo;
    private String cronograma;

    public Calendario(String periodo, String cronograma) {
        this.periodo = periodo;
        this.cronograma = cronograma;
    }
}

class AvaliacaoSistema {
    private String metodologia;
    private String tipoAvaliacao;

    public AvaliacaoSistema(String metodologia, String tipoAvaliacao) {
        this.metodologia = metodologia;
        this.tipoAvaliacao = tipoAvaliacao;
    }
}

// --- Exceções ---
class PlanoIncompletoException extends Exception {
    public PlanoIncompletoException(String message) {
        super(message);
    }
}

// --- Classe Model (Singleton) ---
class Model {
    private HashMap<String, PlanoDeEnsino> planosDeEnsino;
    private static Model instanciaUnica;

    private Model() {
        planosDeEnsino = new HashMap<>();
    }

    public static Model getInstancia() {
        if (instanciaUnica == null) {
            instanciaUnica = new Model();
        }
        return instanciaUnica;
    }

    public void adicionarPlano(PlanoDeEnsino plano) {
        planosDeEnsino.put(plano.getIdentificacao().getCodigoDisciplina(), plano);
    }

    public void removerPlano(String codigoDisciplina) {
        planosDeEnsino.remove(codigoDisciplina);
    }

    public PlanoDeEnsino getPlano(String codigoDisciplina) {
        return planosDeEnsino.get(codigoDisciplina);
    }
}

// --- Classe View (Console) ---
class ViewPlanoDeEnsino {
    public void exibirMensagem(String mensagem) {
        System.out.println(mensagem);
    }

    public void exibirPlanosDeEnsino(PlanoDeEnsino plano) {
        System.out.println(plano);
    }
}

// --- Main (Classe de Execução) ---
public class Main {
    public static void main(String[] args) {
        Scanner scanner = new Scanner(System.in);

        // Criando instâncias dos usuários e planos
        Professor professor = new Professor("Felipe", "12345", "felipe@univ.com", "senha123");
        Identificacao identificacao = new Identificacao("CS101", "Cálculo I");
        Objetivos objetivos = new Objetivos("Ensinar conceitos básicos de cálculo");
        Calendario calendario = new Calendario("2025", "Semana 1 a 10");
        AvaliacaoSistema avaliacao = new AvaliacaoSistema("Exames e provas práticas", "Provas");

        // Criando plano de ensino
        PlanoDeEnsino plano = new PlanoDeEnsino(identificacao, objetivos, calendario, avaliacao);

        // Adicionando plano ao sistema
        professor.criarPlanoDeEnsino(plano);

        // Exibindo planos cadastrados
        professor.exibirPlanosDeEnsinoCadastrados();

        scanner.close();
    }
}
