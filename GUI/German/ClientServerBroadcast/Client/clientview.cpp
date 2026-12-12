#include "clientview.h"
#include "ui_clientview.h"

/**
 * @brief Erstellt die Oberfläche und verbindet die Buttons
 * @param parent Das Eltern-Widget
 */
ClientView::ClientView(QWidget *parent)
    : QWidget(parent), ui(new Ui::ClientView) {

  ui->setupUi(this);

  connect(ui->btnConnectServer, &QPushButton::clicked, this,
          &ClientView::onConnectClicked);
  connect(ui->btnSendText, &QPushButton::clicked, this,
          &ClientView::onSendClicked);
  connect(ui->edtSendText, &QLineEdit::returnPressed, this,
          &ClientView::onSendClicked);
}

/**
 * @brief Löscht die Oberfläche
 */
ClientView::~ClientView() { delete ui; }

/**
 * @brief Hängt eine Zeile an den Chat an
 * @param message Die anzuzeigende Zeile
 */
void ClientView::showMessage(const QString &message) {
  ui->edtReceiveText->appendPlainText(message);
}

/**
 * @brief Zeigt eine Fehlermeldung an
 * @param message Der Fehlertext
 */
void ClientView::showError(const QString &message) {
  ui->edtReceiveText->appendPlainText("[Fehler] " + message);
}

/**
 * @brief Leert das Eingabefeld für Nachrichten
 */
void ClientView::clearMessageInput() { ui->edtSendText->clear(); }

/**
 * @brief Reicht einen Klick an den Controller weiter
 */
void ClientView::onConnectClicked() {
  emit connectRequested(ui->edtHost->text(), ui->edtPort->text());
}

/**
 * @brief Reicht einen Klick an den Controller weiter
 */
void ClientView::onSendClicked() {
  emit sendRequested(ui->edtSendText->text());
}
