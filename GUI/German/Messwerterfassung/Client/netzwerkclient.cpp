#include "netzwerkclient.h"

/**
 * @brief Legt den Socket an und verbindet seine Signale.
 * @param parent Eltern-Objekt (Qt löscht Kind-Objekte automatisch mit).
 */
NetzwerkClient::NetzwerkClient(QObject *parent) : QObject(parent) {
  socket = new QTcpSocket(this);

  // Ein Signal kann man direkt an ein eigenes Signal weiterleiten:
  // Meldet der Socket "connected", sendet diese Klasse "verbunden".
  connect(socket, &QTcpSocket::connected, this, &NetzwerkClient::verbunden);

  // Neue Daten sind angekommen bzw. ein Fehler ist aufgetreten
  connect(socket, &QTcpSocket::readyRead, this, &NetzwerkClient::datenLesen);
  connect(socket, &QTcpSocket::errorOccurred, this,
          &NetzwerkClient::socketFehler);
}

/**
 * @brief Startet den Verbindungsaufbau zum Server.
 *
 * Die Methode wartet nicht, bis die Verbindung steht. Das Ergebnis kommt
 * später über das Signal verbunden() oder fehler().
 * @param adresse IP-Adresse oder Name des Servers, z. B. "127.0.0.1".
 * @param port Portnummer des Servers.
 */
void NetzwerkClient::verbinden(const QString &adresse, int port) {
  socket->abort(); // eine eventuell noch bestehende alte Verbindung beenden
  socket->connectToHost(adresse, port);
}

/**
 * @brief Liest alle vollständig angekommenen Zeilen und holt die Messwerte heraus.
 *
 * Wird aufgerufen, sobald neue Daten angekommen sind (Signal readyRead).
 * Zeilen, die nicht mit MESSWERTE beginnen, werden ignoriert.
 */
void NetzwerkClient::datenLesen() {
  // TCP liefert einen fortlaufenden Datenstrom. Eine lange Nachricht kann
  // in mehreren Stücken ankommen. Deshalb werden nur vollständige Zeilen
  // gelesen: canReadLine() ist erst true, wenn der Zeilenumbruch da ist.
  while (socket->canReadLine()) {
    QString zeile = QString::fromUtf8(socket->readLine()).trimmed();

    // Aus "MESSWERTE;18;19" werden die Teile "MESSWERTE", "18" und "19"
    QStringList teile = zeile.split(';');

    // Passt die Zeile nicht zum Protokoll, wird sie übersprungen.
    // "continue" springt sofort zum nächsten Durchlauf der Schleife.
    if (teile[0] != "MESSWERTE") {
      continue;
    }

    // Alle Teile ab Nummer 1 in Zahlen umwandeln. Teile, die keine
    // Zahl sind, werden einfach weggelassen.
    QList<int> werte;
    for (int i = 1; i < teile.size(); i++) {
      bool ok = false;
      int wert = teile[i].toInt(&ok);
      if (ok) {
        werte.append(wert);
      }
    }

    emit messwerteEmpfangen(werte);
  }
}

/**
 * @brief Übersetzt einen Socket-Fehler in eine verständliche Meldung.
 * @param fehlerArt Art des Fehlers (wird von Qt mitgeliefert).
 */
void NetzwerkClient::socketFehler(QAbstractSocket::SocketError fehlerArt) {
  if (fehlerArt == QAbstractSocket::RemoteHostClosedError) {
    emit fehler("Der Server hat die Verbindung beendet.");
  } else if (fehlerArt == QAbstractSocket::ConnectionRefusedError) {
    emit fehler("Verbindung abgelehnt. Läuft der Server und stimmt der Port?");
  } else {
    // Für alle anderen Fehler den (englischen) Fehlertext von Qt verwenden
    emit fehler("Netzwerkfehler: " + socket->errorString());
  }
}
