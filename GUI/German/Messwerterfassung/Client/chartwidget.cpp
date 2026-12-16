#include "chartwidget.h"

/**
 * @brief Erstellt das Diagramm
 * @param parent Das Eltern-Widget
 */
ChartWidget::ChartWidget(QWidget *parent) : QWidget(parent) {
  myMinValue = 0;
  myMaxValue = 0;
}

/**
 * @brief Übernimmt die Messwerte und zeichnet das Diagramm
 * @param values Die anzuzeigenden Messwerte
 * @param minValue Der kleinste Messwert
 * @param maxValue Der größte Messwert
 */
void ChartWidget::setValues(const QList<int> &values, int minValue,
                            int maxValue) {
  myValues = values;
  myMinValue = minValue;
  myMaxValue = maxValue;

  update();
}

/**
 * @brief Zeichnet Rahmen, Beschriftung und die Linie
 * @param event Das Event
 */
void ChartWidget::paintEvent(QPaintEvent *event) {
  QPainter painter(this);

  painter.fillRect(0, 0, width(), height(), Qt::white);

  int margin = 20;
  int left = margin;
  int top = margin;
  int chartWidth = width() - 2 * margin;
  int chartHeight = height() - 2 * margin;
  int bottom = top + chartHeight;

  painter.setPen(Qt::black);
  painter.drawRect(left, top, chartWidth, chartHeight);

  int count = myValues.size();
  if (count < 2) {
    painter.drawText(left, top, chartWidth, chartHeight, Qt::AlignCenter,
                     "Noch keine Messwerte empfangen");
    return;
  }

  int valueRange = myMaxValue - myMinValue;
  if (valueRange == 0) {
    valueRange = 1;
  }
  int gaps = count - 1;

  painter.drawText(0, top - 10, left - 5, 20, Qt::AlignCenter,
                   QString::number(myMaxValue));
  painter.drawText(0, bottom - 10, left - 5, 20, Qt::AlignCenter,
                   QString::number(myMinValue));

  painter.setRenderHint(QPainter::Antialiasing);
  painter.setPen(QPen(Qt::blue, 2));

  for (int i = 1; i < count; i++) {
    // Startpunkt
    int x1 = left + (i - 1) * chartWidth / gaps;
    int y1 = bottom - (myValues[i - 1] - myMinValue) * chartHeight / valueRange;

    // Endpunkt
    int x2 = left + i * chartWidth / gaps;
    int y2 = bottom - (myValues[i] - myMinValue) * chartHeight / valueRange;

    painter.drawLine(x1, y1, x2, y2);
  }
}
