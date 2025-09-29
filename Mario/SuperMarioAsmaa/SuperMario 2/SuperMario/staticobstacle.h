#ifndef STATICOBSTACLE_H
#define STATICOBSTACLE_H

#include <QGraphicsPixmapItem>
#include <QPixmap>

enum ObstacleType { Block, Brick, Wall };

class StaticObstacle : public QGraphicsPixmapItem {
public:
    StaticObstacle(ObstacleType type = Block, QGraphicsItem *parent = nullptr);

    void setObstacleType(ObstacleType type);
private:
    void updatePixmap();

    ObstacleType obstacleType;
};

#endif
