#ifndef SERVERVIEW_H
#define SERVERVIEW_H

#include <QWidget>

QT_BEGIN_NAMESPACE
namespace Ui {
class ServerView;
}
QT_END_NAMESPACE

class ServerView : public QWidget {
  Q_OBJECT

public:
  ServerView(QWidget *parent = nullptr);
  ~ServerView();

  void showMessage(const QString &message);
  void showError(const QString &message);
  void showValues(const QList<int> &values, int minValue, int maxValue);

signals:
  void startRequested(const QString &portText);
  void clearRequested();

private slots:
  void onStartClicked();
  void onClearClicked();

private:
  Ui::ServerView *ui;
};

#endif // SERVERVIEW_H
