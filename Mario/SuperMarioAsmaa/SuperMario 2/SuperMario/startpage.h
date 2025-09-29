#ifndef STARTPAGE_H
#define STARTPAGE_H
#include "game.h"
#include <QMediaPlayer>
#include <QVideoWidget>
#include <QAudioOutput>
#include <QMainWindow>

namespace Ui {
class StartPage;
}

class StartPage : public QMainWindow
{
    Q_OBJECT

public:
    explicit StartPage(QWidget *parent = nullptr);
    ~StartPage();


private slots:
    void on_pushButton_startgame_clicked();

    void on_pushButton_rules_clicked();
    void endGame();


private:
    Ui::StartPage *ui;
    game * Game;
    QMediaPlayer * player;
    QVideoWidget * videoWidget;
    QAudioOutput * audioOutput;
};

#endif // STARTPAGE_H
