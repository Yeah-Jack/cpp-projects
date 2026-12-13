#include "clientview.h"
#include "ui_clientview.h"

/**
 * @brief Erstellt die Oberfläche und verbindet den Button
 * @param parent Das Eltern-Widget
 */
ClientView::ClientView(QWidget *parent)
    : QWidget(parent), ui(new Ui::ClientView) {
  ui->setupUi(this);

  connect(ui->btnConnectServer, &QPushButton::clicked, this,
          &ClientView::onConnectClicked);
}

/**
 * @brief Löscht die Oberfläche
 */
ClientView::~ClientView() { delete ui; }

/**
 * @brief Hängt eine Zeile an die Meldungen an
 * @param message Die anzuzeigende Zeile
 */
void ClientView::showMessage(const QString &message) {
  ui->edtMessages->appendPlainText(message);
}

/**
 * @brief Zeigt eine Fehlermeldung an
 * @param message Der Fehlertext
 */
void ClientView::showError(const QString &message) {
  ui->edtMessages->appendPlainText("[Fehler] " + message);
}

/**
 * @brief Gibt eine Messreihe an das Diagramm weiter
 * @param values Die anzuzeigenden Messwerte
 * @param minValue Der kleinste Messwert
 * @param maxValue Der größte Messwert
 */
void ClientView::showValues(const QList<int> &values, int minValue,
                            int maxValue) {
  ui->chartWidget->setValues(values, minValue, maxValue);
}

/**
 * @brief Reicht einen Klick auf "Verbinden" an den Controller weiter
 */
void ClientView::onConnectClicked() {
  emit connectRequested(ui->edtHost->text(), ui->edtPort->text());
}
