#include "clientmodel.h"

/**
 * @brief Erstellt das Model
 * @param parent Das Eltern-Objekt
 */
ClientModel::ClientModel(QObject *parent) : QObject(parent) {
  mySocket = new QTcpSocket(this);

  connect(mySocket, &QTcpSocket::connected, this,
          &ClientModel::connectedToServer);
  connect(mySocket, &QTcpSocket::disconnected, this,
          &ClientModel::disconnectedFromServer);

  connect(mySocket, &QTcpSocket::readyRead, this, &ClientModel::onReadyRead);
  connect(mySocket, &QTcpSocket::errorOccurred, this,
          &ClientModel::onErrorOccurred);
}

/**
 * @brief Startet den Verbindungsaufbau zum Server
 * @param host Adresse des Servers
 * @param port Port des Servers
 */
void ClientModel::connectToServer(const QString &host, int port) {
  mySocket->connectToHost(host, port);
}

/**
 * @brief Liefert die empfangenen Messwerte
 * @return Liste mit allen Messwerten
 */
QList<int> ClientModel::values() const { return myValues; }

/**
 * @brief Sucht den kleinsten Messwert
 * @return Der kleinste Wert oder 0, wenn noch keine Werte da sind
 */
int ClientModel::minValue() const {
  if (myValues.isEmpty()) {
    return 0;
  }

  int smallest = myValues[0];
  for (int i = 1; i < myValues.size(); i++) {
    if (myValues[i] < smallest) {
      smallest = myValues[i];
    }
  }
  return smallest;
}

/**
 * @brief Sucht den größten Messwert
 * @return Der größte Wert, oder 0, wenn noch keine Werte da sind
 */
int ClientModel::maxValue() const {
  if (myValues.isEmpty()) {
    return 0;
  }

  int largest = myValues[0];
  for (int i = 1; i < myValues.size(); i++) {
    if (myValues[i] > largest) {
      largest = myValues[i];
    }
  }
  return largest;
}

/**
 * @brief Wird aufgerufen, wenn Daten vom Server angekommen sind
 */
void ClientModel::onReadyRead() {
  while (mySocket->canReadLine()) {
    QString line = QString::fromUtf8(mySocket->readLine()).trimmed();

    QStringList parts = line.split(';');

    if (parts[0] != "MESSWERTE") {
      continue;
    }

    myValues.clear();
    for (int i = 1; i < parts.size(); i++) {
      int value = parts[i].toInt();
      myValues.append(value);
    }

    emit valuesReceived();
  }
}

/**
 * @brief Wird aufgerufen, wenn bei der Verbindung ein Fehler auftritt
 * @param error Art des Fehlers (wird von Qt mitgeliefert)
 */
void ClientModel::onErrorOccurred(QAbstractSocket::SocketError error) {
  if (error == QAbstractSocket::RemoteHostClosedError) {
    return;
  }

  if (error == QAbstractSocket::ConnectionRefusedError) {
    emit errorOccurred(
        "Verbindung abgelehnt. Läuft der Server und stimmt der Port?");
    return;
  }

  emit errorOccurred(mySocket->errorString());
}
