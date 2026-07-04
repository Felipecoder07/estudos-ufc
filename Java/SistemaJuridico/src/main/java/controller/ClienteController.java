package controller;

import dao.ClienteDAO;
import javafx.fxml.FXML;
import javafx.scene.control.TextField;
import model.Cliente;

public class ClienteController {

    @FXML
    private TextField nomeField;
    @FXML
    private TextField cpfField;
    @FXML
    private TextField emailField;
    @FXML
    private TextField telefoneField;

    @FXML
    private void salvarCliente() {
        String nome = nomeField.getText();
        String cpf = cpfField.getText();
        String email = emailField.getText();
        String telefone = telefoneField.getText();

        if (!nome.isEmpty() && !cpf.isEmpty() && !email.isEmpty() && !telefone.isEmpty()) {
            Cliente cliente = new Cliente(nome, cpf, email, telefone);
            ClienteDAO.salvarCliente(cliente);

            nomeField.clear();
            cpfField.clear();
            emailField.clear();
            telefoneField.clear();
        }
    }
}
