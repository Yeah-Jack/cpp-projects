#ifndef STATIONVIEW_H
#define STATIONVIEW_H

#include <QWidget>

QT_BEGIN_NAMESPACE
namespace Ui {
class StationView;
}
QT_END_NAMESPACE

class StationView : public QWidget {
  Q_OBJECT

public:
  StationView(QWidget *parent = nullptr);
  ~StationView();

  void showMessage(const QString &message);
  void showError(const QString &message);

signals:
  void connectRequested(const QString &host, const QString &portText);
  void disconnectRequested();
  void startRequested();
  void stopRequested();
  void sendValueRequested(const QString &valueText);

private slots:
  void onConnectClicked();
  void onDisconnectClicked();
  void onStartClicked();
  void onStopClicked();
  void onSendValueClicked();

private:
  Ui::StationView *ui;
};

#endif // STATIONVIEW_H
