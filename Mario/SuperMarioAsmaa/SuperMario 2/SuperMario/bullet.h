#ifndef BULLET_H
#define BULLET_H

#include <QGraphicsItem>
#include <QObject>
#include <QGraphicsScene>
#include <QDebug>


class mario;

class Bullet: public QObject, public QGraphicsRectItem
{
    Q_OBJECT
public:
    Bullet(mario *player);

public slots:
    void move();

private:
    mario *player;

signals:
    void avoided();
};

#endif

