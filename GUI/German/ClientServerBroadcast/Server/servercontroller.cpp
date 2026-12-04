#include "servercontroller.h"

/**
 * @brief Erstellt den Controller.
 * @param model Das Model des Servers.
 * @param view Die View des Servers.
 */
ServerController::ServerController(ServerModel *model, ServerView *view)
{
  myModel = model;
  myView = view;

  connect(myView, &ServerView::startRequested, this,
          &ServerController::onStartRequested);
  connect(myView, &ServerView::sendRequested, this,
          &ServerController::onSendRequested);

  connect(myModel, &ServerModel::messageReceived, this,
          &ServerController::onMessageReceived);
  connect(myModel, &ServerModel::clientConnected, this,
          &ServerController::onClientConnected);
  connect(myModel, &ServerModel::clientDisconnected, this,
          &ServerController::onClientDisconnected);
  connect(myModel, &ServerModel::clientRejected, this,
          &ServerController::onClientRejected);
}

/**
 * @brief Prüft die Eingaben und startet den Server.
 * @param portText Eingabe "Port".
 * @param maxClientsText Eingabe "Max. Clients".
 */
void ServerController::onStartRequested(const QString &portText,
                                        const QString &maxClientsText) {
  int port = portText.trimmed().toInt();

  if (port < 1 || port > 65535) {
    myView->showError(
        "Ungültiger Port. Bitte eine Zahl von 1 bis 65535 eingeben.");
    return;
  }

  int maxClients = maxClientsText.trimmed().toInt();

  if (maxClients < 1 || maxClients > clientLimit) {
    myView->showError(
        "Ungültige Anzahl bei Max. Clients. Bitte eine Zahl von 1 bis " +
        QString::number(clientLimit) + " eingeben.");
    return;
  }

  if (!myModel->start(port, maxClients)) {
    myView->showError("Der Server konnte nicht gestartet werden:\n" +
                      myModel->errorString());
    return;
  }

  myView->showMessage("[Info] Server läuft auf Port " + QString::number(port) +
                      " und nimmt bis zu " + QString::number(maxClients) +
                      " Clients an.");
}

/**
 * @brief Prüft den eingegebenen Text und schickt ihn an alle Clients.
 * @param text Der eingegebene Text.
 */
void ServerController::onSendRequested(const QString &text)
{
  QString message = text.trimmed();

  if (!myModel->isRunning()) {
    myView->showError("Der Server läuft noch nicht. Bitte zuerst auf Server "
                      "starten klicken.");
    return;
  }

  if (message.isEmpty()) {
    myView->showError("Bitte zuerst einen Text eingeben.");
    return;
  }

  if (myModel->clientCount() == 0) {
    myView->showError(
        "Es ist noch kein Client verbunden. Der Text wurde nicht gesendet.");
    return;
  }

  myModel->sendServerMessage(message);
  myView->showMessage("Ich: " + message);
  myView->clearMessageInput();
}

/**
 * @brief Meldet, dass sich ein neuer Client verbunden hat.
 * @param clientName Name des neuen Clients.
 */
void ServerController::onClientConnected(const QString &clientName)
{
  myView->showMessage("[Info] " + clientName + " hat sich verbunden. " +
                      clientCountText());
}

/**
 * @brief Meldet, dass ein Client die Verbindung getrennt hat.
 * @param clientName Name des Clients.
 */
void ServerController::onClientDisconnected(const QString &clientName)
{
  myView->showMessage("[Info] " + clientName +
                      " hat die Verbindung getrennt. " + clientCountText());
}

/**
 * @brief Zeigt die Nachrichten vom Client an.
 * @param message Die Nachricht mit Absender.
 */
void ServerController::onMessageReceived(const QString &message) {
  myView->showMessage(message);
}

/**
 * @brief Meldet in der View, dass ein Client abgelehnt wurde, weil der Server voll ist.
 */
void ServerController::onClientRejected()
{
  myView->showMessage(
      "[Info] Ein neuer Client wurde abgelehnt, weil der Server voll ist. " +
      clientCountText());
}

/**
 * @brief Erzeugt einen Text, wie viele Clients verbunden sind.
 * @return Text mit der aktuellen und der maximalen Anzahl an Clients.
 */
QString ServerController::clientCountText() const
{
  return "(" + QString::number(myModel->clientCount()) + " von " +
         QString::number(myModel->maxClients()) + " Clients verbunden)";
}
