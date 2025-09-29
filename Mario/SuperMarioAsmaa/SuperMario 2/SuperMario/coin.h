#ifndef COIN_H
#define COIN_H

#include <QGraphicsItem>
#include <QObject>
#include <QGraphicsSceneMouseEvent>
#include <QTimer>
#include "mario.h"

class coin : public QObject, public QGraphicsPixmapItem {
    Q_OBJECT
public:
    coin(QGraphicsItem *parent = nullptr);
public slots:
    void move();
};

#endif

