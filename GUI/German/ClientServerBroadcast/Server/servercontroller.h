#ifndef SERVERCONTROLLER_H
#define SERVERCONTROLLER_H

#include <QObject>
#include <QString>
#include "servermodel.h"
#include "serverview.h"

class ServerController : public QObject
{
  Q_OBJECT

public:
  ServerController(ServerModel *model, ServerView *view);

private slots:
  void onStartRequested(const QString &portText, const QString &maxClientsText);
  void onSendRequested(const QString &text);
  void onMessageReceived(const QString &message);
  void onClientConnected(const QString &clientName);
  void onClientDisconnected(const QString &clientName);
  void onClientRejected();

private:
  ServerModel *myModel;
  ServerView *myView;

  QString clientCountText() const;

  const int clientLimit = 100;
};

#endif // SERVERCONTROLLER_H
