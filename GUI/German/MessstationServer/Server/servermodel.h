#ifndef SERVERMODEL_H
#define SERVERMODEL_H

#include <QList>
#include <QTcpServer>
#include <QTcpSocket>

class ServerModel : public QObject {
  Q_OBJECT

public:
  ServerModel(QObject *parent = nullptr);

  bool start(int port);
  bool isRunning() const;
  QString errorString() const;
  bool hasStation() const;
  QList<int> values() const;
  int minValue() const;
  int maxValue() const;
  int lastValue() const;
  void clearValues();

signals:
  void stationConnected();
  void stationDisconnected();
  void stationRejected();
  void valuesReceived(int count);
  void invalidMessage(const QString &line, const QString &reason);

private slots:
  void onNewConnection();
  void onReadyRead();
  void onStationDisconnected();

private:
  static const int MAX_VALUES = 100;
  static const int MIN_VALID = -50;
  static const int MAX_VALID = 100;

  QTcpServer *myServer;
  QTcpSocket *myStation;
  QList<int> myValues;

  void addValue(int value);
};

#endif // SERVERMODEL_H
