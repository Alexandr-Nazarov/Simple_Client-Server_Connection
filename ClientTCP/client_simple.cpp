#include <QTimer>
#include "client_simple.h"

#define USE_LONG_SESSION
#define USE_STATE

const int TIMEOUT = 10000;

Client_Simple::Client_Simple (QObject *parent): QObject(parent)
{
    connect (&m_socket, SIGNAL (connected ()),
             this, SLOT (slotConnected ()));
    connect (&m_socket, SIGNAL (disconnected ()),
             this, SLOT (slotDisconnected ()));
    connect (&m_socket, SIGNAL (error (QAbstractSocket::SocketError)),
             this, SLOT (slotError (QAbstractSocket::SocketError)));
#ifdef USE_STATE
    connect (&m_socket, &QTcpSocket::stateChanged,
             this, &Client_Simple::slotStateChanged);
#endif
    connect (& m_socket, SIGNAL (readyRead ()),
             this, SLOT (readFromServer ()));
    ////если используем длительный сеанс
    QObject::connect (&m_timer, &QTimer::timeout,
                      this, &Client_Simple::writeToServer);
}

//-------------------------------------------------
Client_Simple::~Client_Simple()
{
    m_socket. close ();
}

//-------------------------------------------------
void Client_Simple::startWork (QHostAddress addr, quint16 port)
{
    qDebug () <<"CLIENT: "<<" Try to connect with server ("
             <<addr. toString (). toUtf8 ().data () <<", port="<<port<< ")";
    m_socket.connectToHost(addr, port);
}
//--------------------------------------------------
void Client_Simple::slotDisconnected ()
{
    qDebug () <<"CLIENT: "<<"disconnected!!!!!!!!!!!! ";
    m_socket. close ();
    exit (-1);
}
//-------------------------------------------------

void Client_Simple::slotConnected ()
{
    qDebug () <<"CLIENT: "<<"connected to server\n";
    writeToServer ();
#ifdef USE_LONG_SESSION
    m_timer.start(TIMEOUT); //если используем длительный сеанс
#endif

}
//-------------------------------------------------
void Client_Simple::writeToServer ()
{
    QByteArray block = m_string.toUtf8();
    // пишем в сокет
    qint64 rw = m_socket.write(block);
    qDebug () <<"CLIENT - write "<< rw <<" bytes: " << block.size() ;
}
//-------------------------------------------------
void Client_Simple::readFromServer ()
{
    //читаем из сокета
    QByteArray bar;
    qint64 rb=m_socket.bytesAvailable();
    if (rb >0)
        bar=m_socket.readAll ();
    QString string=QString::fromUtf8(bar);
    qDebug () <<"CLIENT: read "<<rb<<" bytes:"<<string;

#ifndef USE_LONG_SESSION
    m_socket. close (); //если не используем длительный сеанс
#endif
}

//------------------------------------------------------
void Client_Simple::slotError (QAbstractSocket::SocketError socketError)
{
    switch (socketError) {
    case QAbstractSocket::RemoteHostClosedError:
        break;
    case QAbstractSocket::HostNotFoundError:
        qDebug () <<"CLIENT: "<<"The host was not found. ";
        break;
    case QAbstractSocket::ConnectionRefusedError:
        qDebug () <<"CLIENT: "<<"The connection was refused by the peer.";
        break;
    default:
        qDebug () <<"CLIENT: "<<"The following error occurred: "
                 <<m_socket. errorString (). toUtf8().data ();
    }
}
//===========================================================================
void Client_Simple::slotStateChanged (QAbstractSocket::SocketState socketState)
{
    qDebug () <<"CLIENT: state="<<socketState;
}
//=============================================
