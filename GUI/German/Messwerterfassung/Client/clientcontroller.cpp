#include "clientcontroller.h"

/**
 * @brief Merkt sich die drei Teile und verbindet ihre Signale mit den Slots.
 * @param model Speichert die empfangenen Messwerte.
 * @param view Das Fenster des Clients.
 * @param netzwerk Der Netzwerk-Teil (TCP-Verbindung zum Server).
 */
ClientController::ClientController(ClientModel *model, ClientWidget *view,
                                   NetzwerkClient *netzwerk)
    : model(model), view(view), netzwerk(netzwerk) {
  // Die Zeile mit dem Doppelpunkt heißt Initialisierungsliste.
  // model(model) bedeutet: Das Attribut "model" der Klasse bekommt den Wert
  // des Parameters "model". Genauso für view und netzwerk.

  // connect(Sender, Signal, Empfänger, Slot):
  // Wenn der Sender das Signal auslöst, ruft Qt beim Empfänger den Slot auf.
  connect(view, &ClientWidget::verbindenGeklickt, this,
          &ClientController::verbinden);
  connect(netzwerk, &NetzwerkClient::verbunden, this,
          &ClientController::verbindungSteht);
  connect(netzwerk, &NetzwerkClient::messwerteEmpfangen, this,
          &ClientController::messwerteVerarbeiten);
  connect(netzwerk, &NetzwerkClient::fehler, this,
          &ClientController::fehlerAnzeigen);
}

/**
 * @brief Prüft Adresse und Port und baut dann die Verbindung auf.
 *
 * Fängt Eingabefehler ab: eine leere Adresse oder ein Port, der keine
 * ganze Zahl von 1 bis 65535 ist, führen zu einer Fehlermeldung.
 * @param adresse Der Text aus dem Feld "Server-Adresse".
 * @param portText Der Text aus dem Feld "Port".
 */
void ClientController::verbinden(const QString &adresse, const QString &portText) {
  QString server = adresse
                       .trimmed(); // Leerzeichen am Anfang und Ende entfernen
  if (server.isEmpty()) {
    view->zeigeFehler(
        "Bitte eine Server-Adresse eingeben, zum Beispiel 127.0.0.1.");
    return;
  }

  // toInt() wandelt den Text in eine Zahl um. In "ok" steht danach,
  // ob das geklappt hat (bei "abc" ist ok false).
  bool ok = false;
  int port = portText.toInt(&ok);
  if (!ok || port < 1 || port > 65535) {
    view->zeigeFehler(
        "Bitte als Port eine ganze Zahl von 1 bis 65535 eingeben.");
    return;
  }

  view->zeigeStatus("Verbinde mit " + server + ":" + QString::number(port) +
                    " ...");
  netzwerk->verbinden(server, port);
}

/**
 * @brief Die Verbindung zum Server steht: im Status anzeigen.
 */
void ClientController::verbindungSteht() {
  view->zeigeStatus("Verbunden. Warte auf Messwerte vom Server ...");
}

/**
 * @brief Speichert eine empfangene Messreihe im Model und zeigt sie an.
 *
 * Ablauf: Netzwerk liefert die Werte -> Model speichert sie und sucht
 * kleinsten und größten Wert -> View zeichnet das Diagramm.
 * @param werte Die empfangenen Messwerte.
 */
void ClientController::messwerteVerarbeiten(const QList<int> &werte) {
  model->setzeMesswerte(werte);

  // Die View bekommt alles, was sie zum Zeichnen braucht, fertig vom Model
  view->zeigeMesswerte(model->messwerte(), model->kleinsterWert(),
                       model->groessterWert());
  view->zeigeStatus(QString::number(model->anzahl()) + " Messwerte empfangen");
}

/**
 * @brief Zeigt einen Netzwerkfehler an.
 * @param meldung Beschreibung des Fehlers.
 */
void ClientController::fehlerAnzeigen(const QString &meldung) {
  view->zeigeStatus("Nicht verbunden");
  view->zeigeFehler(meldung);
}
