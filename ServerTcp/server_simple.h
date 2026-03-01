#ifndef SERVER_SIMPLE_H
#define SERVER_SIMPLE_H

#include <QObject>
#include <QtNetwork>

class Server_Simple : public QObject
{
    Q_OBJECT
public:
    explicit Server_Simple(QObject *parent = nullptr);
    ~Server_Simple();

    void close () {m_pserver->close ();}
    //упрощенный вариант протокола
    void writeToSocket ();
    void readFromSocket ();
    void startListening (QHostAddress addr,quint16 port);

signals:

public slots:
    void slotNewConnection ();
    void slotDisconnected ();
    void slotReadyRead ();
    void slotError (QAbstractSocket::SocketError socketError);
    void slotStateChanged (QAbstractSocket::SocketState socketState);


private:
    QString m_string;
    QTcpServer* m_pserver;
    QTcpSocket* m_psocket;

};

#endif // SERVER_SIMPLE_H
