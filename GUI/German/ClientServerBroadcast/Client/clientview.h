#ifndef CLIENTVIEW_H
#define CLIENTVIEW_H

#include "ui_clientview.h"
#include <QString>
#include <QWidget>

QT_BEGIN_NAMESPACE
namespace Ui {
class ClientView;
}
QT_END_NAMESPACE

class ClientView : public QWidget
{
  Q_OBJECT

public:
  ClientView(QWidget *parent = nullptr);
  ~ClientView();

  void showMessage(const QString &message);
  void showError(const QString &message);
  void clearMessageInput();

signals:
  void connectRequested(const QString &host, const QString &portText);
  void sendRequested(const QString &text);

private slots:
  void onConnectClicked();
  void onSendClicked();

private:
  Ui::ClientView *ui;
};

#endif // CLIENTVIEW_H
