#include "clientmodel.h"

/**
 * @brief Ersetzt die gespeicherte Messreihe durch eine neue.
 * @param neueWerte Die neue Messreihe.
 */
void ClientModel::setzeMesswerte(const QList<int> &neueWerte) {
  werte = neueWerte;
}

/**
 * @brief Liefert die gespeicherte Messreihe.
 * @return Liste mit allen Messwerten (leer, wenn noch nichts empfangen wurde).
 */
QList<int> ClientModel::messwerte() { return werte; }

/**
 * @brief Liefert die Anzahl der gespeicherten Messwerte.
 * @return Anzahl der Messwerte.
 */
int ClientModel::anzahl() { return werte.size(); }

/**
 * @brief Sucht den kleinsten Messwert.
 * @return Der kleinste Wert, oder 0, wenn keine Werte da sind.
 */
int ClientModel::kleinsterWert() {
  if (werte.isEmpty()) {
    return 0;
  }

  // Mit dem ersten Wert anfangen und jeden weiteren damit vergleichen
  int kleinster = werte[0];
  for (int i = 1; i < werte.size(); i++) {
    if (werte[i] < kleinster) {
      kleinster = werte[i];
    }
  }
  return kleinster;
}

/**
 * @brief Sucht den größten Messwert.
 * @return Der größte Wert, oder 0, wenn keine Werte da sind.
 */
int ClientModel::groessterWert() {
  if (werte.isEmpty()) {
    return 0;
  }

  // Mit dem ersten Wert anfangen und jeden weiteren damit vergleichen
  int groesster = werte[0];
  for (int i = 1; i < werte.size(); i++) {
    if (werte[i] > groesster) {
      groesster = werte[i];
    }
  }
  return groesster;
}
