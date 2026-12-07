#ifndef SERVERCONTROLLER_H
#define SERVERCONTROLLER_H

#include "messwertmodel.h"
#include "netzwerkserver.h"
#include "serverwidget.h"

class ServerController : public QObject {
  Q_OBJECT

public:
  ServerController(MesswertModel *model, ServerWidget *view,
                   NetzwerkServer *netzwerk);

private slots:
  void serverStarten(const QString &portText);
  void festeWerteSenden();
  void zufallsWerteSenden();
  void clientVerbunden();
  void clientGetrennt();

private:
  void senden(const QList<int> &werte);

  MesswertModel *model;
  ServerWidget *view;
  NetzwerkServer *netzwerk;
};

#endif // SERVERCONTROLLER_H
