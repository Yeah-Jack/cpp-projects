#include "servermodel.h"

/**
 * @brief Erstellt das Model
 * @param parent Das Eltern-Objekt
 */
ServerModel::ServerModel(QObject *parent) : QObject(parent) {
  myServer = new QTcpServer(this);

  myStation = nullptr;

  connect(myServer, &QTcpServer::newConnection, this,
          &ServerModel::onNewConnection);
}

/**
 * @brief Startet den Server
 * @param port Port, auf dem der Server auf die Messstation wartet
 * @return true, wenn der Server läuft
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
 * @brief Gibt die Beschreibung des letzten Serverfehlers an
 * @return Der Fehlertext
 */
QString ServerModel::errorString() const { return myServer->errorString(); }

/**
 * @brief Gibt an, ob gerade eine Messstation verbunden ist
 * @return true, wenn eine Messstation verbunden ist
 */
bool ServerModel::hasStation() const { return myStation != nullptr; }

/**
 * @brief Liefert die gespeicherten Messwerte
 * @return Liste mit den Messwerten, der älteste Wert steht vorne
 */
QList<int> ServerModel::values() const { return myValues; }

/**
 * @brief Sucht den kleinsten Messwert
 * @return Der kleinste Wert oder 0, wenn noch keine Werte da sind
 */
int ServerModel::minValue() const {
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
 * @return Der größte Wert oder 0, wenn noch keine Werte da sind
 */
int ServerModel::maxValue() const {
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
 * @brief Liefert den zuletzt empfangenen Messwert
 * @return Der neueste Wert oder 0, wenn noch keine Werte da sind
 */
int ServerModel::lastValue() const {
  if (myValues.isEmpty()) {
    return 0;
  }
  return myValues.last();
}

/**
 * @brief Löscht alle gespeicherten Messwerte
 */
void ServerModel::clearValues() { myValues.clear(); }

/**
 * @brief Wird aufgerufen, wenn sich eine Messstation verbinden will
 */
void ServerModel::onNewConnection() {
  while (myServer->hasPendingConnections()) {
    QTcpSocket *socket = myServer->nextPendingConnection();

    if (myStation == nullptr) {
      myStation = socket;

      connect(myStation, &QTcpSocket::readyRead, this,
              &ServerModel::onReadyRead);
      connect(myStation, &QTcpSocket::disconnected, this,
              &ServerModel::onStationDisconnected);

      emit stationConnected();
    } else {
      connect(socket, &QTcpSocket::disconnected, socket,
              &QTcpSocket::deleteLater);
      socket->disconnectFromHost();

      emit stationRejected();
    }
  }
}

/**
 * @brief Wird aufgerufen, wenn Daten von der Messstation angekommen sind
 */
void ServerModel::onReadyRead() {
  if (myStation == nullptr) {
    return;
  }

  while (myStation->canReadLine()) {
    QString line = QString::fromUtf8(myStation->readLine()).trimmed();

    if (line.isEmpty()) {
      continue;
    }

    QStringList parts = line.split(';');

    if (parts[0] != "MESSWERTE") {
      emit invalidMessage(line, "unbekannte Nachricht");
      continue;
    }

    if (parts.size() < 2) {
      emit invalidMessage(line, "keine Messwerte enthalten");
      continue;
    }

    QList<int> newValues;
    QString error;

    for (int i = 1; i < parts.size(); i++) {

      int value = parts[i].toInt();

      if (value < MIN_VALID || value > MAX_VALID) {
        error = QString::number(value) + " liegt nicht zwischen " +
                QString::number(MIN_VALID) + " und " +
                QString::number(MAX_VALID);
        break;
      }
      newValues.append(value);
    }

    if (!error.isEmpty()) {
      emit invalidMessage(line, error);
      continue;
    }

    for (int value : newValues) {
      addValue(value);
    }

    emit valuesReceived(newValues.size());
  }
}

/**
 * @brief Wird aufgerufen, wenn die Messstation die Verbindung trennt
 */
void ServerModel::onStationDisconnected() {
  if (myStation == nullptr) {
    return;
  }

  myStation->deleteLater();
  myStation = nullptr;

  emit stationDisconnected();
}

/**
 * @brief Speichert einen neuen Messwert
 * @param value Der neue Messwert
 */
void ServerModel::addValue(int value) {
  myValues.append(value);

  if (myValues.size() > MAX_VALUES) {
    myValues.removeFirst();
  }
}
