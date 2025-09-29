#include "game.h"
#include<QTime>
#include <QGraphicsScene>
#include <algorithm>  // for std::max

game::game(QWidget *parent){
    QMediaPlayer *gamesound = new QMediaPlayer(this);
    QAudioOutput *audioOutput = new QAudioOutput(this);
    gamesound->setAudioOutput(audioOutput);
    gamesound->setSource(QUrl("qrc:/sounds/mario.mp3"));
    gamesound->setLoops(QMediaPlayer::Infinite);
    gamesound->play();
    scene=new QGraphicsScene();
    scene->setSceneRect(0, 0, 800, 600);
    setFixedSize(800,600);
    setScene(scene);
    setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    level=1;
    speed=2500;
    Mario = new mario();
    Mario->setMario(100,100);
    scene->addItem(Mario);
    Mario->addHealthBar();
    Mario->setFlag(QGraphicsItem::ItemIsFocusable);
    Mario->setFocus();
    Mario->TheInfo();
    createObstacle(level);
    //created a timer that runs every 3000 millisecond to release the obstacles
    obstacleTimer = new QTimer();
    disconnect(obstacleTimer, &QTimer::timeout, nullptr, nullptr);
    connect(obstacleTimer, &QTimer::timeout, this, [this]() {
        this->createObstacle(level);
    });
    obstacleTimer->start(speed);

    connect(Mario, SIGNAL(lifeEnded()),
            this, SLOT(levelEnded()));

    levelTimer = new QTimer(this);
    connect(levelTimer, &QTimer::timeout, this, &game::checkLevelCompletion);
    levelTimer->start(30000);

    coinTimer = new QTimer(this);
    connect(coinTimer, &QTimer::timeout, this, &game::powerUps);
    coinTimer->start(8000);

    zoombie = new monster(Mario);
    cloud = new Cloud ();
    cloud2 = new Cloud();

    QPixmap umberallaImage(":/images/umbrella.PNG");
    umberallaImage=umberallaImage.scaled(200,200);
    umbrellaItem = new QGraphicsPixmapItem;
    umbrellaItem->setPos(Mario->x(), Mario->y()+20);
    umbrellaItem->setPixmap(umberallaImage);
    store=new Store(nullptr,Mario->getPower());
    umbrellaItem->setFlag(QGraphicsItem::ItemIsMovable, false);
    umbrellaItem->setFlag(QGraphicsItem::ItemIsFocusable, false);
    umbrellaItem->setShapeMode(QGraphicsPixmapItem::BoundingRectShape);


    QPixmap shieldImage(":/images/sheildsideview.png");
    shieldImage=shieldImage.scaled(200,200);
    shieldItem = new QGraphicsPixmapItem;
    shieldItem->setPos(Mario->x()+100,Mario->y()-50);
    shieldItem->setPixmap(shieldImage);
    shieldItem->setFlag(QGraphicsItem::ItemIsMovable, false);
    shieldItem->setFlag(QGraphicsItem::ItemIsFocusable, false);
    shieldItem->setShapeMode(QGraphicsPixmapItem::BoundingRectShape);
    shieldItem->setTransformationMode(Qt::SmoothTransformation);
    //QRectF shieldRect = shieldItem->boundingRect();  // Local coordinates
    //QRectF sceneShieldRect = shieldItem->sceneBoundingRect();


    collisionTimer = new QTimer(this);
    connect(collisionTimer, &QTimer::timeout, this, &game::checkCollisions);
    collisionTimer->start(16);
};

void game::checkCollisions() {
    if (shieldItem && shieldItem->isVisible()) {
        QList<QGraphicsItem*> colliding = shieldItem->collidingItems();
        for (QGraphicsItem* item : colliding) {
            if (Bullet* bullet = dynamic_cast<Bullet*>(item)) {
                scene->removeItem(bullet);
                delete bullet;
                Mario->bulletProtected();
                qDebug() << "Shield blocked bullet!";
            }
        }
    }
    if (umbrellaItem && umbrellaItem->isVisible()) {
    QList<QGraphicsItem*> colliding = umbrellaItem->collidingItems();
    for (QGraphicsItem* item : colliding) {
        if (dynamic_cast<FallingItem*>(item)) {
            // Block the enemy/bullet
            delete item; // Example: Destroy the dropps
            Mario->rainProtected();
            qDebug() << "Umbrella blocked an attack!";
        }
    }
    }
}//I had this originally in the createObstacle like the umbrella one but not all bullet/rain were detected in the collision so after doing research,
// it was recomended to make it it's own function connect it to a timer

void game::keyPressEvent(QKeyEvent *event) {
    Mario->keyPressEvent(event);
    centerOn(Mario);

    scene->setSceneRect(Mario->x() - 100, 0, 800, 600);
    Mario->info->setPos(Mario->x() + 250,50);
    Mario->healthBar->setPos(Mario->x(),50);
    if(umbrellaItem->isVisible()){
        umbrellaItem->setPos(Mario->x()-50,Mario->y()-90);
    }
    if(shieldItem->isVisible()){
        shieldItem->setPos(Mario->x()+100,Mario->y()-50);
    }
}

void game::levelEnded()
{
    emptyScene();
    obstacleTimer->stop();
    QMessageBox::information(nullptr, "End of Level", "Level was not finished successfully.\nFinal Score: " + QString::number(Mario->getScore()));
    Mario->setMario(100,100);
    Mario->TheInfo();
    levelTimer->start(30000);
    obstacleTimer->start(speed);}

void game::checkLevelCompletion()
{
    scene->removeItem(shieldItem);
    scene->removeItem(umbrellaItem);
    if(Mario->getPower()>=5 && level!=5){
        storeCheck();
    }
     if(Mario->getHealth()>0){
        nextLevel();
    }

}

void game::createObstacle(int num)
{ if (num < 1 || num > 5) return;
    if(num==1){
        QPixmap backgroundImage(":/images/background 6.JPG");
        backgroundImage = backgroundImage.scaled(scene->width(), scene->height(),
                                                 Qt::IgnoreAspectRatio, Qt::SmoothTransformation);
        scene->setBackgroundBrush(backgroundImage);
        Mario->createEnemy();
    }
    else if (num==2){
        QPixmap backgroundImage(":/images/background 7.jpg");
        backgroundImage = backgroundImage.scaled(scene->width(), scene->height(),
                                                 Qt::IgnoreAspectRatio, Qt::SmoothTransformation);
        scene->setBackgroundBrush(backgroundImage);
        scene->addItem(cloud);
        cloud->setPos(200,50);
        cloud->setZValue(10);
        cloud->setStop(false);
        cloud->tcloud();
        if (!cloud2) {
            cloud2 = new Cloud();
        }

        scene->addItem(cloud2);
        cloud2->setPos(500, 80);
        cloud2->setZValue(10);
        cloud2->setStop(false);
        cloud2->tcloud();
        Mario->createEnemy();

    }
        else if(num == 3) {
        QPixmap backgroundImage(":/images/background.png");
        backgroundImage = backgroundImage.scaled(scene->width(), scene->height(),
                                                 Qt::IgnoreAspectRatio, Qt::SmoothTransformation);
        scene->setBackgroundBrush(backgroundImage);

        StaticObstacle *block0 = new StaticObstacle(Block);
        block0->setPos(60, 200);
        scene->addItem(block0);

        StaticObstacle *block1 = new StaticObstacle(Block);
        block1->setPos(200, 200);
        scene->addItem(block1);
        placeCoinsAbove(block1, 1);

        StaticObstacle *brick1 = new StaticObstacle(Brick);
        brick1->setPos(320, 370);
        scene->addItem(brick1);
        //placeCoinsAbove(brick1, 2);
        StaticObstacle *brick3 = new StaticObstacle(Brick);
        brick3->setPos(80, 370);
        scene->addItem(brick3);

        StaticObstacle *block2 = new StaticObstacle(Block);
        block2->setPos(460, 200);
        scene->addItem(block2);
       // placeCoinsAbove(block2, 1);

        StaticObstacle *wall1 = new StaticObstacle(Wall);
        wall1->setPos(600, 100);
        scene->addItem(wall1);

        StaticObstacle *brick2 = new StaticObstacle(Brick);
        brick2->setPos(750, 350);
        scene->addItem(brick2);
        placeCoinsAbove(brick2, 1); }

    else if(num==4){
        QPixmap backgroundImage(":/images/background 2.png");
        backgroundImage = backgroundImage.scaled(scene->width(), scene->height(),
                                                 Qt::IgnoreAspectRatio, Qt::SmoothTransformation);
        scene->setBackgroundBrush(backgroundImage);
        scene->addItem(cloud);
        cloud->setPos(200,50);
        cloud->setZValue(10);
        cloud->setStop(false);
        cloud->tcloud();
        if (!cloud2) {
            cloud2 = new Cloud();
        }
        scene->addItem(cloud2);
        cloud2->setPos(500, 80);
        cloud2->setZValue(10);
        cloud2->setStop(false);
        cloud2->tcloud();
        StaticObstacle *block2 = new StaticObstacle(Block);

        block2->setPos(460, 200);
        scene->addItem(block2);
       // placeCoinsAbove(block2, 1);

        StaticObstacle *brick3 = new StaticObstacle(Brick);
        brick3->setPos(80, 370);
        scene->addItem(brick3);

        StaticObstacle *brick2 = new StaticObstacle(Brick);
        brick2->setPos(750, 350);
        scene->addItem(brick2);
       // placeCoinsAbove(brick2, 1);

    }

       else  if(num==5){
        QPixmap backgroundImage(":/images/background 3.JPG");
        backgroundImage = backgroundImage.scaled(scene->width(), scene->height(),
                                                 Qt::IgnoreAspectRatio, Qt::SmoothTransformation);
        scene->setBackgroundBrush(backgroundImage);
        if (!zoombie) {
            zoombie = new monster(Mario);
        }
        scene->addItem(zoombie);
        zoombie->setPos(550,300);
        zoombie->setZValue(10);
        zoombie->setStop(false);
        zoombie->timer();
        if(store->getShield()){
            if(!scene->items().contains(shieldItem)){
                scene->addItem(shieldItem);
            }
        }
    }
}
void game::nextLevel()
{
    emptyScene();
    obstacleTimer->stop();
    levelTimer->stop();
    coinTimer->stop();
    speed+=500;

    QMediaPlayer* congratsSound = new QMediaPlayer(this);
    QAudioOutput* congratsAudio = new QAudioOutput(this);
    congratsSound->setAudioOutput(congratsAudio);
    congratsSound->setSource(QUrl("qrc:/sounds/Cong.mp3"));
    congratsAudio->setVolume(1.0);
    congratsSound->play();

    if (level < 5) {
        QMessageBox::information(nullptr, "Congratulations","You have successfully finished Level " + QString::number(level) +"\nThe next Level will open now\nScore: " + QString::number(Mario->getScore()));
        levelTimer->start(30000);
        ++level;
        Mario->setLevel(level);
        Mario->TheInfo();
        Mario->setPos(0,Mario->y());
        obstacleTimer->start(speed);
        coinTimer->start(8000);
        qDebug()<<"Umberella status pt2"<<store->getUmbrella();
        if(store->getUmbrella() && !scene->items().contains(umbrellaItem)){
            qDebug()<<"Umberella trying to be added to scene";
            umbrellaItem->setPos(Mario->x()-50,Mario->y()-90);
            scene->addItem(umbrellaItem);
            Mario->boughtUmbrella();
            Mario->TheInfo();
            store->doneUmbrella();
        }
        qDebug()<<"Umberella status pt3"<<store->getUmbrella();
        qDebug()<<"Sheild status pt2"<<store->getShield();
        if(store->getShield() && !scene->items().contains(shieldItem)){
            qDebug()<<"Sheild trying to be added to scene";
            shieldItem->setPos(Mario->x()+100,Mario->y()-50);
            scene->addItem(shieldItem);
            Mario->boughtShield();
            Mario->TheInfo();
            store->doneShield();
        }
        qDebug()<<"Sheild status pt3"<<store->getShield();
    }
     else {
        QMessageBox::information(nullptr, "Congratulations!","You have completed all 5 levels!\nFinal Score: " + QString::number(Mario->getScore()) +"\n\nThank you for playing!");
        qApp->quit();
    }
}

void game::emptyScene()
{
    QList<QGraphicsItem*> items = scene->items();
    for (QGraphicsItem* item : items) {
        if (dynamic_cast<recobstacles*>(item) ||
            dynamic_cast<Bullet*>(item) ||
            dynamic_cast<FallingItem*>(item) ||
            dynamic_cast<coin*>(item)) {
            scene->removeItem(item);
            delete item;
        }
    }

     if (level == 2 || level == 4) {
        if (cloud) {
            cloud->setStop(true);
            scene->removeItem(cloud);
        }
        if (cloud2) {
            cloud2->setStop(true);
            scene->removeItem(cloud2);
            delete cloud2;
            cloud2 = nullptr;
        }
    }

    if (level == 3 || level == 4) {
        QList<QGraphicsItem*> allItems = scene->items();
        for (QGraphicsItem* item : allItems) {
            StaticObstacle* obs = dynamic_cast<StaticObstacle*>(item);
            if (obs) {
                scene->removeItem(obs);
                delete obs;
            }
        }
    }

    if (level == 5) {
        if (zoombie) {
            zoombie->setStop(true);
            scene->removeItem(zoombie);
        }
    }
}
void game::storeCheck()
{
    obstacleTimer->stop();
    levelTimer->stop();
    coinTimer->stop();
    emptyScene();
        QMessageBox::StandardButton reply=QMessageBox::question(this,"Store","You have enough coins to buy a help item from the store would you like to go to store?",QMessageBox::Yes|QMessageBox::No);
      if(reply==QMessageBox::Yes){
            obstacleTimer->stop();
            levelTimer->stop();
            coinTimer->stop();
            store=new Store(nullptr,Mario->getPower());
            store->exec();
            store->getShield();
            store->getUmbrella();
      }
        else{
return;
          obstacleTimer->start(speed);
          levelTimer->start(30000);
          coinTimer->start(8000);
      }

}

void game::powerUps()
{
    coin* power=new coin;
    power->setPos(300,rand() % 450);
    scene->addItem(power);

    qDebug()<<"Coin added";
}

void game::placeCoinsAbove(QGraphicsItem* obstacle, int coinCount) {
    int spacing = 20;  // chatgpt
    qreal startX = obstacle->x();
    qreal y = obstacle->y() - 25;

    for (int i = 0; i < coinCount; ++i) {
        coin* c = new coin();
        c->setPos(startX + i * spacing, y);
        scene->addItem(c);
    }
}
game::~game()
{
    delete zoombie;
    delete Mario;
    delete cloud;
    delete umbrellaItem;
    delete shieldItem;
}
