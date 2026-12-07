#ifndef MESSWERTMODEL_H
#define MESSWERTMODEL_H

#include <QList>
#include <QRandomGenerator>

class MesswertModel {
public:
  QList<int> festeWerte();
  QList<int> zufallsWerte();
};

#endif // MESSWERTMODEL_H
