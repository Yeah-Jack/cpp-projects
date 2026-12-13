#include "clientcontroller.h"

/**
 * @brief Verbindet Model, View und Netzwerk
 * @param model Das Model des Clients
 * @param view Die View des Clients
 * @param netzwerk Der Netzwerk Teil des Clients
 */
ClientController::ClientController(ClientModel *model, ClientWidget *view,
                                   NetzwerkClient *netzwerk)
    : model(model), view(view), netzwerk(netzwerk) {  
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
 * @brief Prüft Adresse und Port und baut dann die Verbindung auf
 * @param adresse Der Text aus dem Feld Server Adresse
 * @param portText Der Text aus dem Feld Port
 */
void ClientController::verbinden(const QString &adresse,
                                 const QString &portText) {
  QString server = adresse.trimmed();
  if (server.isEmpty()) {
    view->zeigeFehler(
        "Bitte eine Server Adresse eingeben, zum Beispiel localhost");
    return;
  }

  int port = portText.toInt();
  if (port < 1 || port > 65535) {
    view->zeigeFehler(
        "Bitte als Port eine ganze Zahl von 1 bis 65535 eingeben.");
    return;
  }

  view->zeigeStatus("Verbinde mit " + server + ":" + QString::number(port) +
                    " ...");
  netzwerk->verbinden(server, port);
}

/**
 * @brief Die Verbindung zum Server steht: im Status anzeigen
 */
void ClientController::verbindungSteht() {
  view->zeigeStatus("Verbunden. Warte auf Messwerte vom Server ...");
}

/**
 * @brief Speichert eine empfangene Messreihe im Model und zeigt sie an
 *
 * Ablauf: Netzwerk liefert die Werte -> Model speichert sie und sucht
 * kleinsten und größten Wert -> View zeichnet das Diagramm
 * @param werte Die empfangenen Messwerte
 */
void ClientController::messwerteVerarbeiten(const QList<int> &werte) {
  model->setzeMesswerte(werte);

  // Die View bekommt alles, was sie zum Zeichnen braucht, fertig vom Model
  view->zeigeMesswerte(model->messwerte(), model->kleinsterWert(),
                       model->groessterWert());
  view->zeigeStatus(QString::number(model->anzahl()) + " Messwerte empfangen");
}

/**
 * @brief Zeigt einen Netzwerkfehler an
 * @param meldung Beschreibung des Fehlers
 */
void ClientController::fehlerAnzeigen(const QString &meldung) {
  view->zeigeStatus("Nicht verbunden");
  view->zeigeFehler(meldung);
}
