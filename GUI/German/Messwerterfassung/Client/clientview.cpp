#include "clientview.h"
#include "ui_clientview.h"

/**
 * @class ClientView
 * @brief View des Clients: das Fenster aus clientview.ui
 *
 * Zeigt Meldungen und das Diagramm an. Der Klick auf "Verbinden" wird nur
 * als Signal an den Controller weitergegeben
 */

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
 * @param minValue Der kleinste Messwert (kommt unten an den Rahmen)
 * @param maxValue Der größte Messwert (kommt oben an den Rahmen)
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
