#ifndef SERVERCONTROLLER_H
#define SERVERCONTROLLER_H

#include "servermodel.h"
#include "serverview.h"

class ServerController : public QObject {
  Q_OBJECT

public:
  ServerController(ServerModel *model, ServerView *view);

private slots:
  void onStartRequested(const QString &portText);
  void onClearRequested();
  void onStationConnected();
  void onStationDisconnected();
  void onStationRejected();
  void onValuesReceived(int count);
  void onInvalidMessage(const QString &line, const QString &reason);

private:
  ServerModel *myModel;
  ServerView *myView;

  void updateValues();
};

#endif // SERVERCONTROLLER_H
