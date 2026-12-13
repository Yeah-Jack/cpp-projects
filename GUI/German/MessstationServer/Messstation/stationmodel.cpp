#include "stationmodel.h"

/**
 * @brief Erstellt das Model
 * @param parent Das Eltern-Objekt
 */
StationModel::StationModel(QObject *parent) : QObject(parent) {
  mySocket = new QTcpSocket(this);
  myTimer = new QTimer(this);
  myTemperature = 20;

  connect(mySocket, &QTcpSocket::connected, this,
          &StationModel::connectedToServer);
  connect(mySocket, &QTcpSocket::disconnected, this,
          &StationModel::onDisconnected);
  connect(mySocket, &QTcpSocket::errorOccurred, this,
          &StationModel::onErrorOccurred);

  connect(myTimer, &QTimer::timeout, this, &StationModel::onTimeout);
}

/**
 * @brief Startet den Verbindungsaufbau zum Server
 * @param host Adresse des Servers
 * @param port Port des Servers
 */
void StationModel::connectToServer(const QString &host, int port) {
  mySocket->connectToHost(host, port);
}

/**
 * @brief Beendet die Messung und trennt die Verbindung zum Server
 */
void StationModel::disconnectFromServer() {
  stopMeasuring();
  mySocket->disconnectFromHost();
}

/**
 * @brief Gibt an, ob eine Verbindung zum Server besteht
 * @return true, wenn die Messstation verbunden ist
 */
bool StationModel::isConnected() const {
  return mySocket->state() == QAbstractSocket::ConnectedState;
}

/**
 * @brief Startet die Messung: ab jetzt wird regelmäßig ein Wert geschickt
 */
void StationModel::startMeasuring() { myTimer->start(INTERVAL_MS); }

/**
 * @brief Stoppt die Messung
 */
void StationModel::stopMeasuring() { myTimer->stop(); }

/**
 * @brief Gibt an, ob die Messung gerade läuft
 * @return true, wenn die Messung läuft
 */
bool StationModel::isMeasuring() const { return myTimer->isActive(); }

/**
 * @brief Schickt einen Messwert an den Server
 * @param value Der zu sendende Messwert
 */
void StationModel::sendValue(int value) {
  QString message = "MESSWERTE;" + QString::number(value) + "\n";
  mySocket->write(message.toUtf8());

  emit valueSent(value);
}

/**
 * @brief Misst einen neuen Wert und schickt ihn an den Server
 */
void StationModel::onTimeout() {
  myTemperature += QRandomGenerator::global()->bounded(-5, 6);

  if (myTemperature < LOWEST_TEMPERATURE) {
    myTemperature = LOWEST_TEMPERATURE;
  }
  if (myTemperature > HIGHEST_TEMPERATURE) {
    myTemperature = HIGHEST_TEMPERATURE;
  }

  sendValue(myTemperature);
}

/**
 * @brief Wird aufgerufen, wenn die Verbindung getrennt wurde
 */
void StationModel::onDisconnected() {
  // Ohne Verbindung kann nichts gesendet werden
  stopMeasuring();
  emit disconnectedFromServer();
}

/**
 * @brief Wird aufgerufen, wenn bei der Verbindung ein Fehler auftritt
 * @param error Art des Fehlers
 */
void StationModel::onErrorOccurred(QAbstractSocket::SocketError error) {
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
