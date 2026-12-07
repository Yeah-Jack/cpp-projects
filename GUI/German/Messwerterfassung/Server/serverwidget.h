#ifndef SERVERWIDGET_H
#define SERVERWIDGET_H

#include "ui_serverwidget.h"
#include <QMessageBox>
#include <QTime>
#include <QWidget>

QT_BEGIN_NAMESPACE
namespace Ui { class ServerWidget; }
QT_END_NAMESPACE

class ServerWidget : public QWidget {
  Q_OBJECT

public:
  ServerWidget(QWidget *parent = nullptr);
  ~ServerWidget();

  void zeigeMeldung(const QString &text);
  void zeigeFehler(const QString &text);
  void zeigeAnzahlClients(int anzahl);
  void zeigeServerGestartet();

signals:
  void startenGeklickt(const QString &portText);
  void festeWerteGeklickt();
  void zufallsWerteGeklickt();

private slots:
  void on_btnStarten_clicked();
  void on_btnFesteWerte_clicked();
  void on_btnZufallsWerte_clicked();

private:
  Ui::ServerWidget *ui;
};

#endif // SERVERWIDGET_H
