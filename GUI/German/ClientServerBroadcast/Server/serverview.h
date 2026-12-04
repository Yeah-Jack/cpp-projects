#ifndef SERVERVIEW_H
#define SERVERVIEW_H

#include "ui_serverview.h"
#include <QString>
#include <QWidget>

QT_BEGIN_NAMESPACE
namespace Ui {
class ServerView;
}
QT_END_NAMESPACE

class ServerView : public QWidget
{
  Q_OBJECT

public:
  ServerView(QWidget *parent = nullptr);
  ~ServerView();

  void showMessage(const QString &message);
  void showError(const QString &message);
  void clearMessageInput();

signals:
  void startRequested(const QString &portText, const QString &maxClientsText);
  void sendRequested(const QString &text);

private slots:
  void onStartClicked();
  void onSendClicked();

private:
  Ui::ServerView *ui;
};

#endif // SERVERVIEW_H
