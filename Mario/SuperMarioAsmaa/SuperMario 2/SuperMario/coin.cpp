#include "coin.h"
#include <QPixmap>
#include <QGraphicsSceneMouseEvent>

coin::coin(QGraphicsItem *parent) : QObject(), QGraphicsPixmapItem() {
    setPixmap(QPixmap(":/images/coin.PNG").scaled(70, 70, Qt::KeepAspectRatio, Qt::SmoothTransformation));

    QTimer * timer = new QTimer();
    connect(timer, SIGNAL(timeout()),this,SLOT (move()));
    timer->start(40);
}

void coin::move() {
    if (!scene()) return;

QList<QGraphicsItem *> colliding_items = collidingItems();
    for (QGraphicsItem *item : colliding_items) {
        mario *enemy = dynamic_cast<mario *>(item);
        if (enemy) {
            enemy->powerUp();

            if (scene()) scene()->removeItem(this);
            this->deleteLater();
            return; }}

    setPos(x() - 5, y());
    if (x() < 0 && scene()) {
        scene()->removeItem(this);
        this->deleteLater();
    }
}




