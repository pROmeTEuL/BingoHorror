#include "mainwindow.h"
#include "ui_mainwindow.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    connect(ui->newBingoButton, &QPushButton::clicked, ui->bingoFrame, [frame = ui->bingoFrame] {
        frame->newGame();
    });
    connect(ui->actionInfinite_Mode, &QAction::toggled, ui->bingoFrame, [frame = ui->bingoFrame](bool checked){
        frame->toggleInfiniteMode(checked);
    });
    connect(ui->bingoFrame, &BingoFrame::counterChanged, ui->bingosCompleted, [label = ui->bingosCompleted, frame = ui->bingoFrame](){
        label->setText(QString::number(frame->counter()));
    });
}

MainWindow::~MainWindow()
{
    delete ui;
}
