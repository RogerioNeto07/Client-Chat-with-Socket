#include <iostream>
#include <thread>
#include <vector>
#include <unistd.h>
#include <algorithm>
#include <arpa/inet.h>

using namespace std;

vector<int> clientes;

void tratar_cliente(int cliente_socket)
{
    char buffer[1024];
    while (true)
    {
        int bytes = recv(cliente_socket, buffer, sizeof(buffer) - 1, 0);
        if (bytes <= 0)
            break;

        buffer[bytes] = '\0';
        string msg = buffer;

        if (msg == "exit")
            break;

        for (int c : clientes)
        {
            if (c != cliente_socket)
            {
                send(c, msg.c_str(), msg.size(), 0);
            }
        }
    }

    close(cliente_socket);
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

    while (true)
    {
        sockaddr_in cliente{};
        socklen_t tam = sizeof(cliente);
        int cliente_socket = accept(servidor_socket, (sockaddr *)&cliente, &tam);

        if (clientes.size() < 10)
        {
            clientes.push_back(cliente_socket);
            thread(tratar_cliente, cliente_socket).detach();
        }
        else
        {
            cout << "Conexão rejeitada, limite atingido." << endl;
            close(cliente_socket);
        }
    }

    close(servidor_socket);
    return 0;
}