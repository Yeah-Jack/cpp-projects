#ifndef NETZWERKSERVER_H
#define NETZWERKSERVER_H

#include <QTcpServer>
#include <QTcpSocket>

class NetzwerkServer : public QObject {
  Q_OBJECT

public:
  NetzwerkServer(QObject *parent = nullptr);

  bool starten(int port);
  QString fehlerText();
  int anzahlClients();
  void sendeAnAlle(const QList<int> &werte);

signals:
  void clientVerbunden();
  void clientGetrennt();

private slots:
  void neueVerbindung();
  void verbindungBeendet();

private:
  QByteArray nachrichtErstellen(const QList<int> &werte);

  QTcpServer *server;
  QList<QTcpSocket *> clients;
};

#endif // NETZWERKSERVER_H
