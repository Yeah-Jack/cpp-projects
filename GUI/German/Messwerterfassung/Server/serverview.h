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

signals:
  void startRequested(const QString &portText);
  void fixedValuesRequested();
  void randomValuesRequested();

private slots:
  void onStartClicked();
  void onFixedValuesClicked();
  void onRandomValuesClicked();

private:
  Ui::ServerView *ui;
};

#endif // SERVERVIEW_H
