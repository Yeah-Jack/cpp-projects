#include "serverview.h"
#include "ui_serverview.h"

/**
 * @brief Erstellt die View und verbindet die Buttons
 * @param parent Das Eltern-Widget
 */
ServerView::ServerView(QWidget *parent)
    : QWidget(parent), ui(new Ui::ServerView) {
  ui->setupUi(this);

  connect(ui->btnStartServer, &QPushButton::clicked, this,
          &ServerView::onStartClicked);
  connect(ui->btnFixedValues, &QPushButton::clicked, this,
          &ServerView::onFixedValuesClicked);
  connect(ui->btnRandomValues, &QPushButton::clicked, this,
          &ServerView::onRandomValuesClicked);
}

/**
 * @brief Löscht die View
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
 * @brief Reicht einen Klick auf "Server starten" an den Controller weiter
 */
void ServerView::onStartClicked() {
  emit startRequested(ui->edtPort->text());
}

/**
 * @brief Reicht einen Klick auf "100 feste Werte senden" an den Controller
 * weiter
 */
void ServerView::onFixedValuesClicked() { emit fixedValuesRequested(); }

/**
 * @brief Reicht einen Klick auf "Zufallswerte senden" an den Controller weiter
 */
void ServerView::onRandomValuesClicked() { emit randomValuesRequested(); }
