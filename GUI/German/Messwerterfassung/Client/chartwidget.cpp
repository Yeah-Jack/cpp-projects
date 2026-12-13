#include "chartwidget.h"

/**
 * @class ChartWidget
 * @brief Teil der View: zeichnet die Messwerte als Linie
 *
 * Ein eigenes Widget, das in clientview.ui als Platzhalter eingetragen ist.
 * Der kleinste Wert liegt unten am Rahmen, der größte oben
 */

/**
 * @brief Erstellt das Diagramm
 * @param parent Das Eltern-Widget
 */
ChartWidget::ChartWidget(QWidget *parent) : QWidget(parent) {
  myMinValue = 0;
  myMaxValue = 0;
}

/**
 * @brief Übernimmt die neuen Messwerte und zeichnet das Diagramm neu
 * @param values Die anzuzeigenden Messwerte
 * @param minValue Der kleinste Messwert
 * @param maxValue Der größte Messwert
 */
void ChartWidget::setValues(const QList<int> &values, int minValue,
                            int maxValue) {
  myValues = values;
  myMinValue = minValue;
  myMaxValue = maxValue;

  // update() zeichnet nicht sofort, sondern bittet Qt, bald paintEvent()
  // aufzurufen
  update();
}

/**
 * @brief Zeichnet Rahmen, Beschriftung und Linie
 * @param event Das Event (wird hier nicht gebraucht)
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

  // Sind alle Werte gleich, wäre der Bereich 0. Durch 0 teilen geht nicht
  int valueRange = myMaxValue - myMinValue;
  if (valueRange == 0) {
    valueRange = 1;
  }
  int gaps = count - 1;

  painter.drawText(0, top - 10, left - 5, 20, Qt::AlignRight,
                   QString::number(myMaxValue));
  painter.drawText(0, bottom - 10, left - 5, 20, Qt::AlignRight,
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
