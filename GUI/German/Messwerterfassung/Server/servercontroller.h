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
  void onFixedValuesRequested();
  void onRandomValuesRequested();
  void onClientConnected();
  void onClientDisconnected();

private:
  ServerModel *myModel;
  ServerView *myView;

  void sendValues(const QList<int> &values);
  QString clientCountText() const;
};

#endif // SERVERCONTROLLER_H
