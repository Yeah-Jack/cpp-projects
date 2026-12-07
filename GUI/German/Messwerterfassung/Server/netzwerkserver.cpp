#include "netzwerkserver.h"

/**
 * @brief Legt den QTcpServer an und verbindet sein Signal für neue Clients.
 * @param parent Eltern-Objekt (Qt löscht Kind-Objekte automatisch mit).
 */
NetzwerkServer::NetzwerkServer(QObject *parent) : QObject(parent) {
    // "this" als Eltern-Objekt: Der QTcpServer wird automatisch mit gelöscht.
    server = new QTcpServer(this);

    // Jedes Mal, wenn sich ein Client verbindet, sendet QTcpServer das
    // Signal "newConnection". Dann soll neueVerbindung() aufgerufen werden.
    connect(server, &QTcpServer::newConnection, this, &NetzwerkServer::neueVerbindung);
}

/**
 * @brief Startet den Server: Ab jetzt wartet er auf Clients.
 * @param port Portnummer (1 bis 65535), auf der gewartet wird.
 * @return true, wenn der Start geklappt hat, sonst false.
 */
bool NetzwerkServer::starten(int port) {
    // QHostAddress::Any: Verbindungen über alle Netzwerkkarten annehmen,
    // also vom eigenen PC (127.0.0.1) und von anderen PCs im Netz.
    return server->listen(QHostAddress::Any, port);
}

/**
 * @brief Liefert eine verständliche Beschreibung des letzten Fehlers.
 * @return Fehlertext für den Benutzer.
 */
QString NetzwerkServer::fehlerText() {
    if (server->serverError() == QAbstractSocket::AddressInUseError) {
        return "Der Port ist schon belegt (läuft der Server vielleicht schon?). "
               "Bitte einen anderen Port wählen.";
    }
    // Für alle anderen Fehler den (englischen) Fehlertext von Qt verwenden
    return server->errorString();
}

/**
 * @brief Liefert die Anzahl der Clients, die gerade verbunden sind.
 * @return Anzahl der verbundenen Clients.
 */
int NetzwerkServer::anzahlClients() {
    return clients.size();
}

/**
 * @brief Schickt eine Messreihe an alle verbundenen Clients (Broadcast).
 * @param werte Die Messwerte, die verschickt werden.
 */
void NetzwerkServer::sendeAnAlle(const QList<int> &werte) {
    QByteArray nachricht = nachrichtErstellen(werte);

    for (int i = 0; i < clients.size(); i++) {
        clients[i]->write(nachricht);
    }
}

/**
 * @brief Wird aufgerufen, wenn sich ein neuer Client verbindet.
 *
 * Nimmt die Verbindung an, speichert den Socket des Clients in der Liste
 * und meldet über das Signal clientVerbunden(), dass ein Client dazukam.
 */
void NetzwerkServer::neueVerbindung() {
    // Es können mehrere Clients gleichzeitig warten, daher die Schleife
    while (server->hasPendingConnections()) {
        QTcpSocket *client = server->nextPendingConnection();
        clients.append(client);

        // Wenn sich dieser Client später trennt, soll verbindungBeendet() laufen
        connect(client, &QTcpSocket::disconnected, this, &NetzwerkServer::verbindungBeendet);

        emit clientVerbunden();
    }
}

/**
 * @brief Wird aufgerufen, wenn ein Client die Verbindung beendet hat.
 *
 * Entfernt alle Clients, die nicht mehr verbunden sind, aus der Liste
 * und gibt ihren Speicher frei.
 */
void NetzwerkServer::verbindungBeendet() {
    // Statt herauszufinden, WELCHER Client sich getrennt hat, gehen wir
    // einfach die ganze Liste durch und prüfen jeden Client: Ist er nicht
    // mehr verbunden (ConnectedState), fliegt er raus.
    //
    // Die Schleife läuft rückwärts, von hinten nach vorne. Grund: Wird ein
    // Eintrag entfernt, rücken alle Einträge dahinter eine Stelle nach vorne.
    // Bei einer Vorwärts-Schleife würde man dadurch einen Eintrag überspringen.
    for (int i = clients.size() - 1; i >= 0; i--) {
        if (clients[i]->state() != QAbstractSocket::ConnectedState) {
            // deleteLater() statt delete: Qt löscht den Socket erst, wenn dieses
            // Signal fertig abgearbeitet ist. So empfiehlt es die Qt-Dokumentation.
            clients[i]->deleteLater();
            clients.removeAt(i);
        }
    }

    emit clientGetrennt();
}

/**
 * @brief Baut aus den Messwerten eine Nachricht nach unserem Protokoll.
 *
 * Beispiel: Aus den Werten 18, 19, 21 wird der Text MESSWERTE;18;19;21
 * mit einem Zeilenumbruch am Ende.
 * @param werte Die Messwerte.
 * @return Die fertige Nachricht als Bytes, bereit zum Senden.
 */
QByteArray NetzwerkServer::nachrichtErstellen(const QList<int> &werte) {
    QString nachricht = "MESSWERTE";
    for (int i = 0; i < werte.size(); i++) {
        nachricht += ";" + QString::number(werte[i]);
    }
    // Das Zeilenende zeigt dem Client: Die Nachricht ist vollständig.
    nachricht += "\n";

    // Über das Netzwerk werden Bytes verschickt, deshalb in UTF-8 umwandeln
    return nachricht.toUtf8();
}
