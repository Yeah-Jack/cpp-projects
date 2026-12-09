#include "chartwidget.h"

/**
 * @brief Erstellt ein Diagramm
 * @param parent Eltern-Widget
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
 * @brief Zeichnet Hintergrund, Rahmen, kleinsten und größten Wert und die
 * Linie
 * @param event Infos von Qt
 */
void ChartWidget::paintEvent(QPaintEvent *event) {
  Q_UNUSED(event);

  QPainter painter(this);

  painter.fillRect(0, 0, width(), height(), Qt::white);

  int rand = 20;
  int links = rand;
  int oben = rand;
  int breite = width() - 2 * rand; // Links und rechts sind auch noch Ränder!
  int hoehe = height() - 2 * rand; // Oben und unten sind auch noch Ränder!
  int unten = oben + hoehe;

  painter.setPen(Qt::black);
  painter.drawRect(links, oben, breite, hoehe);

  // Zum Zeichnen einer Linie: min. 2 Werte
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

  // Größten Wert oben und kleinsten Wert unten links neben den Rahmen
  // schreiben. Der Textkasten ist 20 Pixel hoch, der Text darin rechtsbündig
  // und senkrecht mittig. Das Zeichen | verknüpft die beiden Angaben
  painter.drawText(0, oben - 10, links - 5, 20,
                   Qt::AlignRight | Qt::AlignVCenter, QString::number(maxWert));
  painter.drawText(0, unten - 10, links - 5, 20,
                   Qt::AlignRight | Qt::AlignVCenter, QString::number(minWert));

  // Die Messlinie: Jeder Wert wird mit seinem Vorgänger durch eine kurze
  // gerade Linie verbunden. Viele kurze Linien ergeben zusammen das Diagramm
  //
  // Wichtig bei der Umrechnung in Pixel: erst malnehmen, dann teilen
  // Bei int schneidet das Teilen die Nachkommastellen ab (7 / 2 ergibt 3)
  // Würde man zuerst teilen, wäre die Linie am Ende deutlich zu kurz
  painter.setRenderHint(QPainter::Antialiasing); // schräge Linien glätten
  painter.setPen(QPen(QColor(30, 110, 200), 2)); // blau, 2 Pixel dick

  for (int i = 1; i < anzahl; i++) {
    // Startpunkt: der vorherige Messwert (Nummer i - 1)
    int x1 = links + (i - 1) * breite / abstaende;
    int y1 = unten - (messwerte[i - 1] - minWert) * hoehe / wertBereich;

    // Endpunkt: der aktuelle Messwert (Nummer i)
    int x2 = links + i * breite / abstaende;
    int y2 = unten - (messwerte[i] - minWert) * hoehe / wertBereich;

    painter.drawLine(x1, y1, x2, y2);
  }
}
