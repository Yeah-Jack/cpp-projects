#ifndef STATIONMODEL_H
#define STATIONMODEL_H

#include <QRandomGenerator>
#include <QTcpSocket>
#include <QTimer>

class StationModel : public QObject {
  Q_OBJECT

public:
  StationModel(QObject *parent = nullptr);

  void connectToServer(const QString &host, int port);
  void disconnectFromServer();
  bool isConnected() const;
  void startMeasuring();
  void stopMeasuring();
  bool isMeasuring() const;
  void sendValue(int value);

signals:
  void connectedToServer();
  void disconnectedFromServer();
  void valueSent(int value);
  void errorOccurred(const QString &errorText);

private slots:
  void onTimeout();
  void onDisconnected();
  void onErrorOccurred(QAbstractSocket::SocketError error);

private:
  const int INTERVAL_MS = 1000;
  const int LOWEST_TEMPERATURE = 10;
  const int HIGHEST_TEMPERATURE = 30;

  QTcpSocket *mySocket;
  QTimer *myTimer;
  int myTemperature;
};

#endif // STATIONMODEL_H
