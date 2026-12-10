#include "clientcontroller.h"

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
  connect(myView, &ClientView::sendRequested, this,
          &ClientController::onSendRequested);

  connect(myModel, &ClientModel::connectedToServer, this,
          &ClientController::onConnected);
  connect(myModel, &ClientModel::disconnectedFromServer, this,
          &ClientController::onDisconnected);
  connect(myModel, &ClientModel::messageReceived, this,
          &ClientController::onMessageReceived);
  connect(myModel, &ClientModel::errorOccurred, this,
          &ClientController::onError);
}

/**
 * @brief Prüft die Eingaben und startet die Verbindung zum Server
 * @param host Eingabe "Server"
 * @param portText Eingabe "Port"
 */
void ClientController::onConnectRequested(const QString &host,
                                          const QString &portText) {
  QString serverAddress = host.trimmed();

  if (serverAddress.isEmpty()) {
    myView->showError("Bitte die Adresse des Servers eingeben");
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
 * @brief Prüft den eingegebenen Text und schickt ihn an den Server
 * @param text Der eingegebene Text
 */
void ClientController::onSendRequested(const QString &text) {
  QString message = text.trimmed();

  if (!myModel->isConnected()) {
    myView->showError(
        "Keine Verbindung zum Server. Bitte auf Verbinden klicken.");
    return;
  }

  if (message.isEmpty()) {
    myView->showError("Bitte einen Text eingeben.");
    return;
  }

  myModel->sendMessage(message);
  myView->showMessage("Ich: " + message);
  myView->clearMessageInput();
}

/**
 * @brief Meldet in der View, dass die Verbindung zum Server hergestellt ist
 */
void ClientController::onConnected() {
  myView->showMessage("[Info] Verbindung zum Server hergestellt.");
}

/**
 * @brief Meldet in der View, dass die Verbindung getrennt wurde
 */
void ClientController::onDisconnected() {
  myView->showMessage("[Info] Verbindung zum Server getrennt.");
}

/**
 * @brief Zeigt die Nachrichten vom Server an
 * @param message Die Nachricht mit Absender
 */
void ClientController::onMessageReceived(const QString &message) {
  myView->showMessage(message);
}

/**
 * @brief Zeigt Fehler an (hoffentlich keine)
 * @param errorText Beschreibung des Fehlers
 */
void ClientController::onError(const QString &errorText) {
  myView->showMessage("[Fehler] " + errorText);
}
