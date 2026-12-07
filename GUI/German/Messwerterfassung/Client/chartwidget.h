#ifndef CHARTWIDGET_H
#define CHARTWIDGET_H

#include <QList>
#include <QPainter>
#include <QWidget>

class ChartWidget : public QWidget {
  Q_OBJECT

public:
  ChartWidget(QWidget *parent = nullptr);

  void setzeMesswerte(const QList<int> &werte, int kleinster, int groesster);

protected:
  void paintEvent(QPaintEvent *event) override;

private:
  QList<int> messwerte;
  int minWert;
  int maxWert;
};

#endif // CHARTWIDGET_H
