#include "serverview.h"
#include "ui_serverview.h"

/**
 * @brief Erstellt die Oberfläche und verbindet die Buttons
 * @param parent Das Eltern-Widget
 */
ServerView::ServerView(QWidget *parent)
    : QWidget(parent), ui(new Ui::ServerView) {
  ui->setupUi(this);

  connect(ui->btnStartServer, &QPushButton::clicked, this,
          &ServerView::onStartClicked);
  connect(ui->btnClearChart, &QPushButton::clicked, this,
          &ServerView::onClearClicked);
}

/**
 * @brief Löscht die Oberfläche
 */
ServerView::~ServerView() { delete ui; }

/**
 * @brief Hängt eine Zeile an die Meldungen an
 * @param message Die anzuzeigende Zeile
 */
void ServerView::showMessage(const QString &message) {
  ui->edtMessages->appendPlainText(message);
}

/**
 * @brief Zeigt eine Fehlermeldung an
 * @param message Der Fehlertext
 */
void ServerView::showError(const QString &message) {
  ui->edtMessages->appendPlainText("[Fehler] " + message);
}

/**
 * @brief Zeigt die Messwerte an
 * @param values Die anzuzeigenden Messwerte
 * @param minValue Der kleinste Messwert
 * @param maxValue Der größte Messwert
 * @param lastValue Der neueste Messwert
 */
void ServerView::showValues(
    const QList<int> &values, int minValue, int maxValue) {
  ui->chartWidget->setValues(values, minValue, maxValue);
}

/**
 * @brief Reicht einen Klick auf "Server starten" an den Controller weiter
 */
void ServerView::onStartClicked() { emit startRequested(ui->edtPort->text()); }

/**
 * @brief Reicht einen Klick auf "Diagramm leeren" an den Controller weiter
 */
void ServerView::onClearClicked() { emit clearRequested(); }
