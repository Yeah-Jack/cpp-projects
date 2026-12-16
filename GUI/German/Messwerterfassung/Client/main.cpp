#include "clientcontroller.h"
#include "clientmodel.h"
#include "clientview.h"
#include <QApplication>

int main(int argc, char *argv[]) {
  QApplication app(argc, argv);
  ClientModel model;
  ClientView view;
  ClientController controller(&model, &view);
  view.show();
  return app.exec();
}
