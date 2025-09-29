#include "StaticObstacle.h"

StaticObstacle::StaticObstacle(ObstacleType type, QGraphicsItem *parent)
    : QGraphicsPixmapItem(parent), obstacleType(type) {
    updatePixmap();
}

void StaticObstacle::setObstacleType(ObstacleType type) {
    obstacleType = type;
    updatePixmap();
}

void StaticObstacle::updatePixmap() {
    switch (obstacleType) {
    case Block:
        setPixmap(QPixmap(":/images/block.png").scaled(60, 60));
        break;
    case Brick:
        setPixmap(QPixmap(":/images/brick.jpg"));
        break;
    case Wall:
        setPixmap(QPixmap(":/images/wall.png").scaled(60,500));
        break;
    }
}








