#include "startpage.h"
#include "ui_startpage.h"
#include <QUrl>
#include <QFile>
#include <QDir>
#include <QMessageBox>
#include "rules.h"
StartPage::StartPage(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::StartPage), player(new QMediaPlayer(this))
{
    ui->setupUi(this);
    audioOutput = new QAudioOutput(this);
    player->setAudioOutput(audioOutput);
    audioOutput->setVolume(1.0);
    player->setVideoOutput(ui->widget);
    QString videoPath = "qrc:/sounds/video.mp4";
    player->setSource(QUrl(videoPath));
    player->play();
    if (QFile::exists(videoPath)) {
        player->setSource(QUrl::fromLocalFile(videoPath));
        player->play();
    } else {
        qDebug() << "Video file not found at:" << videoPath;
    }
    connect(player, &QMediaPlayer::mediaStatusChanged, this, [=](QMediaPlayer::MediaStatus status) {
        if (status == QMediaPlayer::EndOfMedia) {
            player->setPosition(0);
            player->play();
        }
    });
}

StartPage::~StartPage()
{
    delete ui;
}

void StartPage::on_pushButton_startgame_clicked()
{
    Game = new game();
    hide();
    Game->show();
    player->stop();
}


void StartPage::on_pushButton_rules_clicked()
{

    Rules * r=new Rules;
    r->show();
}
void StartPage::endGame(){
    if (Game) {
        Game->hide();
        delete Game;
        Game = nullptr;
    }
}
