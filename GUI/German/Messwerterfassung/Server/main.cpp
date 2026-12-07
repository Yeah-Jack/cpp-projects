#include <QApplication>
#include "messwertmodel.h"
#include "netzwerkserver.h"
#include "servercontroller.h"
#include "serverwidget.h"

int main(int argc, char *argv[]) {
    QApplication app(argc, argv);
    ServerWidget view;
    MesswertModel model;
    NetzwerkServer netzwerk;
    ServerController controller(&model, &view, &netzwerk);
    view.show();
    return app.exec();
}
