#include <iostream>
#include <thread>
#include <string>
#include <unistd.h>
#include <arpa/inet.h>

using namespace std;

void receber_mensagens(int socket_cliente)
{
    char buffer[1024];
    while (true)
    {
        int bytes = recv(socket_cliente, buffer, sizeof(buffer) - 1, 0);
        if (bytes <= 0)
        {
            cout << "Conexão rejeitada." << endl;
            exit(0);
        }
        buffer[bytes] = '\0';
        cout << "\nMensagem recebida: " << buffer << endl;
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

    thread receptor(receber_mensagens, socket_cliente);
    receptor.join();

    cout << "Digite mensagens (ou 'exit' para sair):\n";
    string msg;
    while (true)
    {
        getline(cin, msg);
        send(socket_cliente, msg.c_str(), msg.size(), 0);
        if (msg == "exit")
            break;
    }

    close(socket_cliente);
    return 0;
}