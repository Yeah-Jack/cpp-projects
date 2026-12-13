#ifndef STATIONCONTROLLER_H
#define STATIONCONTROLLER_H

#include "stationmodel.h"
#include "stationview.h"

class StationController : public QObject {
  Q_OBJECT

public:
  StationController(StationModel *model, StationView *view);

private slots:
  void onConnectRequested(const QString &host, const QString &portText);
  void onDisconnectRequested();
  void onStartRequested();
  void onStopRequested();
  void onSendValueRequested(const QString &valueText);
  void onConnected();
  void onDisconnected();
  void onValueSent(int value);
  void onError(const QString &errorText);

private:
  StationModel *myModel;
  StationView *myView;
};

#endif // STATIONCONTROLLER_H
