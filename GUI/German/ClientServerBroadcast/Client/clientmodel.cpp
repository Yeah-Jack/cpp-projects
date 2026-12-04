#include "clientmodel.h"

/**
 * @brief Erstellt das Model.
 * @param parent Das Eltern-Objekt.
 */
ClientModel::ClientModel(QObject *parent)
    : QObject(parent)
{
  mySocket = new QTcpSocket(this);

  connect(mySocket, &QTcpSocket::connected, this,
          &ClientModel::connectedToServer);
  connect(mySocket, &QTcpSocket::disconnected, this,
          &ClientModel::disconnectedFromServer);

  connect(mySocket, &QTcpSocket::readyRead, this, &ClientModel::onReadyRead);
}

/**
 * @brief Startet den Verbindungsaufbau zum Server.
 * @param host Adresse des Servers.
 * @param port Port des Servers (1 bis 65535).
 */
void ClientModel::connectToServer(const QString &host, int port)
{
  mySocket->connectToHost(host, port);
}

/**
 * @brief Gibt an, ob eine Verbindung zum Server besteht.
 * @return true, wenn verbunden.
 */
bool ClientModel::isConnected() const
{
  return mySocket->state() == QAbstractSocket::ConnectedState;
}

/**
 * @brief Schickt eine Nachricht an den Server.
 * @param text Der zu sendende Text.
 */
void ClientModel::sendMessage(const QString &text)
{
  mySocket->write(encodeLine(text));
}

/**
 * @brief Wird aufgerufen, wenn Daten vom Server angekommen sind.
 */
void ClientModel::onReadyRead()
{
  while (mySocket->canReadLine()) {
    QString message = decodeLine(mySocket->readLine());

    if (!message.isEmpty()) {
      emit messageReceived(message);
    }
  }
}

/**
 * @brief Wandelt eine Nachricht in UTF-8 um.
 * @param message Die Nachricht als Text.
 * @return Die Nachricht in UTF-8.
 */
QByteArray ClientModel::encodeLine(const QString &message) const
{
    QString line = message;

    line.append('\n');

    return line.toUtf8();
}

/**
 * @brief Wandelt die Nachricht wieder in Text um.
 * @param line Die Nachricht.
 * @return Der Text/
 */
QString ClientModel::decodeLine(const QByteArray &line) const
{
  return QString::fromUtf8(line).trimmed();
}
