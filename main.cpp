#include <iostream>
#include <string>
#include <vector>
#include <iomanip>
using namespace std;

// =============================================
// Classe Cliente
// =============================================
class Cliente {
private:
    // Atributos privados: apenas acessíveis por getters/setters
    string nome;
    string cpf;

public:
    // Construtor para inicializar um cliente
    Cliente(string n, string c) : nome(n), cpf(c) {}

    // Métodos getters
    string getNome() const { return nome; }
    string getCpf() const { return cpf; }

    // Métodos setters (caso necessário alterar informações futuramente)
    void setNome(const string &n) { nome = n; }
    void setCpf(const string &c) { cpf = c; }
};

// =============================================
// Classe ContaBancaria
// =============================================
class ContaBancaria {
private:
    // Atributos encapsulados
    int numero;
    double saldo;
    Cliente titular;

public:
    // ✅ Construtor com ordem de inicialização corrigida
    ContaBancaria(int num, const Cliente &t, double s = 0.0)
        : numero(num), saldo(s), titular(t) {}

    // Método para depositar um valor
    void depositar(double valor) {
        if (valor > 0) {
            saldo += valor;
            cout << "Deposito de R$" << fixed << setprecision(2) << valor
                 << " realizado na conta " << numero << ".\n";
        } else {
            cout << "Valor de deposito invalido!\n";
        }
    }

    // Método para sacar um valor (com verificação de saldo)
    void sacar(double valor) {
        if (valor > 0 && valor <= saldo) {
            saldo -= valor;
            cout << "Saque de R$" << fixed << setprecision(2) << valor
                 << " realizado na conta " << numero << ".\n";
        } else {
            cout << "Saldo insuficiente ou valor invalido para saque!\n";
        }
    }

    // Método para transferir valor para outra conta
    void transferir(double valor, ContaBancaria &destino) {
        if (valor > 0 && valor <= saldo) {
            saldo -= valor;
            destino.depositar(valor);
            cout << "Transferencia de R$" << fixed << setprecision(2) << valor
                 << " realizada da conta " << numero
                 << " para a conta " << destino.numero << ".\n";
        } else {
            cout << "Saldo insuficiente ou valor invalido para transferencia!\n";
        }
    }

    // Sobrecarga do método transferir (duas contas destino)
    void transferir(double valor, ContaBancaria &destino1, ContaBancaria &destino2) {
        if (valor > 0 && valor <= saldo) {
            double metade = valor / 2.0;
            saldo -= valor;
            destino1.depositar(metade);
            destino2.depositar(metade);
            cout << "Transferencia de R$" << fixed << setprecision(2) << valor
                 << " realizada da conta " << numero
                 << " para as contas " << destino1.numero
                 << " e " << destino2.numero << " (R$" << metade << " para cada).\n";
        } else {
            cout << "Saldo insuficiente ou valor invalido para transferencia!\n";
        }
    }

    // Exibe o saldo da conta
    void exibirSaldo() const {
        cout << "Conta " << numero
             << " - Titular: " << titular.getNome()
             << " | Saldo: R$" << fixed << setprecision(2) << saldo << endl;
    }

    // Exibe todas as informações da conta
    void exibirInformacoes() const {
        cout << "--------------------------------------\n";
        cout << "Numero da conta: " << numero << endl;
        cout << "Titular: " << titular.getNome() << endl;
        cout << "CPF: " << titular.getCpf() << endl;
        cout << "Saldo atual: R$" << fixed << setprecision(2) << saldo << endl;
        cout << "--------------------------------------\n";
    }

    // Métodos getters para acessar dados privados
    int getNumero() const { return numero; }
    double getSaldo() const { return saldo; }
    Cliente getTitular() const { return titular; }
};

// =============================================
// Função auxiliar para buscar uma conta no vetor
// =============================================
ContaBancaria* buscarConta(vector<ContaBancaria> &contas, int numero) {
    for (auto &c : contas) {
        if (c.getNumero() == numero)
            return &c;
    }
    return nullptr;
}

// =============================================
// Função principal com menu interativo
// =============================================
int main() {
    vector<ContaBancaria> contas;  // Armazena todas as contas criadas
    int opcao;

    do {
        cout << "\n===== MENU BANCARIO =====\n";
        cout << "1 - Criar nova conta\n";
        cout << "2 - Depositar\n";
        cout << "3 - Sacar\n";
        cout << "4 - Transferir (uma conta)\n";
        cout << "5 - Transferir (duas contas)\n";
        cout << "6 - Exibir saldos\n";
        cout << "7 - Exibir informacoes\n";
        cout << "0 - Sair\n";
        cout << "Escolha uma opcao: ";
        cin >> opcao;

        int numConta, destino, destino1, destino2;
        double valor;

        switch (opcao) {
        case 1: {
            // Cria uma nova conta
            string nome, cpf;
            int numeroConta;
            double saldoInicial;

            cout << "Digite o nome do cliente: ";
            cin.ignore();
            getline(cin, nome);
            cout << "Digite o CPF: ";
            getline(cin, cpf);
            cout << "Digite o numero da conta: ";
            cin >> numeroConta;
            cout << "Digite o saldo inicial: ";
            cin >> saldoInicial;

            Cliente novoCliente(nome, cpf);
            contas.push_back(ContaBancaria(numeroConta, novoCliente, saldoInicial));

            cout << "Conta criada com sucesso!\n";
            break;
        }

        case 2:
            cout << "Digite o numero da conta: ";
            cin >> numConta;
            cout << "Digite o valor para deposito: ";
            cin >> valor;
            if (auto conta = buscarConta(contas, numConta))
                conta->depositar(valor);
            else
                cout << "Conta nao encontrada!\n";
            break;

        case 3:
            cout << "Digite o numero da conta: ";
            cin >> numConta;
            cout << "Digite o valor para saque: ";
            cin >> valor;
            if (auto conta = buscarConta(contas, numConta))
                conta->sacar(valor);
            else
                cout << "Conta nao encontrada!\n";
            break;

        case 4:
            cout << "Conta origem: ";
            cin >> numConta;
            cout << "Conta destino: ";
            cin >> destino;
            cout << "Valor da transferencia: ";
            cin >> valor;
            if (auto origem = buscarConta(contas, numConta)) {
                if (auto dest = buscarConta(contas, destino))
                    origem->transferir(valor, *dest);
                else
                    cout << "Conta destino nao encontrada!\n";
            } else
                cout << "Conta origem nao encontrada!\n";
            break;

        case 5:
            cout << "Conta origem: ";
            cin >> numConta;
            cout << "Conta destino 1: ";
            cin >> destino1;
            cout << "Conta destino 2: ";
            cin >> destino2;
            cout << "Valor da transferencia: ";
            cin >> valor;
            if (auto origem = buscarConta(contas, numConta)) {
                auto d1 = buscarConta(contas, destino1);
                auto d2 = buscarConta(contas, destino2);
                if (d1 && d2)
                    origem->transferir(valor, *d1, *d2);
                else
                    cout << "Uma das contas destino nao foi encontrada!\n";
            } else
                cout << "Conta origem nao encontrada!\n";
            break;

        case 6:
            for (auto &c : contas)
                c.exibirSaldo();
            break;

        case 7:
            for (auto &c : contas)
                c.exibirInformacoes();
            break;

        case 0:
            cout << "Saindo do sistema...\n";
            break;

        default:
            cout << "Opcao invalida!\n";
        }

    } while (opcao != 0);

    return 0;
}
