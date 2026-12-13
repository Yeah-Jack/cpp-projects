#include "servermodel.h"

/**
 * @brief Erstellt das Model
 * @param parent Das Eltern-Objekt
 */
ServerModel::ServerModel(QObject *parent) : QObject(parent) {
  myServer = new QTcpServer(this);

  connect(myServer, &QTcpServer::newConnection, this,
          &ServerModel::onNewConnection);
}

/**
 * @brief Startet den Server
 * @param port Port, auf dem der Server auf Clients wartet
 * @return true, wenn der Server läuft, sonst false
 */
bool ServerModel::start(int port) {
  return myServer->listen(QHostAddress::Any, port);
}

/**
 * @brief Gibt an, ob der Server gestartet ist
 * @return true, wenn der Server läuft
 */
bool ServerModel::isRunning() const { return myServer->isListening(); }

/**
 * @brief Gibt die Beschreibung des Fehlers an
 * @return Der Fehlertext
 */
QString ServerModel::errorString() const { return myServer->errorString(); }

/**
 * @brief Gibt die Anzahl der Clients an, die gerade verbunden sind
 * @return Die Anzahl der verbundenen Clients
 */
int ServerModel::clientCount() const { return myClients.size(); }

/**
 * @brief Liefert die fest eingetragenen Messwerte
 * @return Die Liste mit 100 Werten
 */
QList<int> ServerModel::fixedValues() const {
  QList<int> values = {
      18, 19, 21, 21, 21, 22, 22, 26, 23, 27, 27, 24, 25, 25, 27, 27, 30,
      31, 27, 31, 29, 32, 31, 29, 31, 32, 30, 28, 29, 31, 30, 29, 28, 28,
      28, 26, 26, 28, 25, 26, 26, 27, 25, 22, 25, 25, 20, 23, 19, 23, 20,
      21, 19, 20, 17, 15, 14, 15, 15, 13, 13, 12, 14, 13, 13, 12, 11, 11,
      11, 10, 10, 8,  12, 9,  12, 9,  9,  11, 11, 10, 12, 10, 11, 9,  11,
      10, 12, 14, 13, 12, 13, 17, 15, 15, 17, 18, 19, 17, 19, 18};
  return values;
}

/**
 * @brief Erzeugt eine Messreihe mit Zufallswerten
 * @return Liste mit Zufallswerten
 */
QList<int> ServerModel::randomValues() const {
  QList<int> values;

  int count = QRandomGenerator::global()->bounded(40, 101);

  for (int i = 0; i < count; i++) {
    values.append(QRandomGenerator::global()->bounded(8, 33));
  }
  return values;
}

/**
 * @brief Schickt eine Messreihe an alle verbundenen Clients
 * @param values Die Messwerte, die verschickt werden
 */
void ServerModel::sendValues(const QList<int> &values) {
  QString message = "MESSWERTE";
  for (int value : values) {
    message += ";" + QString::number(value);
  }

  message += "\n";
  QByteArray data = message.toUtf8();

  for (QTcpSocket *client : myClients) {
    client->write(data);
  }
}

/**
 * @brief Wird aufgerufen, wenn sich ein Client verbinden will
 */
void ServerModel::onNewConnection() {
  while (myServer->hasPendingConnections()) {
    QTcpSocket *socket = myServer->nextPendingConnection();
    myClients.append(socket);

    connect(socket, &QTcpSocket::disconnected, this,
            &ServerModel::onClientDisconnected);

    emit clientConnected();
  }
}

/**
 * @brief Wird aufgerufen, wenn ein Client die Verbindung trennt
 */
void ServerModel::onClientDisconnected() {
  QTcpSocket *socket = qobject_cast<QTcpSocket *>(sender());
  if (socket == nullptr) {
    return;
  }

  myClients.removeOne(socket);
  emit clientDisconnected();

  socket->deleteLater();
}
