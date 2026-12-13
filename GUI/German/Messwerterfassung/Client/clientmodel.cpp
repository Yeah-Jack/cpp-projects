#include "clientmodel.h"

/**
 * @class ClientModel
 * @brief Model des Clients: Daten und Netzwerk
 *
 * Hält die Verbindung zum Server, empfängt die Messwerte, speichert sie und
 * sucht den kleinsten und größten Wert
 */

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
 *
 * Die Methode wartet nicht, bis die Verbindung steht. Das Ergebnis kommt
 * später über das Signal connectedToServer() oder errorOccurred()
 * @param host Adresse des Servers
 * @param port Port des Servers (1 bis 65535)
 */
void ClientModel::connectToServer(const QString &host, int port) {
  // Eine eventuell noch bestehende alte Verbindung beenden
  mySocket->abort();
  mySocket->connectToHost(host, port);
}

/**
 * @brief Liefert die zuletzt empfangenen Messwerte
 * @return Liste mit allen Messwerten (leer, wenn noch nichts empfangen wurde)
 */
QList<int> ClientModel::values() const { return myValues; }

/**
 * @brief Sucht den kleinsten Messwert
 * @return Der kleinste Wert, oder 0, wenn keine Werte da sind
 */
int ClientModel::minValue() const {
  if (myValues.isEmpty()) {
    return 0;
  }

  // Mit dem ersten Wert anfangen und jeden weiteren damit vergleichen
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
 * @return Der größte Wert, oder 0, wenn keine Werte da sind
 */
int ClientModel::maxValue() const {
  if (myValues.isEmpty()) {
    return 0;
  }

  // Mit dem ersten Wert anfangen und jeden weiteren damit vergleichen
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
 *
 * Liest alle vollständigen Zeilen und holt die Messwerte heraus. Zeilen, die
 * nicht mit MESSWERTE beginnen, werden ignoriert
 */
void ClientModel::onReadyRead() {
  // Eine lange Nachricht kann in mehreren Stücken ankommen. canReadLine()
  // ist erst true, wenn der Zeilenumbruch und damit die ganze Zeile da ist
  while (mySocket->canReadLine()) {
    QString line = QString::fromUtf8(mySocket->readLine()).trimmed();

    // Aus "MESSWERTE;18;19" werden die Teile "MESSWERTE", "18" und "19"
    QStringList parts = line.split(';');

    // Passt die Zeile nicht zum Protokoll, springt "continue" sofort zur
    // nächsten Zeile
    if (parts[0] != "MESSWERTE") {
      continue;
    }

    // Alle Teile ab Nummer 1 in Zahlen umwandeln. Teile, die keine Zahl
    // sind, werden weggelassen
    myValues.clear();
    for (int i = 1; i < parts.size(); i++) {
      bool ok = false;
      int value = parts[i].toInt(&ok);
      if (ok) {
        myValues.append(value);
      }
    }

    emit valuesReceived();
  }
}

/**
 * @brief Wird aufgerufen, wenn bei der Verbindung ein Fehler auftritt
 * @param error Art des Fehlers (wird von Qt mitgeliefert)
 */
void ClientModel::onErrorOccurred(QAbstractSocket::SocketError error) {
  // Beendet der Server die Verbindung, meldet das schon das Signal
  // disconnectedFromServer(). Eine zweite Meldung ist nicht nötig
  if (error == QAbstractSocket::RemoteHostClosedError) {
    return;
  }

  if (error == QAbstractSocket::ConnectionRefusedError) {
    emit errorOccurred(
        "Verbindung abgelehnt. Läuft der Server und stimmt der Port?");
    return;
  }

  // Für alle anderen Fehler den (englischen) Fehlertext von Qt verwenden
  emit errorOccurred(mySocket->errorString());
}
