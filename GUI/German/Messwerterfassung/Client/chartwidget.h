#ifndef CHARTWIDGET_H
#define CHARTWIDGET_H

#include <QList>
#include <QPainter>
#include <QWidget>

class ChartWidget : public QWidget
{
  Q_OBJECT

public:
  ChartWidget(QWidget *parent = nullptr);

  void setValues(const QList<int> &values, int minValue, int maxValue);
  void paintEvent(QPaintEvent *event);

private:
  QList<int> myValues;
  int myMinValue;
  int myMaxValue;
};

#endif // CHARTWIDGET_H
