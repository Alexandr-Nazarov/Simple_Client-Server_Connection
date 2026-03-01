#include <QCoreApplication>
#include "server_simple.h"

int main(int argc, char *argv[])
{
    QCoreApplication a (argc, argv);
    Server_Simple server;
    QHostAddress addr ("127.0.0.1");
    quint16 port= 50000;
    server. startListening (addr, port);

    return a.exec();
}
