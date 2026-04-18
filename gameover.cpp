#include "gameover.h"
#include "ui_gameover.h"
#include "startscreen.h"

class startScreen;

GameOver::GameOver(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::GameOver)
{
    ui->setupUi(this);
    setFixedSize(900,700);
    setStyleSheet("background-color : black");

    gameover_screen = new QLabel(this);
    gameover_screen->setGeometry(0,0,900,700);
    gameover_screen->setPixmap(QPixmap("textures/gameover.png"));
    gameover_screen->setScaledContents(true);

    gameover = new QPushButton(this);
    gameover->setGeometry(350,500,200,100);
    gameover->setIcon(QIcon("textures/new_game_button.png"));
    QSize size = gameover->size();
    gameover->setIconSize(size);
    gameover->setStyleSheet("border: none; background-color: transparent;");
    gameover->raise();
    QWidget::setStyleSheet("background-color: black;");

    connect(gameover,&QPushButton::clicked,this,& GameOver::ongameover_button);

}
GameOver::~GameOver()
{
    delete ui;
}
void GameOver::ongameover_button(){
    this->hide();
    startScreen* s = new startScreen();
    s->show();
}
