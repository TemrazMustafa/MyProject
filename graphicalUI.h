#ifndef GRAPHICALUI_H
#define GRAPHICALUI_H

#include "abstractController.h"
#include "abstractView.h"
#include "level.h"
#include "QMainWindow"
#include <QPixmap>
#include <QMap>
#include <QLabel>
#include <QPushButton>
#include <vector>
#include <QResizeEvent>
#include "dungeonCrawler.h"
#include "level.h"
#include <QGridLayout>

class GraphicalUI : public AbstractView , public AbstractController ,public QMainWindow{
public:
    explicit GraphicalUI(QWidget* paren = nullptr);
    ~GraphicalUI();

    void draw(Level* level) override;
    int move() override;
    void switch_window();
    void set_game(DungeonCrawler* g);
    void update_status(int hp,int str,int sta);
protected:
    void keyPressEvent(QKeyEvent* event) override;
    void resizeEvent(QResizeEvent* event) override;
private:
    QMap<string,QPixmap> textures;
    vector<QLabel*> labels;
    vector<QPixmap> floors;
    vector<QPixmap> doors;
    vector<QPixmap> portals;

    QLabel* background = nullptr;
    QPixmap* hero;
    DungeonCrawler* game = nullptr;
    QGridLayout* gridLayout = nullptr;
    QWidget* centralWidget = nullptr;
    Level* level = nullptr;
    Level* currentlevel = nullptr;
    QLabel* black_bg;
    QWidget* buttonsWidget;
    QGridLayout* buttonsLayout;
    QStatusBar* bar;
    QLabel* status;

    int last_input;
    QPushButton* up= nullptr;
    QPushButton* up_right= nullptr;
    QPushButton* up_left= nullptr;
    QPushButton* down= nullptr;
    QPushButton* down_right= nullptr;
    QPushButton* down_left= nullptr;
    QPushButton* stay= nullptr;
    QPushButton* right= nullptr;
    QPushButton* left= nullptr;
    QPushButton* leave= nullptr;

private slots:
    void move_up();
    void move_up_right();
    void move_up_left();
    void move_down_right();
    void move_down_left();
    void move_right();
    void move_left();
    void move_stay();
    void move_leave();
    void move_down();

};

#endif // GRAPHICALUI_H
