#ifndef SERVERMODEL_H
#define SERVERMODEL_H

#include <QRandomGenerator>
#include <QTcpServer>
#include <QTcpSocket>

class ServerModel : public QObject {
  Q_OBJECT

public:
  ServerModel(QObject *parent = nullptr);

  bool start(int port);
  bool isRunning() const;
  QString errorString() const;
  int clientCount() const;
  QList<int> fixedValues() const;
  QList<int> randomValues() const;
  void sendValues(const QList<int> &values);

signals:
  void clientConnected();
  void clientDisconnected();

private slots:
  void onNewConnection();
  void onClientDisconnected();

private:
  QTcpServer *myServer;
  QList<QTcpSocket *> myClients;
};

#endif // SERVERMODEL_H
