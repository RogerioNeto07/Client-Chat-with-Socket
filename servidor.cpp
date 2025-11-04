#include <iostream>
#include <thread>
#include <vector>
#include <unistd.h>
#include <algorithm>
#include <arpa/inet.h>

using namespace std;

struct Mensagem
{
    char nome[255];
    char texto[1024];
};

vector<int> clientes;

void tratar_cliente(int cliente_socket)
{
    Mensagem msg{};
    
    while (true)
    {
        int bytes = recv(cliente_socket, &msg, sizeof(msg), 0);
        if (bytes <= 0)
            break;

        if (msg.texto == "exit")
            break;

        for (int c : clientes)
        {
            if (c != cliente_socket)
            {
                send(c, &msg, sizeof(msg), 0);
            }
        }
    }

    close(cliente_socket);
    cout << "Conexao fechada. ID do cliente: " << cliente_socket << endl;
    clientes.erase(remove(clientes.begin(), clientes.end(), cliente_socket), clientes.end());
}

int main()
{
    int servidor_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (servidor_socket == -1)
    {
        cerr << "Erro ao criar socket.\n";
        return 1;
    }

    sockaddr_in servidor{};
    servidor.sin_family = AF_INET;
    servidor.sin_addr.s_addr = INADDR_ANY;
    servidor.sin_port = htons(8090);

    bind(servidor_socket, (sockaddr *)&servidor, sizeof(servidor));
    listen(servidor_socket, 10);

    cout << "Servidor iniciado. Aguardando conexões...\n";
    cout << "Logs: \n";

    while (true)
    {
        sockaddr_in cliente{};
        socklen_t tam = sizeof(cliente);
        int cliente_socket = accept(servidor_socket, (sockaddr *)&cliente, &tam);

        cout << "Conexao recebida. ID do cliente: " << cliente_socket << endl;

        clientes.push_back(cliente_socket);
        thread(tratar_cliente, cliente_socket).detach();
    }

    close(servidor_socket);
    return 0;
}