#ifndef NETZWERKCLIENT_H
#define NETZWERKCLIENT_H

#include <QTcpSocket>

class NetzwerkClient : public QObject {
  Q_OBJECT

public:
  NetzwerkClient(QObject *parent = nullptr);

  void verbinden(const QString &adresse, int port);

signals:
  void verbunden();
  void messwerteEmpfangen(const QList<int> &werte);
  void fehler(const QString &meldung);

private slots:
  void datenLesen();
  void socketFehler(QAbstractSocket::SocketError fehlerArt);

private:
  QTcpSocket *socket;
};

#endif // NETZWERKCLIENT_H
