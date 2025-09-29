#include "monster.h"
#include "mario.h"
#include <QGraphicsScene>
#include <stdlib.h>
#include <ctime>
#include <QDebug>

monster::monster(mario* player, QGraphicsItem* parent):player(player) {
    QPixmap zoombie(":/images/zoombie.PNG");
    zoombie = zoombie.scaledToWidth(200);
    zoombie = zoombie.scaledToHeight(200);
    setPixmap(zoombie);
    stop=false;
    shootTimer = new QTimer(this);}

void monster::shoot()
{if(!this||!scene()||stop)
        return; //chatgpt bc the process used to crash at the end
    Bullet* bullet = new Bullet(player);
    std::srand(std::time(nullptr));
    int x= 370 +rand()%101;
    bullet->setPos(500, x);
    scene()->addItem(bullet);
    QObject::connect(bullet, &Bullet::avoided, [this]() {
        if (player) {
            player->enemyAvoided(70);
        }});
    scene()->update();
    if(stop){
        shootTimer->stop();
        scene()->removeItem(bullet);
    }
    qDebug() << "Bullet spawned at:" << bullet->pos() << "Scene rect:" << scene()->sceneRect();
}

void monster::setStop(bool s)
{
    stop=s;
}
void monster::timer()
{
    connect(shootTimer, &QTimer::timeout, this, &monster::shoot);
    shootTimer->start(1000);
}

