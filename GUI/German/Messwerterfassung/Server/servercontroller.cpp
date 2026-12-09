#include "servercontroller.h"

/**
 * @brief Merkt sich die drei Teile und verbindet ihre Signale mit den Slots
 * @param model Liefert die Messwerte
 * @param view Das Fenster des Servers
 * @param netzwerk Der Netzwerk-Teil (TCP-Server)
 */
ServerController::ServerController(MesswertModel *model, ServerWidget *view,
                                   NetzwerkServer *netzwerk)
    : model(model), view(view), netzwerk(netzwerk) {
  // Die Zeile mit dem Doppelpunkt heißt Initialisierungsliste
  // model(model) bedeutet: Das Attribut "model" der Klasse bekommt den Wert
  // des Parameters "model". Genauso für view und netzwerk

  // connect(Sender, Signal, Empfänger, Slot):
  // Wenn der Sender das Signal auslöst, ruft Qt beim Empfänger den Slot auf
  connect(view, &ServerWidget::startenGeklickt, this,
          &ServerController::serverStarten);
  connect(view, &ServerWidget::festeWerteGeklickt, this,
          &ServerController::festeWerteSenden);
  connect(view, &ServerWidget::zufallsWerteGeklickt, this,
          &ServerController::zufallsWerteSenden);
  connect(netzwerk, &NetzwerkServer::clientVerbunden, this,
          &ServerController::clientVerbunden);
  connect(netzwerk, &NetzwerkServer::clientGetrennt, this,
          &ServerController::clientGetrennt);

  view->zeigeAnzahlClients(0);
  view->zeigeMeldung("Bitte Port eingeben und \"Server starten\" klicken.");
}

/**
 * @brief Prüft den eingegebenen Port und startet den Server
 *
 * Fängt Eingabefehler ab: Text statt Zahl, ein leeres Feld oder eine Zahl
 * außerhalb von 1 bis 65535 führen zu einer Fehlermeldung
 * @param portText Der Text aus dem Port-Eingabefeld
 */
void ServerController::serverStarten(const QString &portText) {
  // toInt() wandelt den Text in eine Zahl um. In "ok" steht danach,
  // ob das geklappt hat (bei "abc" ist ok false)
  bool ok = false;
  int port = portText.toInt(&ok);

  if (!ok || port < 1 || port > 65535) {
    view->zeigeFehler(
        "Bitte als Port eine ganze Zahl von 1 bis 65535 eingeben.");
    return;
  }

  if (!netzwerk->starten(port)) {
    view->zeigeFehler("Der Server konnte nicht gestartet werden.\n" +
                      netzwerk->fehlerText());
    return;
  }

  view->zeigeServerGestartet();
  view->zeigeMeldung("Server läuft auf Port " + QString::number(port) +
                     ". Warte auf Clients ...");
}

/**
 * @brief Holt die 100 festen Werte aus dem Model und verschickt sie
 */
void ServerController::festeWerteSenden() { senden(model->festeWerte()); }

/**
 * @brief Lässt das Model eine Zufallsreihe erzeugen und verschickt sie
 */
void ServerController::zufallsWerteSenden() { senden(model->zufallsWerte()); }

/**
 * @brief Zeigt an, dass sich ein neuer Client verbunden hat
 */
void ServerController::clientVerbunden() {
  view->zeigeAnzahlClients(netzwerk->anzahlClients());
  view->zeigeMeldung("Ein Client hat sich verbunden.");
}

/**
 * @brief Zeigt an, dass ein Client die Verbindung beendet hat
 */
void ServerController::clientGetrennt() {
  view->zeigeAnzahlClients(netzwerk->anzahlClients());
  view->zeigeMeldung("Ein Client hat die Verbindung beendet.");
}

/**
 * @brief Schickt eine Messreihe an alle Clients und meldet das Ergebnis
 *
 * Ist kein Client verbunden, wird nichts geschickt, sondern nur ein
 * Hinweis angezeigt
 * @param werte Die Messreihe, die verschickt werden soll
 */
void ServerController::senden(const QList<int> &werte) {
  if (netzwerk->anzahlClients() == 0) {
    view->zeigeMeldung("Kein Client verbunden, es wurde nichts gesendet.");
    return;
  }

  netzwerk->sendeAnAlle(werte);
  view->zeigeMeldung(QString::number(werte.size()) + " Werte an " +
                     QString::number(netzwerk->anzahlClients()) +
                     " Client(s) gesendet.");
}
