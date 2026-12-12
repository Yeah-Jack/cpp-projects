#include "serverview.h"
#include "ui_serverview.h"

/**
 * @brief Baut das Fenster auf und verbindet die Buttons
 * @param parent Das Eltern-Widget
 */
ServerView::ServerView(QWidget *parent)
    : QWidget(parent), ui(new Ui::ServerView) {
  ui->setupUi(this);

  connect(ui->btnStartServer, &QPushButton::clicked, this,
          &ServerView::onStartClicked);
  connect(ui->btnSendText, &QPushButton::clicked, this,
          &ServerView::onSendClicked);
  connect(ui->edtSendText, &QLineEdit::returnPressed, this,
          &ServerView::onSendClicked);
}

/**
 * @brief Löscht die Oberfläche
 */
ServerView::~ServerView() { delete ui; }

/**
 * @brief Hängt eine Zeile an den Chat an
 * @param message Die anzuzeigende Zeile
 */
void ServerView::showMessage(const QString &message) {
  ui->edtReceiveText->appendPlainText(message);
}

/**
 * @brief Zeigt eine Fehlermeldung an
 * @param message Der Fehlertext
 */
void ServerView::showError(const QString &message) {
  ui->edtReceiveText->appendPlainText("[Fehler] " + message);
}

/**
 * @brief Leert das Eingabefeld für Nachrichten
 */
void ServerView::clearMessageInput() { ui->edtSendText->clear(); }

/**
 * @brief Reicht einen Klick an den Controller weiter
 */
void ServerView::onStartClicked() {
  emit startRequested(ui->edtPort->text(), ui->edtMaxClients->text());
}

/**
 * @brief Reicht einen Klick an den Controller weiter
 */
void ServerView::onSendClicked() {
  emit sendRequested(ui->edtSendText->text());
}
