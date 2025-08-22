#include <QResizeEvent>
#include <QFontDatabase>

#include "mainwindow.h"
#include "chessview.h"
#include "chessboard.h"
#include "ui_mainwindow.h"

void MainWindow::updateSize()
{
    QSize sz = mChessView->rect().size() * 0.99;
    mBoard->resize(sz.width() < sz.height() ? sz.width() : sz.height() );
}

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    // QFont f("DejaVu Sans", 10, QFont::Normal);

    mBoard = new ChessBoard(this, QColor(50, 111, 168));
    mChessView = new ChessView(mBoard, this);
    mChessView->setLayout(ui->layoutBoard);
    ui->layoutBoard->addWidget(mChessView);
    mChessView->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);

    QStringList fonts = QFontDatabase::families();
    foreach( QString fontName, fonts) {
        ui->comboFont->addItem(fontName );
    }

    ui->comboFont->setCurrentText("DejaVu Sans");
}

MainWindow::~MainWindow()
{
    delete mChessView;
    delete ui;
}

bool MainWindow::event(QEvent *event)
{
    int returnValue = QWidget::event(event);

    if (event->type() == QEvent::Polish)
    {
        return true;
    }

    return returnValue;
}

void MainWindow::showEvent(QShowEvent *event)
{
    updateSize();
    mBoard->settleBoard();
}

void MainWindow::resizeEvent(QResizeEvent *event)
{
    updateSize();
}

void MainWindow::on_comboFont_currentTextChanged(const QString &fontName)
{
    QFont fnt(fontName);
    mBoard->setFont(fnt);
}

