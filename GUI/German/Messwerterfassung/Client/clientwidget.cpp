#include "clientwidget.h"
#include "ui_clientwidget.h"

/**
 * @brief Baut die Oberfläche aus der .ui-Datei auf
 * @param parent Eltern-Widget (beim Hauptfenster gibt es keins)
 */
ClientWidget::ClientWidget(QWidget *parent)
    : QWidget(parent), ui(new Ui::ClientWidget) {
  ui->setupUi(this);
}

/**
 * @brief Gibt den Speicher der Oberfläche wieder frei
 */
ClientWidget::~ClientWidget() { delete ui; }

/**
 * @brief Gibt eine Messreihe an das Diagramm weiter
 * @param werte Die anzuzeigenden Messwerte
 * @param kleinster Der kleinste Messwert (kommt unten an den Rahmen)
 * @param groesster Der größte Messwert (kommt oben an den Rahmen)
 */
void ClientWidget::zeigeMesswerte(const QList<int> &werte, int kleinster,
                                  int groesster) {
  ui->chartWidget->setzeMesswerte(werte, kleinster, groesster);
}

/**
 * @brief Zeigt einen Text in der Statuszeile an
 * @param text Der Statustext
 */
void ClientWidget::zeigeStatus(const QString &text) {
  ui->lblStatus->setText("Status: " + text);
}

/**
 * @brief Zeigt eine Fehlermeldung in einem eigenen kleinen Fenster an
 * @param text Beschreibung des Fehlers
 */
void ClientWidget::zeigeFehler(const QString &text) {
  QMessageBox::warning(this, "Fehler", text);
}

/**
 * @brief Klick auf "Verbinden": gibt Adresse und Port an den Controller weiter
 *
 * Wegen des Namens on_btnVerbinden_clicked verbindet Qt diese Methode
 * automatisch mit dem Signal "clicked" des Buttons "btnVerbinden"
 */
void ClientWidget::on_btnVerbinden_clicked() {
  emit verbindenGeklickt(ui->edtAdresse->text(), ui->edtPort->text());
}
