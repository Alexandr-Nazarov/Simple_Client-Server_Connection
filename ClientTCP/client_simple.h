#ifndef CLIENT_SIMPLE_H
#define CLIENT_SIMPLE_H

#include <QObject>
#include <QtNetwork>

class Client_Simple : public QObject
{
    Q_OBJECT
public:
    explicit Client_Simple(QObject *parent = nullptr);
    ~Client_Simple();

    void setString (QString str) { m_string = str;  }

signals:

public slots:
    void writeToServer ();
    void readFromServer ();
    void slotError (QAbstractSocket::SocketError socketError);
    void slotDisconnected ();
    void slotConnected ();
    void slotStateChanged (QAbstractSocket::SocketState socketState);
    void startWork (QHostAddress addr, quint16 port);


private:
    QTcpSocket  m_socket;
    QTimer      m_timer;//для длительного сеанса
    QString     m_string;

};

#endif // CLIENT_SIMPLE_H
