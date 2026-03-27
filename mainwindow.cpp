#include "mainwindow.h"
#include "ui_mainwindow.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    QTimer *tim = new QTimer(this);
    tim->setTimerType(Qt::PreciseTimer);

    connect(ui->loopBtn,&QPushButton::clicked,this,[=]()
    {
        if(tim->isActive())
        {
            tim->stop();
            ui->loopBtn->setText("开始");
        }
        else
        {
            ui->loopBtn->setText("停止");
            tim->start(1000);
        }

    });

    connect(tim,&QTimer::timeout,ui->curtime,[=]()
    {
        QTime tm = QTime::currentTime();
        QString str = tm.toString("hh:mm:ss.zzz");
        ui->curtime->setText(str);
    });

    connect(ui->loopBtn_2,&QPushButton::clicked,this,[=]()
    {
        QTimer::singleShot(2000,this,[=]()
        {
            QTime tm = QTime::currentTime();
            QString str = tm.toString("hh:mm:ss.zzz");
            ui->curtime_2->setText(str);
        });
    });
}

MainWindow::~MainWindow()
{
    delete ui;
}
