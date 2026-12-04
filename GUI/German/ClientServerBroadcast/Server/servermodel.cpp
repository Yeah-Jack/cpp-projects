#include "servermodel.h"

/**
 * @brief Erstellt das Model.
 * @param parent Das Eltern-Objekt.
 */
ServerModel::ServerModel(QObject *parent)
    : QObject(parent)
{
  myServer = new QTcpServer(this);
  myMaxClients = 0;
  myNextClientNumber = 1;

  connect(myServer, &QTcpServer::newConnection, this,
          &ServerModel::onNewConnection);
}

/**
 * @brief Startet den Server.
 * @param port Port, auf dem der Server auf Clients wartet.
 * @param maxClients Maximale Anzahl gleichzeitig verbundener Clients.
 * @return true, wenn der Server läuft, sonst false.
 */
bool ServerModel::start(int port, int maxClients)
{
  myMaxClients = maxClients;

  return myServer->listen(QHostAddress::Any, port);
}

/**
 * @brief Gibt an, ob der Server gestartet ist.
 * @return true, wenn der Server läuft.
 */
bool ServerModel::isRunning() const { return myServer->isListening(); }

/**
 * @brief Gibt die Beschreibung des Fehlers an.
 * @return Der Fehlertext.
 */
QString ServerModel::errorString() const { return myServer->errorString(); }

/**
 * @brief Gibt die Anzahl der Clients an, die gerade verbunden sind.
 * @return Die Anzahl der verbundenen Clients.
 */
int ServerModel::clientCount() const { return myClients.size(); }

/**
 * @brief Gibt die maximale Anzahl an Clients an.
 * @return Die maximale Anzahl der Clients.
 */
int ServerModel::maxClients() const { return myMaxClients; }

/**
 * @brief Schickt eine Nachricht an alle Clients.
 * @param text Der zu sendende Text.
 */
void ServerModel::sendServerMessage(const QString &text)
{
  sendToAll("Server: " + text, nullptr);
}

/**
 * @brief Wird aufgerufen, wenn sich ein oder mehrere Clients verbinden wollen.
 */
void ServerModel::onNewConnection()
{
  while (myServer->hasPendingConnections()) {
    QTcpSocket *socket = myServer->nextPendingConnection();

    if (myClients.size() < myMaxClients) {
      acceptClient(socket);
    } else {
      rejectClient(socket);
    }
  }
}

/**
 * @brief Wird aufgerufen, wenn ein Client Daten geschickt hat.
 */
void ServerModel::onReadyRead()
{
  QTcpSocket *socket = qobject_cast<QTcpSocket *>(sender());
  if (socket == nullptr) {
    return;
  }

  while (socket->canReadLine()) {
    QString text = decodeLine(socket->readLine());

    if (!text.isEmpty()) {
      QString message = socket->objectName() + ": " + text;
      sendToAll(message, socket);
      emit messageReceived(message);
    }
  }
}

/**
 * @brief Wird aufgerufen, wenn ein angenommener Client die Verbindung trennt.
 */
void ServerModel::onClientDisconnected()
{
  QTcpSocket *socket = qobject_cast<QTcpSocket *>(sender());
  if (socket == nullptr) {
    return;
  }

  myClients.removeOne(socket);
  emit clientDisconnected(socket->objectName());

  socket->deleteLater();
}

/**
 * @brief Nimmt einen neuen Client an und gibt ihm einen Namen.
 * @param socket Die Verbindung zum neuen Client.
 */
void ServerModel::acceptClient(QTcpSocket *socket)
{
  QString name = "Client " + QString::number(myNextClientNumber);
  myNextClientNumber++;

  socket->setObjectName(name);
  myClients.append(socket);

  connect(socket, &QTcpSocket::readyRead, this, &ServerModel::onReadyRead);
  connect(socket, &QTcpSocket::disconnected, this,
          &ServerModel::onClientDisconnected);

  socket->write(encodeLine("Server: Willkommen, " + name + "."));

  emit clientConnected(name);
}

/**
 * @brief Lehnt einen Client ab, weil schon die maximale Anzahl an Clients
 * verbunden ist.
 * @param socket Die Verbindung zum abgelehnten Client.
 */
void ServerModel::rejectClient(QTcpSocket *socket)
{
  connect(socket, &QTcpSocket::disconnected, socket, &QTcpSocket::deleteLater);

  socket->write(
      encodeLine("Server: Verbindung abgelehnt, der Server ist voll (maximal " +
                 QString::number(myMaxClients) + " Clients)."));

  socket->disconnectFromHost();

  emit clientRejected();
}

/**
 * @brief Schickt eine Nachricht an alle verbundenen Clients.
 * @param message Die fertige Nachricht mit Absender.
 * @param exceptClient Dieser Client bekommt die Nachricht nicht (der Absender).
 */
void ServerModel::sendToAll(const QString &message, QTcpSocket *exceptClient)
{
  QByteArray data = encodeLine(message);

  for (QTcpSocket *client : myClients) {
    if (client != exceptClient) {
      client->write(data);
    }
  }
}

/**
 * @brief Wandelt eine Nachricht in UTF-8 um.
 * @param message Die Nachricht als Text.
 * @return Die Nachricht in UTF-8.
 */
QByteArray ServerModel::encodeLine(const QString &message) const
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
QString ServerModel::decodeLine(const QByteArray &line) const
{
  return QString::fromUtf8(line).trimmed();
}
