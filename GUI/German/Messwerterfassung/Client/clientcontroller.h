#ifndef CLIENTCONTROLLER_H
#define CLIENTCONTROLLER_H

#include "clientmodel.h"
#include "clientwidget.h"
#include "netzwerkclient.h"

class ClientController : public QObject {
  Q_OBJECT

public:
  ClientController(ClientModel *model, ClientWidget *view,
                   NetzwerkClient *netzwerk);

private slots:
  void verbinden(const QString &adresse, const QString &portText);
  void verbindungSteht();
  void messwerteVerarbeiten(const QList<int> &werte);
  void fehlerAnzeigen(const QString &meldung);

private:
  ClientModel *model;
  ClientWidget *view;
  NetzwerkClient *netzwerk;
};

#endif // CLIENTCONTROLLER_H
