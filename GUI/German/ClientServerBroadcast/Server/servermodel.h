#ifndef SERVERMODEL_H
#define SERVERMODEL_H

#include <QByteArray>
#include <QHostAddress>
#include <QList>
#include <QObject>
#include <QString>
#include <QTcpServer>
#include <QTcpSocket>

class ServerModel : public QObject
{
  Q_OBJECT

public:
  ServerModel(QObject *parent = nullptr);

  bool start(int port, int maxClients);
  bool isRunning() const;
  QString errorString() const;
  int clientCount() const;
  int maxClients() const;
  void sendServerMessage(const QString &text);

signals:
  void messageReceived(const QString &message);
  void clientConnected(const QString &clientName);
  void clientDisconnected(const QString &clientName);
  void clientRejected();

private slots:
  void onNewConnection();
  void onReadyRead();
  void onClientDisconnected();

private:
  QTcpServer *myServer;
  QList<QTcpSocket *> myClients;
  int myMaxClients;
  int myNextClientNumber;

  void acceptClient(QTcpSocket *socket);
  void rejectClient(QTcpSocket *socket);
  void sendToAll(const QString &message, QTcpSocket *exceptClient);
  QByteArray encodeLine(const QString &message) const;
  QString decodeLine(const QByteArray &line) const;
};

#endif // SERVERMODEL_H
