#ifndef CLIENTMODEL_H
#define CLIENTMODEL_H

#include <QList>

class ClientModel {
public:
  void setzeMesswerte(const QList<int> &neueWerte);
  QList<int> messwerte();
  int anzahl();
  int kleinsterWert();
  int groessterWert();

private:
  QList<int> werte;
};

#endif // CLIENTMODEL_H
