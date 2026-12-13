#ifndef CLIENTCONTROLLER_H
#define CLIENTCONTROLLER_H

#include "clientmodel.h"
#include "clientview.h"

class ClientController : public QObject {
  Q_OBJECT

public:
  ClientController(ClientModel *model, ClientView *view);

private slots:
  void onConnectRequested(const QString &host, const QString &portText);
  void onConnected();
  void onDisconnected();
  void onValuesReceived();
  void onError(const QString &errorText);

private:
  ClientModel *myModel;
  ClientView *myView;
};

#endif // CLIENTCONTROLLER_H
