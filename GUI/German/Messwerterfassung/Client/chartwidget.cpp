#include "chartwidget.h"

/**
 * @brief Erstellt das Diagramm
 * @param parent Das Eltern Widget
 */
ChartWidget::ChartWidget(QWidget *parent) : QWidget(parent) {
  minWert = 0;
  maxWert = 0;
}

/**
 * @brief Übernimmt die neuen Messwerte und zeichnet das Diagramm neu
 * @param werte Die anzuzeigenden Messwerte
 * @param kleinster Der kleinste Messwert
 * @param groesster Der größte Messwert
 */
void ChartWidget::setzeMesswerte(const QList<int> &werte, int kleinster,
                                 int groesster) {
  messwerte = werte;
  minWert = kleinster;
  maxWert = groesster;
  update();
}

/**
 * @brief Zeichnet die Linie
 * @param event Da Event
 */
void ChartWidget::paintEvent(
    QPaintEvent *event) {
  QPainter painter(this);

  painter.fillRect(0, 0, width(), height(), Qt::white);

  int rand = 20;
  int links = rand;
  int oben = rand;
  int breite = width() - 2 * rand;
  int hoehe = height() - 2 * rand;
  int unten = oben + hoehe;

  painter.setPen(Qt::black);
  painter.drawRect(links, oben, breite, hoehe);

  int anzahl = messwerte.size();
  if (anzahl < 2) {
    painter.drawText(links, oben, breite, hoehe, Qt::AlignCenter,
                     "Noch keine Messwerte empfangen");
    return;
  }

  int wertBereich = maxWert - minWert;
  if (wertBereich == 0) {
    wertBereich = 1;
  }
  int abstaende = anzahl - 1;

  painter.drawText(0, oben - 10, links - 5, 20, Qt::AlignRight,
                   QString::number(maxWert));
  painter.drawText(0, unten - 10, links - 5, 20, Qt::AlignRight,
                   QString::number(minWert));

  painter.setRenderHint(QPainter::Antialiasing);
  painter.setPen(QPen(Qt::blue, 2));

  for (int i = 1; i < anzahl; i++) {
    // Startpunkt
    int x1 = links + (i - 1) * breite / abstaende;
    int y1 = unten - (messwerte[i - 1] - minWert) * hoehe / wertBereich;

    // Endpunkt
    int x2 = links + i * breite / abstaende;
    int y2 = unten - (messwerte[i] - minWert) * hoehe / wertBereich;

    painter.drawLine(x1, y1, x2, y2);
  }
}
