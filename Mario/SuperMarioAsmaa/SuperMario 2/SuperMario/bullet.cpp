#include"bullet.h"
#include <QTimer>
#include <QList>
#include "mario.h"

Bullet::Bullet(mario *player):player(player) {
    setRect(0,0,10,20);
    QPen greenPen(Qt::green);
    greenPen.setWidth(3);
    QBrush greenBrush(Qt::green);
    setPen(greenPen);
    setBrush(greenBrush);

    QTimer * timer = new QTimer();
    connect(timer, SIGNAL(timeout()),this,SLOT (move()));
    timer->start(50);
}

void Bullet:: move()
{
    if(!scene()){
        deleteLater();
        return;
    }//chatgpt (crashing thing)

    QList<QGraphicsItem *> colliding_items = collidingItems();
    for (QGraphicsItem *item : colliding_items) {
        mario *enemy = dynamic_cast<mario *>(item);
        if(!item){continue;} //chatgpt
        if(enemy){
            enemy->setScore();
            scene()->removeItem(this);
            enemy->setHealth();
            this->deleteLater();
            break;
        }
    }
    setPos(x()-10, y());
    if (pos().x() < 0 && scene()){
        if (player) {
            player->enemyAvoided(100);
        }
        scene()->removeItem(this);
        this->deleteLater();
    }
}


