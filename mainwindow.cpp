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
}

MainWindow::~MainWindow()
{
    delete ui;
}
