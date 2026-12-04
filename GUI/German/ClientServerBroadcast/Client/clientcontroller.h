#ifndef CLIENTCONTROLLER_H
#define CLIENTCONTROLLER_H

#include <QObject>
#include <QString>
#include "clientmodel.h"
#include "clientview.h"

class ClientController : public QObject
{
  Q_OBJECT

public:
  ClientController(ClientModel *model, ClientView *view);

private slots:
  void onConnectRequested(const QString &host, const QString &portText);
  void onSendRequested(const QString &text);
  void onConnected();
  void onDisconnected();
  void onMessageReceived(const QString &message);
  void onError(const QString &errorText);

private:
  ClientModel *myModel;
  ClientView *myView;
};

#endif // CLIENTCONTROLLER_H
