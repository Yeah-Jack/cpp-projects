#include "servercontroller.h"

/**
 * @class ServerController
 * @brief Controller des Servers: verbindet Model und View
 *
 * Nimmt die Klicks aus der View entgegen, prüft die Eingaben, ruft das Model
 * auf und schreibt das Ergebnis in die View
 */

/**
 * @brief Erstellt den Controller
 * @param model Das Model des Servers
 * @param view Die View des Servers
 */
ServerController::ServerController(ServerModel *model, ServerView *view) {
  myModel = model;
  myView = view;

  connect(myView, &ServerView::startRequested, this,
          &ServerController::onStartRequested);
  connect(myView, &ServerView::fixedValuesRequested, this,
          &ServerController::onFixedValuesRequested);
  connect(myView, &ServerView::randomValuesRequested, this,
          &ServerController::onRandomValuesRequested);

  connect(myModel, &ServerModel::clientConnected, this,
          &ServerController::onClientConnected);
  connect(myModel, &ServerModel::clientDisconnected, this,
          &ServerController::onClientDisconnected);
}

/**
 * @brief Prüft den eingegebenen Port und startet den Server
 * @param portText Eingabe "Port"
 */
void ServerController::onStartRequested(const QString &portText) {
  // toInt() liefert 0, wenn der Text keine Zahl ist. Das fängt die
  // Prüfung auf 1 bis 65535 gleich mit ab
  int port = portText.trimmed().toInt();

  if (port < 1 || port > 65535) {
    myView->showError(
        "Ungültiger Port. Bitte eine Zahl von 1 bis 65535 eingeben.");
    return;
  }

  if (myModel->isRunning()) {
    myView->showError("Der Server läuft bereits.");
    return;
  }

  if (!myModel->start(port)) {
    myView->showError("Der Server konnte nicht gestartet werden:\n" +
                      myModel->errorString());
    return;
  }

  myView->showMessage("[Info] Server läuft auf Port " + QString::number(port) +
                      ". Warte auf Clients ...");
}

/**
 * @brief Holt die 100 festen Werte aus dem Model und verschickt sie
 */
void ServerController::onFixedValuesRequested() {
  sendValues(myModel->fixedValues());
}

/**
 * @brief Lässt das Model Zufallswerte erzeugen und verschickt sie
 */
void ServerController::onRandomValuesRequested() {
  sendValues(myModel->randomValues());
}

/**
 * @brief Meldet, dass sich ein neuer Client verbunden hat
 */
void ServerController::onClientConnected() {
  myView->showMessage("[Info] Ein Client hat sich verbunden. " +
                      clientCountText());
}

/**
 * @brief Meldet, dass ein Client die Verbindung getrennt hat
 */
void ServerController::onClientDisconnected() {
  myView->showMessage("[Info] Ein Client hat die Verbindung getrennt. " +
                      clientCountText());
}

/**
 * @brief Prüft, ob gesendet werden kann, und schickt die Messwerte an alle
 * Clients
 * @param values Die Messwerte, die verschickt werden
 */
void ServerController::sendValues(const QList<int> &values) {
  if (!myModel->isRunning()) {
    myView->showError("Der Server läuft noch nicht. Bitte zuerst auf Server "
                      "starten klicken.");
    return;
  }

  if (myModel->clientCount() == 0) {
    myView->showError(
        "Es ist noch kein Client verbunden. Es wurde nichts gesendet.");
    return;
  }

  myModel->sendValues(values);
  myView->showMessage("[Info] " + QString::number(values.size()) +
                      " Werte an " + QString::number(myModel->clientCount()) +
                      " Client(s) gesendet.");
}

/**
 * @brief Erzeugt einen Text, wie viele Clients verbunden sind
 * @return Text mit der aktuellen Anzahl an Clients
 */
QString ServerController::clientCountText() const {
  return "(Verbundene Clients: " + QString::number(myModel->clientCount()) +
         ")";
}
