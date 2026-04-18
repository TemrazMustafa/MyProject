#ifndef GAMEOVER_H
#define GAMEOVER_H

#include <QMainWindow>
#include <QPushButton>
#include <QLabel>

namespace Ui {
class GameOver;
}

class GameOver : public QMainWindow
{
    Q_OBJECT

public:
    explicit GameOver(QWidget *parent = nullptr);
    ~GameOver();

private:
    Ui::GameOver *ui;
    QPushButton* gameover;
    QLabel* gameover_screen;
private slots:
    void ongameover_button();
};

#endif // GAMEOVER_H
