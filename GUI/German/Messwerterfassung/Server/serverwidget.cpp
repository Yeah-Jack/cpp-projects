#include "serverwidget.h"

/**
 * @class ServerWidget
 * @brief View des Servers: Kommunikation mit dem Benutzer.
 *
 * Zeigt das Fenster aus serverwidget.ui an. Klicks auf die Buttons werden
 * hier nicht verarbeitet, sondern nur als Signal an den Controller
 * weitergegeben. Umgekehrt ruft der Controller die zeige...()-Methoden auf,
 * wenn etwas angezeigt werden soll.
 */

// Signale haben keinen Rumpf in der .cpp-Datei (den erzeugt Qt selbst).
// Deshalb steht mit @fn dabei, zu welcher Methode der Kommentar gehört.

/**
 * @fn void ServerWidget::startenGeklickt(const QString &portText)
 * @brief Wird gesendet, wenn "Server starten" geklickt wurde.
 * @param portText Der Text aus dem Port-Feld (noch nicht geprüft).
 */

/**
 * @fn void ServerWidget::festeWerteGeklickt()
 * @brief Wird gesendet, wenn "100 feste Werte senden" geklickt wurde.
 */

/**
 * @fn void ServerWidget::zufallsWerteGeklickt()
 * @brief Wird gesendet, wenn "Zufallswerte senden" geklickt wurde.
 */

/**
 * @brief Baut die Oberfläche aus der .ui-Datei auf.
 * @param parent Eltern-Widget (beim Hauptfenster gibt es keins).
 */
ServerWidget::ServerWidget(QWidget *parent) : QWidget(parent), ui(new Ui::ServerWidget) {
    ui->setupUi(this);

    // Senden ist erst möglich, wenn der Server läuft
    ui->btnFesteWerte->setEnabled(false);
    ui->btnZufallsWerte->setEnabled(false);
}

/**
 * @brief Gibt den Speicher der Oberfläche wieder frei.
 */
ServerWidget::~ServerWidget() {
    delete ui;
}

/**
 * @brief Schreibt eine Zeile mit der aktuellen Uhrzeit ins Meldungsfenster.
 * @param text Die Meldung.
 */
void ServerWidget::zeigeMeldung(const QString &text) {
    QString uhrzeit = QTime::currentTime().toString("hh:mm:ss");
    ui->edtMeldungen->appendPlainText(uhrzeit + "  " + text);
}

/**
 * @brief Zeigt eine Fehlermeldung in einem eigenen kleinen Fenster an.
 * @param text Beschreibung des Fehlers.
 */
void ServerWidget::zeigeFehler(const QString &text) {
    QMessageBox::warning(this, "Fehler", text);
}

/**
 * @brief Zeigt an, wie viele Clients gerade verbunden sind.
 * @param anzahl Anzahl der verbundenen Clients.
 */
void ServerWidget::zeigeAnzahlClients(int anzahl) {
    ui->lblClients->setText("Verbundene Clients: " + QString::number(anzahl));
}

/**
 * @brief Stellt die Oberfläche auf "Server läuft" um.
 *
 * Port-Feld und Start-Button werden gesperrt (der Server kann nur einmal
 * gestartet werden), die beiden Sende-Buttons werden freigegeben.
 */
void ServerWidget::zeigeServerGestartet() {
    ui->edtPort->setEnabled(false);
    ui->btnStarten->setEnabled(false);
    ui->btnStarten->setText("Server läuft");
    ui->btnFesteWerte->setEnabled(true);
    ui->btnZufallsWerte->setEnabled(true);
}

/**
 * @brief Klick auf "Server starten": gibt den eingegebenen Port weiter.
 *
 * Wegen des Namens on_btnStarten_clicked verbindet Qt diese Methode
 * automatisch mit dem Signal "clicked" des Buttons "btnStarten".
 */
void ServerWidget::on_btnStarten_clicked() {
    // Der Text wird nur weitergegeben. Ob er gültig ist, prüft der Controller.
    emit startenGeklickt(ui->edtPort->text());
}

/**
 * @brief Klick auf "100 feste Werte senden": meldet das dem Controller.
 */
void ServerWidget::on_btnFesteWerte_clicked() {
    emit festeWerteGeklickt();
}

/**
 * @brief Klick auf "Zufallswerte senden": meldet das dem Controller.
 */
void ServerWidget::on_btnZufallsWerte_clicked() {
    emit zufallsWerteGeklickt();
}
