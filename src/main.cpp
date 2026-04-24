#include <QApplication>
#include <QDir>
#include <QMessageBox>
#include <QStandardPaths>

#include "ui/MainWindow.h"
#include "data/DatabaseManager.h"

int main(int argc, char *argv[]) {
    QApplication app(argc, argv);

    const QString appDataPath = QStandardPaths::writableLocation(QStandardPaths::AppDataLocation);
    QDir appDataDir(appDataPath);
    if (!appDataDir.exists() && !appDataDir.mkpath(".")) {
        QMessageBox::critical(nullptr, "Startup Error",
                              QString("Unable to create application directory: %1").arg(appDataPath));
        return -1;
    }

    const QString dbPath = appDataDir.filePath("inventory.db");
    if (!DatabaseManager::instance().initialize(dbPath)) {
        QMessageBox::critical(nullptr, "Database Error",
                              QString("Could not initialize database at %1").arg(dbPath));
        return -1;
    }

    MainWindow window;
    window.show();

    const int result = app.exec();
    DatabaseManager::instance().close();
    return result;
}
