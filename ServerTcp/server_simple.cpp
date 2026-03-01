#include "Server_Simple.h"

#define USE_STATE

Server_Simple::Server_Simple(QObject *parent) : QObject(parent)
{
    m_pserver= new QTcpServer(this);
    QObject::connect (m_pserver, &QTcpServer::newConnection, this, &Server_Simple::slotNewConnection);

}

//-------------------------------------------------
Server_Simple::~Server_Simple()
{
    m_pserver->close () ;//???
    m_psocket->close ();

}
//-------------------------------------------------
void Server_Simple::writeToSocket ()
{
    // пишем в сокет
    m_string +=" - echo";
    QByteArray bar= m_string. toUtf8 ();
    qint64 rw=m_psocket->write(bar);
    qDebug () <<"SERVER: write "<<rw<< " bytes:"<<QString(m_string);
}
//-------------------------------------------------
void Server_Simple::readFromSocket ()
{
    //читаем из сокета
    QByteArray bar;
    qint64 rb=m_psocket->bytesAvailable ();
    if (rb>0)
        bar=m_psocket->readAll ();
    m_string=QString::fromUtf8(bar);
    qDebug () <<"SERVER: read "<<rb<<" bytes:"<<m_string;
}
//-------------------------------------------------
void Server_Simple::startListening (QHostAddress addr, quint16 port)
{
    QString info;
    if (! m_pserver->listen (addr, port))//НЕ блокирующая!!!
    {
        qDebug () <<"SERVER: This address is already listening";
        exit (-1);
    }
    info= QString ("SERVER: serverAddress= %1, serverPort=%2")
            . arg (m_pserver->serverAddress (). toString ())
            . arg (m_pserver->serverPort ());
    qDebug () <<info<<"\nListening ...";
}
//-------------------------------------------------
void Server_Simple::slotNewConnection ()
{
    m_psocket = m_pserver->nextPendingConnection ();
    QObject::connect (m_psocket, &QTcpSocket::readyRead,
                      this, &Server_Simple::slotReadyRead);
    QObject::connect (m_psocket, &QTcpSocket::disconnected,
                      this, &Server_Simple::slotDisconnected);
    QObject::connect (m_psocket,
                      qOverload<QAbstractSocket::SocketError>(&QTcpSocket::error),
                      this, &Server_Simple::slotError);

#ifdef USE_STATE
    QObject::connect (m_psocket, &QTcpSocket::stateChanged,
                      this, &Server_Simple::slotStateChanged);
#endif

    QString info= QString ("SERVER: client connected, peerAddress=%1,		peerPort=%2"). arg (m_psocket->peerAddress (). toString ())
            . arg (m_psocket->peerPort ());
    qDebug () <<info;
}
//-------------------------------------------------
void Server_Simple::slotDisconnected ()
{
    qDebug () <<"SERVER: client disconnected !!!";
}
//-------------------------------------------------
void Server_Simple::slotReadyRead ()
{
    readFromSocket ();
    writeToSocket ();
}
//-------------------------------------------------
void Server_Simple::slotError (
        QAbstractSocket::SocketError socketError)
{
    QString info;
    switch (socketError) {
    case QAbstractSocket::RemoteHostClosedError:
        info=QString ("SERVER: RemoteHostClosedError");
        break;
    case QAbstractSocket::HostNotFoundError:
        info=QString ("SERVER: The host was not found");
        break;
    case QAbstractSocket::ConnectionRefusedError:
        info=QString ("SERVER: The connection was refused by the peer");
        break;
    default:
        info=QString ("SERVER: The following error occurred: %1").
                arg(m_psocket->errorString ());
    }
    qDebug () <<info;
}
//-------------------------------------------------
void Server_Simple::slotStateChanged (
        QAbstractSocket::SocketState socketState)
{
    qDebug () <<"SERVER: state ="<<socketState;
}
//-------------------------------------------------
