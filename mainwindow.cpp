#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "bingoitemsmanager.h"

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
    connect(ui->actionRandomised, &QAction::toggled, &BingoItemsManager::instance(), [](bool checked) {
        BingoItemsManager::instance().toggleRandomized(checked);
    });
    connect(ui->bingoFrame, &BingoFrame::counterChanged, ui->bingosCompleted, [label = ui->bingosCompleted, frame = ui->bingoFrame](){
        label->setText(QString::number(frame->counter()));
    });
    connect(ui->bingoFrame, &BingoFrame::buttonsMarkedChanged, ui->buttonsMarked, [label = ui->buttonsMarked, frame = ui->bingoFrame](){
        QString str = "Marked: " + QString::number(frame->buttonsMarked()) + "/" + QString::number(frame->size() * frame->size());
        label->setText(str);
    });
    connect(ui->bingoFrame, &BingoFrame::buttonsMarkedChanged, ui->progressBar, [bar = ui->progressBar, frame = ui->bingoFrame](){
        bar->setValue(frame->buttonsMarked());
        bar->setMaximum(frame->size() * frame->size());
    });
}

MainWindow::~MainWindow()
{
    delete ui;
}
