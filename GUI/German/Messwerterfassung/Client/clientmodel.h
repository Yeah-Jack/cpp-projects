#ifndef CLIENTMODEL_H
#define CLIENTMODEL_H

#include <QTcpSocket>

class ClientModel : public QObject
{
  Q_OBJECT

public:
  ClientModel(QObject *parent = nullptr);

  void connectToServer(const QString &host, int port);
  QList<int> values() const;
  int minValue() const;
  int maxValue() const;

signals:
  void connectedToServer();
  void disconnectedFromServer();
  void valuesReceived();
  void errorOccurred(const QString &errorText);

private slots:
  void onReadyRead();
  void onErrorOccurred(QAbstractSocket::SocketError error);

private:
  QTcpSocket *mySocket;
  QList<int> myValues;
};

#endif // CLIENTMODEL_H
