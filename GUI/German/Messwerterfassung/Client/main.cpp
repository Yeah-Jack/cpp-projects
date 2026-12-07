#include <QApplication>
#include "clientcontroller.h"
#include "clientmodel.h"
#include "clientwidget.h"
#include "netzwerkclient.h"

int main(int argc, char *argv[]) {
  QApplication app(argc, argv);

  ClientWidget view;
  ClientModel model;
  NetzwerkClient netzwerk;
  ClientController controller(&model, &view, &netzwerk);

  view.show();
  return app.exec();
}
