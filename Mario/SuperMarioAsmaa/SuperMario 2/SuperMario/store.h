#ifndef STORE_H
#define STORE_H
//#include "mario.h"
//#include "game.h"
#include <QDialog>
#include <QMessageBox>

namespace Ui {
class Store;
}

class Store : public QDialog
{
    Q_OBJECT

public:
    explicit Store(QWidget *parent = nullptr,int coin=0);
    ~Store();

    bool getShield() const;

    bool getUmbrella() const;

    void doneUmbrella();

    void doneShield();

    void setAmount(int newAmount);

private slots:
    void on_pushButton_Done_clicked();

private:
    Ui::Store *ui;
    bool umbrella;
    bool shield;
    int amount;
};

#endif // STORE_H
