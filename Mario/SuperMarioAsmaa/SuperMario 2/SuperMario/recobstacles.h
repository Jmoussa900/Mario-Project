#ifndef RECOBSTACLES_H
#define RECOBSTACLES_H
#include <QGraphicsRectItem>
#include <QObject>
using namespace std;

class recobstacles: public QObject , public QGraphicsRectItem
{ Q_OBJECT
public:
    recobstacles(QGraphicsItem* parent = 0);
public slots:
    void move();
signals:
    void avoided();
};

#endif



