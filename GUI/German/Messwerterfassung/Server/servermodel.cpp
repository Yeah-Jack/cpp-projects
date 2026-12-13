#include "servermodel.h"
#include <QRandomGenerator>

/**
 * @class ServerModel
 * @brief Model des Servers: Daten und Netzwerk
 *
 * Liefert die Messwerte, wartet auf Clients, merkt sich alle verbundenen
 * Clients und schickt die Messwerte an alle
 */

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
  // QHostAddress::Any: Clients vom eigenen PC und aus dem Netzwerk annehmen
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
 * @brief Liefert die 100 fest eingetragenen Messwerte
 * @return Liste mit genau 100 Werten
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
 * @return Liste mit 40 bis 100 Zufallswerten zwischen 10 und 24
 */
QList<int> ServerModel::randomValues() const {
  QList<int> values;

  // bounded(a, b) liefert Zahlen von a bis b - 1. Die obere Grenze zählt
  // nicht mit, deshalb steht hier 101, damit auch 100 Werte möglich sind
  int count = QRandomGenerator::global()->bounded(40, 101);

  for (int i = 0; i < count; i++) {
    values.append(QRandomGenerator::global()->bounded(10, 25));
  }
  return values;
}

/**
 * @brief Schickt eine Messreihe an alle verbundenen Clients
 *
 * Aus den Werten 18, 19, 21 wird die Zeile MESSWERTE;18;19;21
 * @param values Die Messwerte, die verschickt werden
 */
void ServerModel::sendValues(const QList<int> &values) {
  QString message = "MESSWERTE";
  for (int value : values) {
    message += ";" + QString::number(value);
  }

  // Das Zeilenende zeigt dem Client, dass die Nachricht vollständig ist
  message += "\n";
  QByteArray data = message.toUtf8();

  for (QTcpSocket *client : myClients) {
    client->write(data);
  }
}

/**
 * @brief Wird aufgerufen, wenn sich ein oder mehrere Clients verbinden wollen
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
  // sender() liefert das Objekt, das das Signal ausgelöst hat. qobject_cast
  // macht daraus einen QTcpSocket (oder nullptr, wenn das nicht passt)
  QTcpSocket *socket = qobject_cast<QTcpSocket *>(sender());
  if (socket == nullptr) {
    return;
  }

  myClients.removeOne(socket);
  emit clientDisconnected();

  // deleteLater(): Qt löscht den Socket erst, wenn das Signal fertig ist
  socket->deleteLater();
}
