#ifndef CLOUD_H
#define CLOUD_H

#include <QObject>
#include <QGraphicsPixmapItem>
#include <QTimer>

class Cloud : public QObject, public QGraphicsPixmapItem
{
    Q_OBJECT

public:
    Cloud(QGraphicsItem *parent = nullptr);
    void setStop(bool s);
    void tcloud();

public slots:
    void spawnFallingItem();
    void moveCloud();

private:
    QTimer *spawnTimer;
    QTimer *moveTimer;
    bool stop;
    int direction;
};

#endif

