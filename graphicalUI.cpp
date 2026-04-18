#include "graphicalUI.h"
#include "character.h"
#include "floor.h"
#include "portal.h"
#include <QDebug>
#include <vector>
#include <QStatusBar>
#include <QString>
#include <QEvent>
#include <QKeyEvent>

using namespace std;

GraphicalUI::GraphicalUI(QWidget* parent):
    QMainWindow(parent),game(nullptr),level(nullptr){
    setFocusPolicy(Qt::StrongFocus);

    setWindowTitle("Dungeon Crawler");
    resize(900,700);

    bar = new QStatusBar(this);
    this->setStatusBar(bar);

    status = new QLabel("HP: 0 | STR: 0 | STA: 0");
    status->setStyleSheet("background-color: black; color:white;");
    status->setAlignment(Qt::AlignCenter);

    bar->addPermanentWidget(status,1);

    floors.push_back(QPixmap("textures/floor/floor1.png"));
    floors.push_back(QPixmap("textures/floor/floor2.png"));
    floors.push_back(QPixmap("textures/floor/floor3.png"));
    floors.push_back(QPixmap("textures/floor/floor4.png"));
    floors.push_back(QPixmap("textures/floor/floor5.png"));

    doors.push_back(QPixmap("textures/doors/door1.png"));

    portals.push_back(QPixmap("textures/portal/portal1.png"));
    portals.push_back(QPixmap("textures/portal/portal2.png"));
    portals.push_back(QPixmap("textures/portal/portal3.png"));


    textures["#"] = QPixmap("textures/wall/wall1.png");
    textures["?"] = QPixmap("textures/switch.png");
    textures["_"] = QPixmap("textures/pit.png");
    textures["<"] = QPixmap("textures/ramp.png");
    textures["/"] = QPixmap("textures/doors/door2.png");
    textures["X"] = QPixmap("textures/doors/door1.png");
    textures["L"] = QPixmap("textures/levelchanger.png");
    textures["G"] = QPixmap("textures/zombie/zombie_left.png");
    textures["C"] = QPixmap("textures/chest.png");
    last_input = 5;

    black_bg = new QLabel(this);
    black_bg->setGeometry(0,0,width(),height());
    black_bg->setStyleSheet("background-color: black;");
    black_bg->lower();

    background = new QLabel(this);
    background->setGeometry(0, 0, width(), height()-bar->height());
    background->setPixmap(QPixmap("textures/bloody_frame.png").scaled(
        width(),height(),
        Qt::IgnoreAspectRatio,
        Qt::SmoothTransformation));

    background->lower();

    centralWidget = new QWidget(this);
    centralWidget->move(20, 20);
    centralWidget->setStyleSheet("background-color: transparent;");
    centralWidget->setAttribute(Qt::WA_TranslucentBackground);

    gridLayout = new QGridLayout(centralWidget);
    gridLayout->setSpacing(0);
    gridLayout->setContentsMargins(0,50,0,0);

    up        = new QPushButton(this);
    up_right  = new QPushButton(this);
    up_left   = new QPushButton(this);
    down      = new QPushButton(this);
    down_right= new QPushButton(this);
    down_left = new QPushButton(this);
    stay      = new QPushButton(this);
    right     = new QPushButton(this);
    left      = new QPushButton(this);
    leave     = new QPushButton(this);



    connect(up_right,&QPushButton::clicked,this,&GraphicalUI::move_up_right);
    connect(up,&QPushButton::clicked,this,&GraphicalUI::move_up);
    connect(up_left,&QPushButton::clicked,this,&GraphicalUI::move_up_left);
    connect(right,&QPushButton::clicked,this,&GraphicalUI::move_right);
    connect(left,&QPushButton::clicked,this,&GraphicalUI::move_left);
    connect(down_right,&QPushButton::clicked,this,&GraphicalUI::move_down_right);
    connect(down_left,&QPushButton::clicked,this,&GraphicalUI::move_down_left);
    connect(down,&QPushButton::clicked,this,&GraphicalUI::move_down);
    connect(stay,&QPushButton::clicked,this,&GraphicalUI::move_stay);
    connect(leave,&QPushButton::clicked,this,&GraphicalUI::move_leave);

    int btn_size = width()*0.05;
    int btns_h = width()*0.80;
    int btns_v = height()*0.5;
    up_left->setGeometry(btns_h, btns_v,btn_size,btn_size);
    up->setGeometry(btn_size + btns_h, btns_v,btn_size,btn_size);
    up_right->setGeometry(btns_h + 2*btn_size, btns_v,btn_size,btn_size);

    left->setGeometry(btns_h,btns_v+btn_size,btn_size,btn_size);
    stay->setGeometry(btn_size + btns_h,btns_v+btn_size,btn_size,btn_size);
    right->setGeometry(btns_h + 2*btn_size,btns_v+btn_size,btn_size,btn_size);

    down_left->setGeometry(btns_h,btns_v+2*btn_size,btn_size,btn_size);
    down->setGeometry(btn_size + btns_h,btns_v+2*btn_size, btn_size,btn_size);
    down_right->setGeometry(btns_h + 2*btn_size,btns_v+2*btn_size,btn_size,btn_size);
    up_right->setIcon(QIcon("textures/arrows/arrow_up_right"));
    up_right->setIconSize(QSize(btn_size,btn_size));
    up_left->setIcon(QIcon("textures/arrows/arrow_up_left"));
    up_left->setIconSize(QSize(btn_size,btn_size));
    up->setIcon(QIcon("textures/arrows/arrow_up"));
    up->setIconSize(QSize(btn_size,btn_size));
    down_right->setIcon(QIcon("textures/arrows/arrow_down_right"));
    down_right->setIconSize(QSize(btn_size,btn_size));
    down_left->setIcon(QIcon("textures/arrows/arrow_down_left"));
    down_left->setIconSize(QSize(btn_size,btn_size));
    down->setIcon(QIcon("textures/arrows/arrow_down"));
    down->setIconSize(QSize(btn_size,btn_size));
    right->setIcon(QIcon("textures/arrows/arrow_right"));
    right->setIconSize(QSize(btn_size,btn_size));
    left->setIcon(QIcon("textures/arrows/arrow_left"));
    left->setIconSize(QSize(btn_size,btn_size));
    stay->setIcon(QIcon("textures/arrows/arrow_skip"));
    stay->setIconSize(QSize(btn_size,btn_size));

    up->raise();
    up_left->raise();
    up_right->raise();
    left->raise();
    stay->raise();
    right->raise();
    down_left->raise();
    down->raise();
    down_right->raise();
}

GraphicalUI::~GraphicalUI(){
    for(QLabel* lbl : labels){
        delete lbl;
    }
}


void GraphicalUI::draw(Level* level) {
    if(level == nullptr) return;
    this->level = level;


    int v_margin = height()*0.9;
    int h_margin = width()*0.8;

    int tile_height = v_margin/level->get_height();
    int tile_width =  h_margin/level->get_width();

    centralWidget->setFixedSize(level->get_width()*tile_width,level->get_height()*tile_height);


    for(QLabel* lbl : labels) delete lbl;
    labels.clear();

    for(int i = 0; i < level->get_height(); i++) {
        for(int j = 0; j < level->get_width(); j++) {
            const Tile* tile = level->getTile(i, j);
            if(tile == nullptr) continue;

            QLabel* label = new QLabel();
            string tex = tile->getTexture();

            if(tex == "."){
                Floor* floor = dynamic_cast<Floor*>(level->get_tiles()[i][j]);
                if(floor){
                    int floor_value = floor->getVariant();
                    label->setPixmap(floors.at(floor_value).scaled(tile_width,tile_height,
                                                                   Qt::IgnoreAspectRatio,
                                                                   Qt::SmoothTransformation));
                }
                }

            else if(tex == "O"){
                Portal* portal = dynamic_cast<Portal*>(level->get_tiles()[i][j]);
                    if(portal){
                int portals_value = portal->get_variant();
                label->setPixmap(portals.at(portals_value).scaled(tile_width,tile_height,
                                                               Qt::IgnoreAspectRatio,
                                                               Qt::SmoothTransformation));
            }
                }
            else{
                label->setPixmap(textures[tex].scaled(tile_width, tile_height,
                                                      Qt::IgnoreAspectRatio,
                                                      Qt::SmoothTransformation));
            }
            label->setFixedSize(tile_width,tile_height);

                gridLayout->addWidget(label,i,j);
                labels.push_back(label);
        }
    }
    if(level != nullptr){
        for(Character* c : level->get_characters()){
            if(!c) continue;

            Tile* t = c->getTile();
            if(!t) continue;

            int row = t->getRow();
            int col = t->getColumn();

            QLabel* charLabel = new QLabel();

            if(game && c == game->getCharacter()){
                int dir = c->get_moveDirection();
                QPixmap tex = c->get_chars(dir);
                charLabel->setPixmap(
                    tex.scaled(tile_width, tile_height,
                               Qt::IgnoreAspectRatio,
                               Qt::SmoothTransformation)
                    );
            }
            else{
                QPixmap tex = textures[c->getTexture()];
                charLabel->setPixmap(
                    tex.scaled(tile_width, tile_height,
                               Qt::IgnoreAspectRatio,
                               Qt::SmoothTransformation)
                    );
            }

            charLabel->setFixedSize(tile_width, tile_height);
            gridLayout->addWidget(charLabel, row, col);
            labels.push_back(charLabel);

            if(t->getTexture() == "_")
                charLabel->lower();
            else
                charLabel->raise();
        }
    }

    }


int GraphicalUI::move() {
    return last_input;
}

void GraphicalUI::switch_window(){
    show();
}

void GraphicalUI::move_up(){

    last_input = 8;
    game->turn(last_input);
}

void GraphicalUI::move_up_right(){
    last_input = 9;
    game->turn(last_input);
}

void GraphicalUI::move_up_left(){
    last_input = 7;
    game->turn(last_input);
}

void GraphicalUI::move_down_right(){
    last_input = 3;
    game->turn(last_input);
}

void GraphicalUI::move_down_left(){
    last_input = 1;
    game->turn(last_input);
}

void GraphicalUI::move_right(){
    last_input = 6;
    game->turn(last_input);
}

void GraphicalUI::move_left(){
    last_input = 4;
    game->turn(last_input);
}

void GraphicalUI::move_stay(){
    last_input = 5;
    game->turn(last_input);
}

void GraphicalUI::move_leave(){
    last_input = 0;
    game->turn(last_input);
}

void GraphicalUI::move_down(){
    last_input = 2;
    game->turn(last_input);
}


void GraphicalUI::resizeEvent(QResizeEvent* event)
{
    int btn_size = width()*0.05;
    int btns_h = width()*0.83;
    int btns_v = height()*0.5;
    up_left->setGeometry(btns_h, btns_v,btn_size,btn_size);
    up->setGeometry(btn_size + btns_h, btns_v,btn_size,btn_size);
    up_right->setGeometry(btns_h + 2*btn_size, btns_v,btn_size,btn_size);

    left->setGeometry(btns_h,btns_v+btn_size,btn_size,btn_size);
    stay->setGeometry(btn_size + btns_h,btns_v+btn_size,btn_size,btn_size);
    right->setGeometry(btns_h + 2*btn_size,btns_v+btn_size,btn_size,btn_size);

    down_left->setGeometry(btns_h,btns_v+2*btn_size,btn_size,btn_size);
    down->setGeometry(btn_size + btns_h,btns_v+2*btn_size, btn_size,btn_size);
    down_right->setGeometry(btns_h + 2*btn_size,btns_v+2*btn_size,btn_size,btn_size);

    up_right->setIcon(QIcon("textures/arrows/arrow_up_right"));
    up_right->setIconSize(QSize(btn_size,btn_size));
    up_left->setIcon(QIcon("textures/arrows/arrow_up_left"));
    up_left->setIconSize(QSize(btn_size,btn_size));
    up->setIcon(QIcon("textures/arrows/arrow_up"));
    up->setIconSize(QSize(btn_size,btn_size));
    down_right->setIcon(QIcon("textures/arrows/arrow_down_right"));
    down_right->setIconSize(QSize(btn_size,btn_size));
    down_left->setIcon(QIcon("textures/arrows/arrow_down_left"));
    down_left->setIconSize(QSize(btn_size,btn_size));
    down->setIcon(QIcon("textures/arrows/arrow_down"));
    down->setIconSize(QSize(btn_size,btn_size));
    right->setIcon(QIcon("textures/arrows/arrow_right"));
    right->setIconSize(QSize(btn_size,btn_size));
    left->setIcon(QIcon("textures/arrows/arrow_left"));
    left->setIconSize(QSize(btn_size,btn_size));
    stay->setIcon(QIcon("textures/arrows/arrow_skip"));
    stay->setIconSize(QSize(btn_size,btn_size));

    background->setGeometry(0, 0, width(), height()-bar->height());
    background->setPixmap(
        QPixmap("textures/bloody_frame.png")
            .scaled(background->size(), Qt::IgnoreAspectRatio, Qt::SmoothTransformation)
        );

    background->raise();

    black_bg->setGeometry(0,0,width(),height());
    black_bg->setStyleSheet("background-color: black;");
    black_bg->lower();

    if(level != nullptr) draw(level);
    QMainWindow::resizeEvent(event);
    up->raise();
    up_left->raise();
    up_right->raise();
    left->raise();
    right->raise();
    down->raise();
    down_left->raise();
    down_right->raise();
    stay->raise();
    leave->raise();
}


void GraphicalUI::set_game(DungeonCrawler* g){
    game = g;
}

void GraphicalUI::update_status(int hp,int str,int sta){

    status->setText("HP: " +QString::number(hp) +
                    " | STR: "+QString::number(str) +
                    " | STA: " + QString::number(sta));
}

void GraphicalUI::keyPressEvent(QKeyEvent* event)
{
    if(!game) return;

    switch(event->key())
    {
    case Qt::Key_1: game->turn(1); break;
    case Qt::Key_2: game->turn(2); break;
    case Qt::Key_3: game->turn(3); break;
    case Qt::Key_4: game->turn(4); break;
    case Qt::Key_5: game->turn(5); break;
    case Qt::Key_6: game->turn(6); break;
    case Qt::Key_7: game->turn(7); break;
    case Qt::Key_8: game->turn(8); break;
    case Qt::Key_9: game->turn(9); break;

    case Qt::Key_O:
        game->saveGame("savegame.json");
        qDebug() << "game saved";
        break;

    case Qt::Key_L:
        game->loadGame("savegame.json");
        game->getUI()->draw(game->get_current_Map());
        qDebug() << "game loaded";
        break;

    default:
        QMainWindow::keyPressEvent(event);
    }
}
