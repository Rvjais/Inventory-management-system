#ifndef SIDEBAR_H
#define SIDEBAR_H

#include <QWidget>
#include <QMap>
#include <QVector>
#include <QPair>

class QPushButton;
class QVBoxLayout;

class Sidebar : public QWidget {
    Q_OBJECT
public:
    explicit Sidebar(QWidget *parent = nullptr);
    void setActivePage(const QString &pageId);

signals:
    void navigationRequested(const QString &pageId);

private:
    void addSection(const QString &title, const QVector<QPair<QString, QString>> &items);
    void onButtonClicked(const QString &pageId);

    QVBoxLayout *m_navLayout;
    QMap<QString, QPushButton *> m_buttons;
    QString m_activePageId;
};

#endif
