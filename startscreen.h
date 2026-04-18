#ifndef STARTSCREEN_H
#define STARTSCREEN_H

#include "dungeonCrawler.h"
#include <QDialog>
#include <QLabel>
#include <QPushButton>

class DungeonCrawler;
class MainWindow;
namespace Ui {
class startScreen;
}

class startScreen : public QDialog
{
    Q_OBJECT

public:
    explicit startScreen(QWidget *parent = nullptr);
    ~startScreen();

private:
    Ui::startScreen *ui;
    QLabel* background;
    QPushButton* startbutton;
    DungeonCrawler* gui;
private slots:
    void onStartGameRequest();
};

#endif // STARTSCREEN_H
