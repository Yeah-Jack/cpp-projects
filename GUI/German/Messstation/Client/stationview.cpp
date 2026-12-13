#include "stationview.h"
#include "ui_stationview.h"

/**
 * @brief Erstellt die Oberfläche und verbindet die Buttons
 * @param parent Das Eltern-Widget
 */
StationView::StationView(QWidget *parent)
    : QWidget(parent), ui(new Ui::StationView) {
  ui->setupUi(this);

  connect(ui->btnConnect, &QPushButton::clicked, this,
          &StationView::onConnectClicked);
  connect(ui->btnDisconnect, &QPushButton::clicked, this,
          &StationView::onDisconnectClicked);
  connect(ui->btnStartMeasuring, &QPushButton::clicked, this,
          &StationView::onStartClicked);
  connect(ui->btnStopMeasuring, &QPushButton::clicked, this,
          &StationView::onStopClicked);
  connect(ui->btnSendValue, &QPushButton::clicked, this,
          &StationView::onSendValueClicked);
}

/**
 * @brief Löscht die Oberfläche
 */
StationView::~StationView() { delete ui; }

/**
 * @brief Hängt eine Zeile an die Meldungen an
 * @param message Die anzuzeigende Zeile
 */
void StationView::showMessage(const QString &message) {
  ui->edtMessages->appendPlainText(message);
}

/**
 * @brief Zeigt eine Fehlermeldung an
 * @param message Der Fehlertext
 */
void StationView::showError(const QString &message) {
  ui->edtMessages->appendPlainText("[Fehler] " + message);
}

/**
 * @brief Reicht einen Klick auf "Verbinden" an den Controller weiter
 */
void StationView::onConnectClicked() {
  emit connectRequested(ui->edtHost->text(), ui->edtPort->text());
}

/**
 * @brief Reicht einen Klick auf "Trennen" an den Controller weiter
 */
void StationView::onDisconnectClicked() { emit disconnectRequested(); }

/**
 * @brief Reicht einen Klick auf "Messung starten" an den Controller weiter
 */
void StationView::onStartClicked() { emit startRequested(); }

/**
 * @brief Reicht einen Klick auf "Messung stoppen" an den Controller weiter
 */
void StationView::onStopClicked() { emit stopRequested(); }

/**
 * @brief Reicht einen Klick auf "Wert senden" an den Controller weiter
 */
void StationView::onSendValueClicked() {
  emit sendValueRequested(ui->edtValue->text());
}
