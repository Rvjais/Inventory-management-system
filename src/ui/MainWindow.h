#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QMap>

class QStackedWidget;
class Sidebar;
class ProductService;

class MainWindow : public QMainWindow {
    Q_OBJECT
public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow() override = default;

private slots:
    void onNavigationRequested(const QString &pageId);

private:
    void setupUi();
    void registerPages();
    QWidget *createPlaceholderPage(const QString &title, const QString &desc = QString());

    Sidebar *m_sidebar;
    QStackedWidget *m_stackedWidget;
    QMap<QString, int> m_pageIndex; // pageId -> stack index

    // Services (owned by MainWindow)
    ProductService *m_productService;
};

#endif // MAINWINDOW_H
