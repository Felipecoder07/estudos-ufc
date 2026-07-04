// ======================== IMPORTS ========================
import java.io.*;
import java.util.*;

// ======================== ENUMS ========================
enum Unidade {
    RUSSAS, FORTALEZA, SOBRAL
}

// ======================== INTERFACES E USUÁRIOS ========================
interface Usuario {
    String getNome();
    String getTipo();
}

class Professor implements Usuario {
    private String nome;
    public Professor(String nome) { this.nome = nome; }
    public String getNome() { return nome; }
    public String getTipo() { return "Professor"; }
}

class Aluno implements Usuario {
    private String nome;
    public Aluno(String nome) { this.nome = nome; }
    public String getNome() { return nome; }
    public String getTipo() { return "Aluno"; }
}

class Administrador implements Usuario {
    private String nome;
    public Administrador(String nome) { this.nome = nome; }
    public String getNome() { return nome; }
    public String getTipo() { return "Administrador"; }
}

// ======================== CLASSES DO SISTEMA ========================
class Identificacao implements Serializable {
    private Unidade unidade;
    private String curso, nomeDisciplina;

    public void setUnidade(Unidade unidade) { this.unidade = unidade; }
    public void setCurso(String curso) { this.curso = curso; }
    public void setNomeDisciplina(String nomeDisciplina) { this.nomeDisciplina = nomeDisciplina; }
    public String getNomeDisciplina() { return nomeDisciplina; }
    public String getCurso() { return curso; }
    public Unidade getUnidade() { return unidade; }
}

class Objetivos implements Serializable {
    private List<String> objetivosGerais = new ArrayList<>();
    private List<String> objetivosEspecificos = new ArrayList<>();

    public void addObjetivoGeral(String objetivo) {
        if (!objetivo.isBlank()) objetivosGerais.add(objetivo);
    }
    public void addObjetivoEspecifico(String objetivo) {
        if (!objetivo.isBlank()) objetivosEspecificos.add(objetivo);
    }
}

class PlanoDeEnsino implements Serializable {
    private Identificacao identificacao;
    private String justificativa;
    private String ementa;
    private Objetivos objetivos;
    private boolean documentoCompleto;

    public PlanoDeEnsino() {
        this.identificacao = new Identificacao();
        this.objetivos = new Objetivos();
        this.documentoCompleto = false;
    }

    public Identificacao getIdentificacao() { return identificacao; }
    public void setJustificativa(String justificativa) {
        if (justificativa.length() <= 2000) this.justificativa = justificativa;
    }
    public void setEmenta(String ementa) {
        if (ementa.length() <= 2000) this.ementa = ementa;
    }
    public Objetivos getObjetivos() { return objetivos; }
    public void setDocumentoCompleto(boolean completo) { this.documentoCompleto = completo; }
    public boolean isCompleto() { return documentoCompleto; }

    @Override
    public String toString() {
        return "\n[Plano de Ensino]\nDisciplina: " + identificacao.getNomeDisciplina() +
               "\nCurso: " + identificacao.getCurso() +
               "\nUnidade: " + identificacao.getUnidade() +
               "\nJustificativa: " + justificativa +
               "\nEmenta: " + ementa;
    }
}

class PlanoDeEnsinoModel {
    private Map<String, PlanoDeEnsino> planos = new HashMap<>();
    private final String FILE_PATH = "planos.ser";

    public PlanoDeEnsinoModel() {
        carregar();
    }

    public void salvarPlano(String codigo, PlanoDeEnsino plano) {
        planos.put(codigo, plano);
    }

    public PlanoDeEnsino buscarPlano(String codigo) {
        return planos.get(codigo);
    }

    public void excluirPlano(String codigo) {
        planos.remove(codigo);
    }

    public Map<String, PlanoDeEnsino> listarPlanos() {
        return planos;
    }

    public void salvar() {
        try (ObjectOutputStream out = new ObjectOutputStream(new FileOutputStream(FILE_PATH))) {
            out.writeObject(planos);
        } catch (IOException e) {
            System.out.println("Erro ao salvar os planos: " + e.getMessage());
        }
    }

    public void carregar() {
        try (ObjectInputStream in = new ObjectInputStream(new FileInputStream(FILE_PATH))) {
            Object obj = in.readObject();
            if (obj instanceof Map) {
                planos = (Map<String, PlanoDeEnsino>) obj;
            }
        } catch (Exception e) {
            planos = new HashMap<>();
        }
    }
}

// ======================== MAIN ========================
public class Main {
    public static void main(String[] args) {
        Scanner sc = new Scanner(System.in);
        System.out.println("=== LOGIN ===");
        System.out.print("Nome: ");
        String nome = sc.nextLine();

        System.out.println("Tipo de usuário: 1 - Professor, 2 - Aluno, 3 - Admin");
        int tipo = sc.nextInt(); sc.nextLine();

        Usuario usuario = switch (tipo) {
            case 1 -> new Professor(nome);
            case 2 -> new Aluno(nome);
            case 3 -> new Administrador(nome);
            default -> null;
        };

        if (usuario == null) {
            System.out.println("Tipo inválido. Encerrando.");
            return;
        }

        System.out.println("Bem-vindo(a), " + usuario.getNome() + " [" + usuario.getTipo() + "]");

        PlanoDeEnsinoModel model = new PlanoDeEnsinoModel();
        Scanner scanner = new Scanner(System.in);

        int opcao;
        do {
            System.out.println("\nMENU");
            System.out.println("1 - Listar Planos");
            if (!usuario.getTipo().equals("Aluno")) {
                System.out.println("2 - Criar Plano");
                System.out.println("3 - Editar Plano");
                System.out.println("4 - Excluir Plano");
            }
            System.out.println("0 - Sair");
            System.out.print("Opção: ");
            opcao = scanner.nextInt(); scanner.nextLine();

            switch (opcao) {
                case 1 -> model.listarPlanos().forEach((k,v) -> System.out.println(k + ": " + v));
                case 2 -> {
                    if (usuario.getTipo().equals("Aluno")) break;
                    PlanoDeEnsino novo = new PlanoDeEnsino();
                    System.out.print("Unidade (RUSSAS, FORTALEZA, SOBRAL): ");
                    novo.getIdentificacao().setUnidade(Unidade.valueOf(scanner.nextLine().toUpperCase()));
                    System.out.print("Curso: "); novo.getIdentificacao().setCurso(scanner.nextLine());
                    System.out.print("Nome da Disciplina: "); novo.getIdentificacao().setNomeDisciplina(scanner.nextLine());
                    System.out.print("Justificativa: "); novo.setJustificativa(scanner.nextLine());
                    System.out.print("Ementa: "); novo.setEmenta(scanner.nextLine());
                    System.out.println("Objetivos Gerais (fim para encerrar):");
                    while (true) {
                        String o = scanner.nextLine();
                        if (o.equalsIgnoreCase("fim")) break;
                        novo.getObjetivos().addObjetivoGeral(o);
                    }
                    System.out.println("Objetivos Específicos (fim para encerrar):");
                    while (true) {
                        String o = scanner.nextLine();
                        if (o.equalsIgnoreCase("fim")) break;
                        novo.getObjetivos().addObjetivoEspecifico(o);
                    }
                    novo.setDocumentoCompleto(true);
                    System.out.print("Código do plano: ");
                    String codigo = scanner.nextLine();
                    model.salvarPlano(codigo, novo);
                    System.out.println("Plano salvo!");
                }
                case 3 -> {
                    if (usuario.getTipo().equals("Aluno")) break;
                    System.out.print("Código do plano a editar: ");
                    String codigo = scanner.nextLine();
                    PlanoDeEnsino plano = model.buscarPlano(codigo);
                    if (plano == null) {
                        System.out.println("Não encontrado.");
                    } else {
                        System.out.print("Nova justificativa: ");
                        plano.setJustificativa(scanner.nextLine());
                        System.out.print("Nova ementa: ");
                        plano.setEmenta(scanner.nextLine());
                        System.out.println("Editado!");
                    }
                }
                case 4 -> {
                    if (usuario.getTipo().equals("Aluno")) break;
                    System.out.print("Código do plano a excluir: ");
                    String codigo = scanner.nextLine();
                    PlanoDeEnsino plano = model.buscarPlano(codigo);
                    if (plano == null) {
                        System.out.println("Não encontrado.");
                    } else {
                        System.out.println("Plano encontrado:\n" + plano);
                        System.out.print("Tem certeza que deseja excluir? (S/N): ");
                        String confirm = scanner.nextLine();
                        if (confirm.equalsIgnoreCase("S")) {
                            model.excluirPlano(codigo);
                            System.out.println("Plano excluído.");
                        } else {
                            System.out.println("Operação cancelada.");
                        }
                    }
                }
                case 0 -> {
                    System.out.println("Salvando planos...");
                    model.salvar();
                }
                default -> System.out.println("Opção inválida.");
            }
        } while (opcao != 0);
    }
}
