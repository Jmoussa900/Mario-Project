#include "mario.h"
#include "game.h"


mario::mario(QGraphicsItem * parent):info(nullptr) {
    jumpsound = new QMediaPlayer(this);
    QAudioOutput *jumpAudioOutput = new QAudioOutput(this);
    jumpsound->setAudioOutput(jumpAudioOutput);
    jumpsound->setSource(QUrl("qrc:/sounds/jump.mp3"));
    jumpAudioOutput->setVolume(1.0);


    gameover = new QMediaPlayer(this);
    QAudioOutput *gameOverAudioOutput = new QAudioOutput(this);
    gameover->setAudioOutput(gameOverAudioOutput);
    gameover->setSource(QUrl("qrc:/sounds/gameover.wav"));
    gameOverAudioOutput->setVolume(3.0);
    hitsound = new QMediaPlayer(this);
    QAudioOutput *hitSoundAudioOutput = new QAudioOutput(this);
    hitsound->setAudioOutput(hitSoundAudioOutput);
    hitsound->setSource(QUrl("qrc:/sounds/hit.mp3"));
    hitSoundAudioOutput->setVolume(1.0);
    coinSound = new QMediaPlayer(this);
    QAudioOutput *coinAudioOutput = new QAudioOutput(this);
    coinSound->setAudioOutput(coinAudioOutput);
    coinSound->setSource(QUrl("qrc:/sounds/coin.mp3"));
    coinAudioOutput->setVolume(1.0);

    healthBar = new QGraphicsRectItem();
    healthBar->setRect(0, 0, 150, 20);
    healthBar->setBrush(Qt::green);
    healthBar->setPen(Qt::NoPen);
    healthBar->setZValue(1001);
    if (scene()) {
        scene()->addItem(healthBar);
        scene()->addItem(healthBar);

    }
    width=100;
    height=100;
    level=1;
    pos_y=400;
    maxLife=5;
    health=3;
    power=0;
    score=0;
    velocityY=-15;
    isJumping=false;

    timer = new QTimer(this);
    connect(timer, &QTimer::timeout, this, &mario::updatePosition);
    timer->start(25);
    info=new QGraphicsTextItem;
    info->setFont(QFont("times",25));
    info->setDefaultTextColor(Qt::black);
    info->setPos(350,50);
}
void mario::TheInfo(){
    scene()->removeItem(info);
    info->setPlainText("Power: "+QString::number(power)+"   Life: "+QString::number(maxLife)+"   Level: "+QString::number(level)+"   Score: "+QString::number(score));
    info->setFlag(QGraphicsItem::ItemIgnoresTransformations);
    scene()->addItem(info);
}

void mario::setMario(int w, int h)
{
    if(level==2){setPos(0,400);}
    if(level==3){setPos(0,420);}
    if(level==4){setPos(0,650);}

    QPixmap mario(":/images/mario.PNG");
    mario = mario.scaledToWidth(w);
    mario = mario.scaledToHeight(h);
    setPixmap(mario);
    setPos(x(),pos_y);
}
void mario::Collision() {
    QList<QGraphicsItem *> collidedItems = collidingItems();
    for (QGraphicsItem *item : collidedItems) {
        if (recobstacles *enemy = dynamic_cast<recobstacles *>(item)) {
            hitsound->play();
            scene()->removeItem(enemy);
            delete enemy;
            score -= 10;
            setHealth();
            return; }
        if (StaticObstacle *obstacle = dynamic_cast<StaticObstacle *>(item)) {
            QRectF marioRect = mapToScene(boundingRect()).boundingRect();
            QRectF obsRect = obstacle->mapToScene(obstacle->boundingRect()).boundingRect();

            if (marioRect.bottom() >= obsRect.top() - 5 &&
                marioRect.top() < obsRect.top() &&
                velocityY >= 0) {
                setPos(x(), obstacle->y() - boundingRect().height());
                isJumping = false;
                velocityY = 0;
            }
            else if (marioRect.right() > obsRect.left() &&
                     marioRect.left() < obsRect.left() &&
                     marioRect.bottom() > obsRect.top() + 5) {
                setPos(obsRect.left() - boundingRect().width(), y());
            }
            else if (marioRect.left() < obsRect.right() &&
                     marioRect.right() > obsRect.right() &&
                     marioRect.bottom() > obsRect.top() + 5) {
                setPos(obsRect.right(), y());
            }

            return;
        }
    }
}
void mario::keyPressEvent(QKeyEvent *event)
{
    if(event->key()== Qt::Key_Left)
    {
        if(x()>0)
        {
            setPos(x()-30,y());
        }
    }
    else if(event->key()== Qt::Key_Right)

    { if(x()+100<800)
            setPos(x()+30,y());

    }
    else if(event->key()== Qt::Key_Up)
    {
        if(y()>0)
        {isJumping = true;
            velocityY = -15;jumpsound->play();}}}

void mario::enemyAvoided() {
   enemyAvoided(10);
   // score+=10;
    TheInfo();
}

void mario::enemyAvoided(int points) {
    score += points;
    qDebug() << "Avoided! Score now:" << score;

     TheInfo();
}

void mario::setLevel(int l)
{
    level=l;

}

int mario::getPower()
{
    return power;
}
void mario::updatePosition() {
    if (isJumping) {
        setPos(x(), y() + velocityY);
        velocityY += 1;
        if (y() >= 400) {
            setPos(x(), 400);
            isJumping = false;
            velocityY = 0;
        }
    } else {
        if (!isStandingOnBlock() && y() < 400) {
            setPos(x(), y() + 5);
        }
    }

    Collision();
}

void mario::setScore()
{
    score-=100;
    pos_y+=50;
    TheInfo();
}

int mario::getWidth()
{
    return width;
}

int mario::getHeight(){
    return height;
}

int mario::getScore()
{
    return score;
}

void mario::powerUp()
{
    power++;
    coinSound->play();
    TheInfo();
}

void mario::bulletProtected(){
    score+=100;
    TheInfo();
}
void mario::rainProtected(){
    score+=50;
    TheInfo();
}

int mario::getHealth()
{
    return health;
}

void mario::setHealth()
{
    if(health>0){
        health--;
        hitsound->play();
        pos_y+=50;
        width *= 0.8;
        height *= 0.8;
        TheInfo();
        setMario(width,height);
        const int fullHealthWidth = 150;
        int barWidth = (fullHealthWidth * health) / 3;
        healthBar->setRect(0, 0, barWidth, 20);
        healthBar->setBrush(Qt::green);
    }
    if(health==0){
        health = 3;
        maxLife--;
        width=100;
        height=100;
        pos_y=400;
        healthBar->setRect(0, 0, 150, 20);
        healthBar->setBrush(Qt::green);
        TheInfo();
        setMario(width,height);
        emit lifeEnded();}

    if (maxLife == 0) {
        gameover->play();
        QMessageBox::information(nullptr,"END","Game Over!!! Try again later");
        QTimer::singleShot(200, qApp, &QCoreApplication::quit);
    }
}
bool mario::isStandingOnBlock() {
    QList<QGraphicsItem *> itemsBelow = scene()->items(QRectF(x(), y() + boundingRect().height() + 1, boundingRect().width(), 1));

    for (QGraphicsItem *item : itemsBelow) {
        if (dynamic_cast<StaticObstacle *>(item)) {
            return true;
        }
    }
    return false;
}
void mario::createEnemy() {
    recobstacles* enemy = new recobstacles();
    if(enemy)
    connect(enemy, &recobstacles::avoided, this, static_cast<void (mario::*)()>(&mario::enemyAvoided));
    scene()->addItem(enemy);
}
void mario::addHealthBar() {
    if (scene()) {
        scene()->addItem(healthBar);
        healthBar->setPos(20, 20);
    }
}


void mario::boughtUmbrella(){
    power-=5;
}

void mario::boughtShield(){
    power-=10;
}
