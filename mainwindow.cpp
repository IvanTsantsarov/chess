#include <QResizeEvent>

#include "mainwindow.h"
#include "chessview.h"
#include "chessboard.h"
#include "ui_mainwindow.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);


    mBoard = new ChessBoard(this, QColor(50, 111, 168));
    mChessView = new ChessView(mBoard, this);
    mChessView->setLayout(ui->layoutBoard);
    ui->layoutBoard->addWidget(mChessView);
    mChessView->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
}

MainWindow::~MainWindow()
{
    delete mChessView;
    delete ui;
}

void MainWindow::resizeEvent(QResizeEvent *event)
{
    QSize sz = mChessView->rect().size() * 0.99;
    mBoard->resize(sz.width() < sz.height() ? sz.width() : sz.height() );
}
