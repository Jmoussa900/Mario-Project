#ifndef GAME_H
#define GAME_H
#include  <QApplication>
#include <QGraphicsScene>
#include <QGraphicsView>
#include "mario.h"
#include "monster.h"
#include <QTimer>
#include <QMessageBox>
#include "cloud.h"
#include "fallitem.h"
#include "coin.h"
#include "staticobstacle.h"
#include <iostream>
#include <QAudioOutput>
#include <QMediaPlayer>
#include "store.h"

using namespace std;
class game:public QGraphicsView
{  Q_OBJECT
public:
    game(QWidget * parent=0);
    void createObstacle(int num);
    void nextLevel();
    void emptyScene();
    void storeCheck();
    void checkCollisions();
    ~game();
public slots:
    void levelEnded();
    void powerUps();

private slots:
    void checkLevelCompletion();

protected:
    void keyPressEvent(QKeyEvent *event) override;
    void placeCoinsAbove(QGraphicsItem* obstacle, int coinCount);

private:
    QGraphicsScene * scene;
    mario * Mario;
    int level;
    QTimer* levelTimer;
    QTimer * obstacleTimer;
    monster * zoombie=nullptr;
    Cloud * cloud=nullptr;
    Cloud *cloud2=nullptr;
    QTimer *coinTimer;
    QMediaPlayer* gamesound=nullptr;
    Store * store;
    int speed;
    QGraphicsPixmapItem * umbrellaItem;
    QGraphicsPixmapItem * shieldItem;
    QTimer * collisionTimer;
};

#endif
