#include <QApplication>
#include "servercontroller.h"
#include "servermodel.h"
#include "serverview.h"

int main(int argc, char *argv[])
{
  QApplication app(argc, argv);
  ServerModel model;
  ServerView view;
  ServerController controller(&model, &view);
  view.show();
  return app.exec();
}
