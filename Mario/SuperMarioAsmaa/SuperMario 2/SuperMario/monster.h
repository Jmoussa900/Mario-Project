#ifndef MONSTER_H
#define MONSTER_H
#include <QGraphicsPixmapItem>
#include <QObject>
#include "bullet.h"
#include <QTimer>
class monster: public QObject , public QGraphicsPixmapItem
{ Q_OBJECT
public:
    explicit monster(mario* player, QGraphicsItem* parent = nullptr);
    void shoot();
    void setStop(bool s);
    void timer();
private:
    QTimer * shootTimer;
    bool stop;
    mario* player;};

#endif

