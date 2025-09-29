#include "recobstacles.h"
#include <QGraphicsScene>
#include <QTimer>
#include <QDebug>

recobstacles::recobstacles(QGraphicsItem* parent) {
    setRect(0,0,50,50);
    QPen redPen(Qt::red);
    redPen.setWidth(3);
    QBrush redBrush(Qt::red);
    setPen(redPen);
    setBrush(redBrush);
    setPos(800,455);
    QTimer * timer = new QTimer();
    connect(timer, SIGNAL(timeout()),this,SLOT (move()));
    timer->start(20);}

void recobstacles::move() {
    setPos(x() - 5, y());

    if (x() + rect().width() < 0) {
        scene()->removeItem(this);
        emit avoided();
        delete this;
    }
}


