#ifndef CLIENTVIEW_H
#define CLIENTVIEW_H

#include <QWidget>

QT_BEGIN_NAMESPACE
namespace Ui {
class ClientView;
}
QT_END_NAMESPACE

class ClientView : public QWidget {
  Q_OBJECT

public:
  ClientView(QWidget *parent = nullptr);
  ~ClientView();

  void showMessage(const QString &message);
  void showError(const QString &message);
  void showValues(const QList<int> &values, int minValue, int maxValue);

signals:
  void connectRequested(const QString &host, const QString &portText);

private slots:
  void onConnectClicked();

private:
  Ui::ClientView *ui;
};

#endif // CLIENTVIEW_H
