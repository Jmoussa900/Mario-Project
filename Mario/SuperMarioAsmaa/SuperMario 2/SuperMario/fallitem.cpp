#include "fallitem.h"
#include "Mario.h"
#include <QGraphicsScene>
#include <QList>

FallingItem::FallingItem(mario* player, QGraphicsItem* parent) : QGraphicsPixmapItem(parent), speed(1), player(player) {
    setPixmap(QPixmap(":/images/waterdrops.PNG").scaled(30, 30, Qt::KeepAspectRatio, Qt::SmoothTransformation));

    QTimer *timer = new QTimer(this);
    connect(timer, &QTimer::timeout, this, &FallingItem::fall);
    timer->start(100);}

    void FallingItem:: fall()
    {
        if(!scene()){
            deleteLater();
            return;
        }//chatgpt for crash

        QList<QGraphicsItem *> colliding_items = collidingItems();

        for (QGraphicsItem *item : colliding_items) {
            mario *enemy = dynamic_cast<mario *>(item);
            if(!item){continue;}
            while (enemy){
                enemy->setScore();
                scene()->removeItem(this);
                enemy->setHealth();
                this->deleteLater();// from chatgpt
                break;
                qDebug() << "item hit something";}}

        setPos(x(),y()+10);
        if (pos().x() < 0){
            qDebug() << "FallingItem missed, emitting avoided(50), player is" << (void*)player;
            scene()->removeItem(this);
            this->deleteLater();}}

