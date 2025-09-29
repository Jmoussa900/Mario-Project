#ifndef FALLINGITEM_H
#define FALLINGITEM_H

#include <QGraphicsPixmapItem>
#include <QObject>
#include <QTimer>
#include "mario.h"

class FallingItem : public QObject, public QGraphicsPixmapItem {
    Q_OBJECT

public:
    FallingItem(mario* player,QGraphicsItem* parent);

public slots:
    void fall();

private:
    int speed;
    mario* player;

};

#endif




