#include <QCoreApplication>
#include "client_simple.h"
#include "iostream"

int main(int argc, char *argv[])
{
    QCoreApplication a (argc, argv);
    Client_Simple clientTcp;
    QHostAddress addr ("127.0.0.1");
    quint16 port= 50000;
    std::cout << "CLIENT: "<<"Enter some string\n";
    QString str;
    QTextStream tin (stdin);
    tin>>str;
    clientTcp.setString (str);
    clientTcp.startWork (addr, port);
    return a. exec ();

}
