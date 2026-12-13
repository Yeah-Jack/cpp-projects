#include <QApplication>
#include "stationcontroller.h"
#include "stationmodel.h"
#include "stationview.h"

int main(int argc, char *argv[])
{
  QApplication app(argc, argv);
  StationModel model;
  StationView view;
  StationController controller(&model, &view);
  view.show();
  return app.exec();
}
