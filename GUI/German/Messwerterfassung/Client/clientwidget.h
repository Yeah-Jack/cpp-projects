#ifndef CLIENTWIDGET_H
#define CLIENTWIDGET_H

#include "ui_clientwidget.h"
#include <QMessageBox>
#include <QWidget>

QT_BEGIN_NAMESPACE
namespace Ui { class ClientWidget; }
QT_END_NAMESPACE

class ClientWidget : public QWidget {
  Q_OBJECT

public:
  ClientWidget(QWidget *parent = nullptr);
  ~ClientWidget();

  void zeigeMesswerte(const QList<int> &werte, int kleinster, int groesster);
  void zeigeStatus(const QString &text);
  void zeigeFehler(const QString &text);

signals:
  void verbindenGeklickt(const QString &adresse, const QString &portText);

private slots:
  void on_btnVerbinden_clicked();

private:
  Ui::ClientWidget *ui;
};

#endif // CLIENTWIDGET_H
