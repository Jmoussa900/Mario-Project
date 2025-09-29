#ifndef MARIO_H
#define MARIO_H
#include <QObject>
#include <QKeyEvent>
#include <QGraphicsScene>
#include <QDebug>
#include <QGraphicsItem>
#include <QGraphicsPixmapItem>
#include <QGraphicsTextItem>
#include <QTimer>
#include <QList>
#include <QPixmap>
#include <QMessageBox>
#include "recobstacles.h"
#include "bullet.h"
#include "monster.h"
#include <QMediaPlayer>

using namespace std;

class mario:public QObject, public QGraphicsPixmapItem
{ Q_OBJECT
public:
    mario(QGraphicsItem * parent=0);
    void Collision();
    void TheInfo();
    void setMario(int w, int h);
    int getHealth();
    void setHealth();
    void setScore();
    int getWidth();
    int getHeight();
    int getScore();
    void bulletProtected();
    void rainProtected();
    void powerUp();
    void addHealthBar();
    void boughtUmbrella();
    void boughtShield();
    void keyPressEvent(QKeyEvent * event);
    QGraphicsTextItem * info;
    QGraphicsRectItem* healthBar;
    int getPower();

public slots:
    void createEnemy();
    void updatePosition();
     void enemyAvoided(int points);
    void enemyAvoided();
    void setLevel(int l);

signals:
    void lifeEnded();
private:
    int maxLife;
    int health;
    int level;
    int power;
    int score;
    int width,height;
    int pos_y;
    int velocityY;
    bool isJumping;
    bool isStandingOnBlock();
    QTimer * timer;
    QMediaPlayer* jumpsound;
    QMediaPlayer*gameover;
    QMediaPlayer*hitsound;
    QMediaPlayer *coinSound;};

#endif


