#include "clientcontroller.h"

/**
 * @class ClientController
 * @brief Controller des Clients: verbindet Model und View
 *
 * Nimmt den Klick auf "Verbinden" entgegen, prüft die Eingaben und gibt
 * alles, was das Model meldet, an die View weiter
 */

/**
 * @brief Erstellt den Controller
 * @param model Das Model des Clients
 * @param view Die View des Clients
 */
ClientController::ClientController(ClientModel *model, ClientView *view) {
  myModel = model;
  myView = view;

  connect(myView, &ClientView::connectRequested, this,
          &ClientController::onConnectRequested);

  connect(myModel, &ClientModel::connectedToServer, this,
          &ClientController::onConnected);
  connect(myModel, &ClientModel::disconnectedFromServer, this,
          &ClientController::onDisconnected);
  connect(myModel, &ClientModel::valuesReceived, this,
          &ClientController::onValuesReceived);
  connect(myModel, &ClientModel::errorOccurred, this,
          &ClientController::onError);
}

/**
 * @brief Prüft die Eingaben und startet die Verbindung zum Server
 * @param host Eingabe "Server Adresse"
 * @param portText Eingabe "Port"
 */
void ClientController::onConnectRequested(const QString &host,
                                          const QString &portText) {
  QString serverAddress = host.trimmed();

  if (serverAddress.isEmpty()) {
    myView->showError("Bitte die Adresse des Servers eingeben.");
    return;
  }

  int port = portText.trimmed().toInt();

  if (port < 1 || port > 65535) {
    myView->showError(
        "Ungültiger Port. Bitte eine Zahl von 1 bis 65535 eingeben.");
    return;
  }

  myView->showMessage("[Info] Verbinden mit " + serverAddress + ", Port " +
                      QString::number(port));
  myModel->connectToServer(serverAddress, port);
}

/**
 * @brief Meldet in der View, dass die Verbindung zum Server hergestellt ist
 */
void ClientController::onConnected() {
  myView->showMessage(
      "[Info] Verbindung zum Server hergestellt. Warte auf Messwerte ...");
}

/**
 * @brief Meldet in der View, dass die Verbindung getrennt wurde
 */
void ClientController::onDisconnected() {
  myView->showMessage("[Info] Verbindung zum Server getrennt.");
}

/**
 * @brief Zeigt eine neu empfangene Messreihe an
 *
 * Das Model hat die Werte schon gespeichert und kennt den kleinsten und
 * größten Wert. Die View bekommt alles, was sie zum Zeichnen braucht
 */
void ClientController::onValuesReceived() {
  QList<int> values = myModel->values();

  myView->showValues(values, myModel->minValue(), myModel->maxValue());
  myView->showMessage("[Info] " + QString::number(values.size()) +
                      " Messwerte empfangen.");
}

/**
 * @brief Zeigt einen Netzwerkfehler an
 * @param errorText Beschreibung des Fehlers
 */
void ClientController::onError(const QString &errorText) {
  myView->showError(errorText);
}
