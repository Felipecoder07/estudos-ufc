const formulario = document.getElementById("formsContainer")
const campoTextoNome = document.querySelector("#campoTextoNome")
querySelector("#campoTextoEmail")
querySelector("#campoTextoSenha")



formulario.addEventListener("submit", (evento)=> {
    evento.preventDefault()
    const ValorInput = {
        nome:campoTextoNome.value,nome:campoTextoEmail.value, nome:campoTextoSenha.value
    }
    fetch("http://127.0.0.1:5500/index.html"),{
        method:"POST",
        Headers:{"Content-Type"}
    }

    console.log(campoTextoNome.value, campoTextoEmail.value, campoTextoSenha.value)
})