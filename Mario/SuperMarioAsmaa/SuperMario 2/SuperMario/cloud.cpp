
#include "Cloud.h"
#include "fallitem.h"
#include <QGraphicsScene>
#include <QTimer>
#include <QDebug>

Cloud::Cloud(QGraphicsItem *parent)
    : QObject(), QGraphicsPixmapItem(parent), direction(1)
{    QPixmap cloud(":/images/cloud.PNG");
    cloud = cloud.scaled(100, 60);
    setPixmap(cloud);

    stop = false;
    spawnTimer = new QTimer(this);
    connect(spawnTimer, &QTimer::timeout, this, &Cloud::spawnFallingItem);
    spawnTimer->start(2000);
    moveTimer = new QTimer(this);
    connect(moveTimer, &QTimer::timeout, this, &Cloud::moveCloud);
    moveTimer->start(50);
}

void Cloud::spawnFallingItem()
{
    if (stop) return;
     mario* mario=nullptr;
    QGraphicsItem* parent = nullptr;
    FallingItem* item = new FallingItem(mario, nullptr);
    int offsetX = rand() % static_cast<int>(boundingRect().width());
    item->setPos(x() + offsetX, y() + boundingRect().height());

    if (scene()) {
        scene()->addItem(item);
    } else {
        qDebug() << "Cloud not in scene yet!";
        delete item;
    }
}
void Cloud::tcloud()
{
    spawnTimer->stop();
    spawnTimer->start(1000);
}
void Cloud::setStop(bool s)
{
    stop = s;
}
void Cloud::moveCloud()
{
    if (stop) return;

    int speed = 2;
    setX(x() + direction * speed);
    if (scene()) {
        if (x() <= 0 || x() + boundingRect().width() >= scene()->width()) {
            direction *= -1;
        }
    }
}




