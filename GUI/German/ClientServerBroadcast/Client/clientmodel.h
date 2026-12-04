#ifndef CLIENTMODEL_H
#define CLIENTMODEL_H

#include <QAbstractSocket>
#include <QByteArray>
#include <QObject>
#include <QString>
#include <QTcpSocket>

class ClientModel : public QObject
{
  Q_OBJECT

public:
  ClientModel(QObject *parent = nullptr);

  void connectToServer(const QString &host, int port);
  bool isConnected() const;
  void sendMessage(const QString &text);

signals:
  void connectedToServer();
  void disconnectedFromServer();
  void messageReceived(const QString &message);
  void errorOccurred(const QString &errorText);

private slots:
  void onReadyRead();

private:
  QTcpSocket *mySocket;

  QByteArray encodeLine(const QString &message) const;
  QString decodeLine(const QByteArray &line) const;
};

#endif // CLIENTMODEL_H
