#include <iostream>
#include <thread>
#include <cstring>
#include <string>
#include <unistd.h>
#include <arpa/inet.h>

using namespace std;

struct Mensagem
{
    char nome[255];
    char texto[1024];
};
char nomeDoCliente[] = "";

void receber_mensagens(int socket_cliente)
{
    Mensagem msg{};
    while (true)
    {
        int bytes = recv(socket_cliente, &msg, sizeof(msg), 0);
        if (bytes < 0)
            break;
        cout << "\n[" << msg.nome << "]: " << msg.texto << endl;
        cout << "> " << flush;
    }
}

int main()
{
    int socket_cliente = socket(AF_INET, SOCK_STREAM, 0);
    if (socket_cliente == -1)
    {
        cerr << "Erro ao criar socket.\n";
        return 1;
    }

    sockaddr_in servidor{};
    servidor.sin_family = AF_INET;
    servidor.sin_port = htons(8090);
    servidor.sin_addr.s_addr = inet_addr("127.0.0.1");

    if (connect(socket_cliente, (sockaddr *)&servidor, sizeof(servidor)) == -1)
    {
        cerr << "Erro ao conectar ao servidor.\n";
        return 1;
    }

    cout << "Digite seu nome: ";
    cin >> nomeDoCliente;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    thread receptor(receber_mensagens, socket_cliente);
    receptor.detach();

    cout << "\nDigite mensagens (ou 'exit' para sair):\n";
    string mensagem;
    while (true)
    {
        cout << "> ";
        getline(cin, mensagem);

        if (mensagem == "exit")
        {
            Mensagem msg_exit{};
            strcpy(msg_exit.nome, nomeDoCliente);
            strcpy(msg_exit.texto, "exit");
            send(socket_cliente, &msg_exit, sizeof(msg_exit), 0);

            break;
        }
        else if (mensagem.size() > 0)
        {
            Mensagem msg{};
            strcpy(msg.nome, nomeDoCliente);

            strncpy(msg.texto, mensagem.c_str(), sizeof(msg.texto) - 1);
            msg.texto[sizeof(msg.texto) - 1] = '\0';

            send(socket_cliente, &msg, sizeof(msg), 0);
        }
    }

    close(socket_cliente);
    return 0;
}