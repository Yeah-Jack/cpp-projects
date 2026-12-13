#include "servercontroller.h"

/**
 * @brief Erstellt den Controller und verbindet die Signale
 * @param model Das Model des Servers
 * @param view Die View des Servers
 */
ServerController::ServerController(ServerModel *model, ServerView *view) {
  myModel = model;
  myView = view;

  connect(myView, &ServerView::startRequested, this,
          &ServerController::onStartRequested);
  connect(myView, &ServerView::clearRequested, this,
          &ServerController::onClearRequested);

  connect(myModel, &ServerModel::stationConnected, this,
          &ServerController::onStationConnected);
  connect(myModel, &ServerModel::stationDisconnected, this,
          &ServerController::onStationDisconnected);
  connect(myModel, &ServerModel::stationRejected, this,
          &ServerController::onStationRejected);
  connect(myModel, &ServerModel::valuesReceived, this,
          &ServerController::onValuesReceived);
  connect(myModel, &ServerModel::invalidMessage, this,
          &ServerController::onInvalidMessage);
}

/**
 * @brief Prüft den eingegebenen Port und startet den Server
 * @param portText Eingabe "Port"
 */
void ServerController::onStartRequested(const QString &portText) {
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
    myView->showError("Der Server konnte nicht gestartet werden: " +
                      myModel->errorString());
    return;
  }

  myView->showMessage("[Info] Server läuft auf Port " + QString::number(port) +
                      ". Warte auf die Messstation ...");
}

/**
 * @brief Löscht alle Messwerte und leert das Diagramm
 */
void ServerController::onClearRequested() {
  myModel->clearValues();
  updateValues();
  myView->showMessage("[Info] Diagramm geleert.");
}

/**
 * @brief Meldet, dass sich die Messstation verbunden hat
 */
void ServerController::onStationConnected() {
  myView->showMessage("[Info] Messstation verbunden. Warte auf Messwerte ...");
}

/**
 * @brief Meldet, dass die Messstation die Verbindung getrennt hat
 */
void ServerController::onStationDisconnected() {
  myView->showMessage("[Info] Die Messstation hat die Verbindung getrennt.");
}

/**
 * @brief Meldet, dass eine weitere Messstation abgelehnt wurde
 */
void ServerController::onStationRejected() {
  myView->showError("Eine zweite Messstation wollte sich verbinden und wurde "
                    "abgelehnt. Es ist nur eine Messstation erlaubt.");
}

/**
 * @brief Zeigt neu empfangene Messwerte an
 * @param count Anzahl der neuen Werte
 */
void ServerController::onValuesReceived(int count) {
  updateValues();
  myView->showMessage("[Messwert] " + QString::number(count) +
                      " Wert(e) empfangen, aktuell " +
                      QString::number(myModel->lastValue()) + " °C");
}

/**
 * @brief Meldet eine Nachricht, die nicht zum Protokoll passt
 * @param line Die empfangene Zeile
 * @param reason Der Grund, warum die Zeile abgelehnt wurde
 */
void ServerController::onInvalidMessage(const QString &line,
                                        const QString &reason) {
  myView->showError("Nachricht \"" + line + "\" abgelehnt: " + reason);
}

/**
 * @brief Holt die Werte aus dem Model und gibt sie an die View
 */
void ServerController::updateValues() {
  myView
      ->showValues(myModel->values(), myModel->minValue(), myModel->maxValue());
}
