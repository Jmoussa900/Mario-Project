#include "store.h"
#include "ui_store.h"

Store::Store(QWidget *parent,int coin)//,game * g)
    : QDialog(parent)
    , ui(new Ui::Store)
{
    amount=coin;
    shield=false;
    umbrella=false;
    ui->setupUi(this);
    ui->label_amount->setText("Your current coin count is :"+QString::number(amount));
   // game=g;
}

Store::~Store()
{
    delete ui;
}

void Store::on_pushButton_Done_clicked()
{
    if(ui->checkBox_Umbrella->isChecked()){
        if(amount>=5){
            umbrella=true;
            hide();
            ui->checkBox_Umbrella->setCheckState(Qt::Unchecked);
            return;
        }
        else
        { QMessageBox::critical(this,"Failed Transaction","Could not add shield due no enough coins collected");
            hide();
            return;
        }
    }
    else if(ui->checkBox_Shield->isChecked()){

        if(amount>=10){
            shield=true;
            hide();
            ui->checkBox_Shield->setCheckState(Qt::Unchecked);
            return;
            }
        else
        { QMessageBox::critical(this,"Failed Transaction","Could not add shield due no enough coins collected");
        hide();
                return;
    }
}
}

void Store::setAmount(int newAmount){
    amount=newAmount;
}
bool Store::getUmbrella() const
{
    return umbrella;
}

bool Store::getShield() const
{
    return shield;
}

void Store::doneUmbrella(){
umbrella=false;
}

void Store::doneShield(){
    shield=false;
}
