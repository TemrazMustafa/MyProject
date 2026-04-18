#include "startscreen.h"
#include "graphicalUI.h"
#include "ui_startscreen.h"
#include <QIcon>
#include "dungeonCrawler.h"

startScreen::startScreen(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::startScreen)
{
    ui->setupUi(this);
    setFixedSize(900,700);
    setStyleSheet("background-color: black;");

    background = new QLabel(this);
    background->setGeometry(0,0,900,700);
    background->setPixmap(QPixmap("textures/startscreen.png"));
    background->setScaledContents(true);
    background->lower();

    startbutton = new QPushButton(this);
    startbutton->setGeometry(350,500,200,100);

    startbutton->setIcon(QIcon("textures/new_game_button.png"));
    startbutton->raise();
    QSize size = startbutton->size();
    startbutton->setIconSize(size);
    startbutton->setStyleSheet("border: none; background-color: transparent;");

   QWidget::setStyleSheet("background-color: black;");

    connect(startbutton,&QPushButton::clicked,this,&startScreen::onStartGameRequest);
}
void startScreen::onStartGameRequest(){
    this->hide();
    DungeonCrawler* game = new DungeonCrawler();
    game->getGraphicalUI()->switch_window();
    game->getUI()->draw(game->get_current_Map());
}
startScreen::~startScreen()
{
    delete ui;
}

