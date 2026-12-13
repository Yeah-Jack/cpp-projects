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
 * @brief Übernimmt die Messwerte und lässt das Diagramm neu zeichnen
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
 * @brief Zeichnet Rahmen, Beschriftung und die Linie der Messwerte
 * @param event Das Event (wird hier nicht gebraucht)
 */
void ChartWidget::paintEvent(QPaintEvent *event) {
  QPainter painter(this);
  painter.fillRect(rect(), Qt::white);

  int left = 60;
  int top = 20;
  int chartWidth = width() - left - 20;
  int chartHeight = height() - top - 30;
  int bottom = top + chartHeight;

  painter.setPen(Qt::black);
  painter.drawRect(left, top, chartWidth, chartHeight);

  int count = myValues.size();
  if (count < 2) {
    painter.drawText(left, top, chartWidth, chartHeight, Qt::AlignCenter,
                     "Warte auf Messwerte von der Messstation ...");
    return;
  }

  int valueRange = myMaxValue - myMinValue;
  if (valueRange == 0) {
    valueRange = 1;
  }

  painter.drawText(0, top - 10, left - 8, 20, Qt::AlignVCenter,
                   QString::number(myMaxValue) + " °C");
  painter.drawText(0, bottom - 10, left - 8, 20, Qt::AlignVCenter,
                   QString::number(myMinValue) + " °C");

  painter.setRenderHint(QPainter::Antialiasing);
  painter.setPen(QPen(Qt::red, 2));

  int gaps = count - 1;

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
