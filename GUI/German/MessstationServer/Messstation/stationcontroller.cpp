#include "stationcontroller.h"

/**
 * @brief Erstellt den Controller und verbindet die Signale
 * @param model Das Model der Messstation
 * @param view Die View der Messstation
 */
StationController::StationController(StationModel *model, StationView *view) {
  myModel = model;
  myView = view;

  connect(myView, &StationView::connectRequested, this,
          &StationController::onConnectRequested);
  connect(myView, &StationView::disconnectRequested, this,
          &StationController::onDisconnectRequested);
  connect(myView, &StationView::startRequested, this,
          &StationController::onStartRequested);
  connect(myView, &StationView::stopRequested, this,
          &StationController::onStopRequested);
  connect(myView, &StationView::sendValueRequested, this,
          &StationController::onSendValueRequested);

  connect(myModel, &StationModel::connectedToServer, this,
          &StationController::onConnected);
  connect(myModel, &StationModel::disconnectedFromServer, this,
          &StationController::onDisconnected);
  connect(myModel, &StationModel::valueSent, this,
          &StationController::onValueSent);
  connect(myModel, &StationModel::errorOccurred, this,
          &StationController::onError);
}

/**
 * @brief Prüft die Eingaben und startet die Verbindung zum Server
 * @param host Eingabe "Server Adresse"
 * @param portText Eingabe "Port"
 */
void StationController::onConnectRequested(const QString &host,
                                           const QString &portText) {
  if (myModel->isConnected()) {
    myView->showError("Die Messstation ist bereits verbunden.");
    return;
  }

  QString serverAddress = host.trimmed();
  if (serverAddress.isEmpty()) {
    myView->showError("Bitte gib die Adresse des Servers ein.");
    return;
  }

  int port = portText.trimmed().toInt();
  if (port < 1 || port > 65535) {
    myView->showError(
        "Ungültiger Port. Bitte gib eine Zahl von 1 bis 65535 ein.");
    return;
  }

  myView->showMessage("[Info] Verbinden mit " + serverAddress + ", Port " +
                      QString::number(port) + " ...");
  myModel->connectToServer(serverAddress, port);
}

/**
 * @brief Trennt die Verbindung zum Server
 */
void StationController::onDisconnectRequested() {
  if (!myModel->isConnected()) {
    myView->showError("Die Messstation ist nicht verbunden.");
    return;
  }

  myModel->disconnectFromServer();
}

/**
 * @brief Startet die Messung, wenn eine Verbindung besteht
 */
void StationController::onStartRequested() {
  if (!myModel->isConnected()) {
    myView->showError("Bitte zuerst mit dem Server verbinden.");
    return;
  }

  if (myModel->isMeasuring()) {
    myView->showError("Die Messung läuft bereits.");
    return;
  }

  myModel->startMeasuring();
  myView->showMessage(
      "[Info] Messung gestartet: Ein Wert pro Sekunde wird geschickt.");
}

/**
 * @brief Stoppt die Messung
 */
void StationController::onStopRequested() {
  if (!myModel->isMeasuring()) {
    myView->showError("Die Messung läuft gerade nicht.");
    return;
  }

  myModel->stopMeasuring();
  myView->showMessage("[Info] Messung gestoppt.");
}

/**
 * @brief Prüft den eingegebenen Wert und schickt ihn an den Server
 * @param valueText Eingabe "Wert"
 */
void StationController::onSendValueRequested(const QString &valueText) {
  if (!myModel->isConnected()) {
    myView->showError("Bitte zuerst mit dem Server verbinden.");
    return;
  }

  int value = valueText.trimmed().toInt();

  myModel->sendValue(value);
}

/**
 * @brief Meldet, dass die Verbindung zum Server hergestellt ist
 */
void StationController::onConnected() {
  myView->showMessage("[Info] Verbunden. Jetzt die Messung starten oder einen "
                      "Wert senden.");
}

/**
 * @brief Meldet, dass die Verbindung getrennt wurde
 */
void StationController::onDisconnected() {
  myView->showMessage("[Info] Verbindung zum Server getrennt.");
}

/**
 * @brief Zeigt die gesendete Nachricht an
 * @param value Der gesendete Messwert
 */
void StationController::onValueSent(int value) {
  myView->showMessage("[Gesendet] MESSWERTE;" + QString::number(value));
}

/**
 * @brief Zeigt einen Netzwerkfehler an
 * @param errorText Beschreibung des Fehlers
 */
void StationController::onError(const QString &errorText) {
  myView->showError(errorText);
}
