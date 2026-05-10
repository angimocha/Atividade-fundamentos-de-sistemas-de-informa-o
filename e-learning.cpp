#include <iostream>
#include <string>

using namespace std;

struct Aluno{
    string nome;
    string cpf;
    int idade;
    string senha;

    bool matriculado[3] = {false, false, false};

    float notas[3] = {0, 0, 0};
};

Aluno alunos[100];

int totalAlunos = 0;

bool logado = false;
int alunoLogado = -1;

string cursos[3] = {
    "Programacao em C++",
    "Banco de Dados",
    "Redes de Computadores"
};

void Cadastro(){
    cout << endl;
    cout << "===== CADASTRO DE ALUNO =====" << endl;

    cout << "Nome: ";
    cin.ignore();
    getline(cin, alunos[totalAlunos].nome);

    cout << "CPF: ";
    cin >> alunos[totalAlunos].cpf;

    cout << "Idade: ";
    cin >> alunos[totalAlunos].idade;

    cout << "Senha: ";
    cin >> alunos[totalAlunos].senha;

    totalAlunos++;

    cout << endl;
    cout << "Cadastro realizado com sucesso!" << endl;
}

void Login(){

    string cpf;
    string senha;

    cout << endl;
    cout << "===== LOGIN =====" << endl;

    cout << "CPF: ";
    cin >> cpf;

    cout << "Senha: ";
    cin >> senha;

    for(int i = 0; i < totalAlunos; i++){

        if(alunos[i].cpf == cpf && alunos[i].senha == senha){

            logado = true;
            alunoLogado = i;

            cout << endl;
            cout << "Login realizado com sucesso!" << endl;
            cout << "Bem-vindo(a), " << alunos[i].nome << endl;

            return;
        }
    }

    cout << endl;
    cout << "CPF ou senha incorretos!" << endl;
}

void ListarCursos(){

    cout << endl;
    cout << "===== CURSOS DISPONIVEIS =====" << endl;

    for(int i = 0; i < 3; i++){
        cout << i + 1 << " - " << cursos[i] << endl;
    }
}

void MatricularCurso(){

    if(!logado){
        cout << endl;
        cout << "Voce precisa estar logado!" << endl;
        return;
    }

    int escolha;

    ListarCursos();

    cout << endl;
    cout << "Escolha o curso: ";
    cin >> escolha;

    escolha--;

    if(escolha >= 0 && escolha < 3){

        if(alunos[alunoLogado].matriculado[escolha]){
            cout << endl;
            cout << "Voce ja esta matriculado nesse curso!" << endl;
        }
        else{
            alunos[alunoLogado].matriculado[escolha] = true;

            cout << endl;
            cout << "Matricula realizada com sucesso!" << endl;
        }
    }
    else{
        cout << endl;
        cout << "Curso invalido!" << endl;
    }
}

void RealizarAtividade(){

    if(!logado){
        cout << endl;
        cout << "Voce precisa estar logado!" << endl;
        return;
    }

    int curso;

    cout << endl;
    cout << "===== REALIZAR ATIVIDADE =====" << endl;

    for(int i = 0; i < 3; i++){

        if(alunos[alunoLogado].matriculado[i]){
            cout << i + 1 << " - " << cursos[i] << endl;
        }
    }

    cout << endl;
    cout << "Escolha o curso: ";
    cin >> curso;

    curso--;

    if(curso >= 0 && curso < 3 && alunos[alunoLogado].matriculado[curso]){

        int resposta;

        cout << endl;
        cout << "Pergunta:" << endl;
        cout << "Qual protocolo e utilizado para navegacao web?" << endl;
        cout << "1 - HTTP" << endl;
        cout << "2 - FTP" << endl;
        cout << "3 - SMTP" << endl;

        cout << "Resposta: ";
        cin >> resposta;

        if(resposta == 1){
            cout << endl;
            cout << "Resposta correta!" << endl;
        }
        else{
            cout << endl;
            cout << "Resposta incorreta!" << endl;
        }
    }
    else{
        cout << endl;
        cout << "Curso invalido!" << endl;
    }
}

void VerNotas(){

    if(!logado){
        cout << endl;
        cout << "Voce precisa estar logado!" << endl;
        return;
    }

    cout << endl;
    cout << "===== NOTAS =====" << endl;

    for(int i = 0; i < 3; i++){

        if(alunos[alunoLogado].matriculado[i]){

            cout << cursos[i] << " -> Nota: ";
            cout << alunos[alunoLogado].notas[i];

            if(alunos[alunoLogado].notas[i] >= 60){
                cout << " (Aprovado)";
            }
            else{
                cout << " (Reprovado)";
            }

            cout << endl;
        }
    }
}

void LancarNotas(){

    string senhaADM;

    cout << endl;
    cout << "===== AREA ADMINISTRATIVA =====" << endl;

    cout << "Digite a senha do administrador: ";
    cin >> senhaADM;

    if(senhaADM != "admin123"){

        cout << endl;
        cout << "Senha incorreta!" << endl;

        return;
    }

    string cpf;
    int curso;
    float nota;

    cout << endl;
    cout << "CPF do aluno: ";
    cin >> cpf;

    for(int i = 0; i < totalAlunos; i++){

        if(alunos[i].cpf == cpf){

            cout << endl;
            cout << "Aluno encontrado: " << alunos[i].nome << endl;

            for(int j = 0; j < 3; j++){

                if(alunos[i].matriculado[j]){
                    cout << j + 1 << " - " << cursos[j] << endl;
                }
            }

            cout << endl;
            cout << "Escolha o curso: ";
            cin >> curso;

            curso--;

            if(alunos[i].matriculado[curso]){

                cout << "Digite a nota: ";
                cin >> nota;

                alunos[i].notas[curso] = nota;

                cout << endl;
                cout << "Nota lancada com sucesso!" << endl;
            }

            return;
        }
    }

    cout << endl;
    cout << "Aluno nao encontrado!" << endl;
}

void EmitirCertificado(){

    if(!logado){
        cout << endl;
        cout << "Voce precisa estar logado!" << endl;
        return;
    }

    cout << endl;
    cout << "===== CERTIFICADO =====" << endl;

    cout << "Aluno: " << alunos[alunoLogado].nome << endl;
    cout << "CPF: " << alunos[alunoLogado].cpf << endl;

    cout << endl;
    cout << "Cursos concluidos:" << endl;

    for(int i = 0; i < 3; i++){

        if(alunos[alunoLogado].matriculado[i]){

            cout << endl;
            cout << "Curso: " << cursos[i] << endl;
            cout << "Nota: " << alunos[alunoLogado].notas[i] << endl;

            if(alunos[alunoLogado].notas[i] >= 60){
                cout << "Status: APROVADO" << endl;
            }
            else{
                cout << "Status: REPROVADO" << endl;
            }
        }
    }
}

int main(){

    int entrada;

    do{

        cout << endl;
        cout << "===== MENU DE ACESSO =====" << endl;
        cout << "1 - Cadastro de aluno" << endl;
        cout << "2 - Login" << endl;
        cout << "3 - Listar cursos" << endl;
        cout << "4 - Matricular em curso" << endl;
        cout << "5 - Realizar atividade" << endl;
        cout << "6 - Ver nota" << endl;
        cout << "7 - Emitir certificado" << endl;
        cout << "8 - Lancar notas (ADM)" << endl;
        cout << "0 - Sair" << endl;

        cout << endl;
        cout << "Digite sua escolha: ";
        cin >> entrada;

        switch(entrada){

            case 1:
                Cadastro();
                break;

            case 2:
                Login();
                break;

            case 3:
                ListarCursos();
                break;

            case 4:
                MatricularCurso();
                break;

            case 5:
                RealizarAtividade();
                break;

            case 6:
                VerNotas();
                break;

            case 7:
                EmitirCertificado();
                break;

            case 8:
                LancarNotas();
                break;

            case 0:
                cout << endl;
                cout << "Encerrando sistema..." << endl;
                break;

            default:
                cout << endl;
                cout << "Opcao invalida!" << endl;
        }

    }while(entrada != 0);

    return 0;
}