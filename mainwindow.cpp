#include <QResizeEvent>
#include <QFontDatabase>

#include "mainwindow.h"
#include "chessview.h"
#include "chessfigure.h"
#include "chessboard.h"
#include "ui_mainwindow.h"

void MainWindow::updateSize()
{
    QSize sz = mChessView->rect().size() * 0.99;
    mBoard->resize(sz.width() < sz.height() ? sz.width() : sz.height() );
}

void MainWindow::addLog(const QString &str)
{
    ui->listLog->addItem(str);
    ui->listLog->setCurrentRow(ui->listLog->count() - 1);
}

void MainWindow::setStatus(const QString &str)
{
    ui->statusbar->showMessage(str);
}

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    // QFont f("DejaVu Sans", 10, QFont::Normal);

    mBoard = new ChessBoard(this, QColor(50, 111, 168), Qt::white, QColor(168, 121, 50), QColor(168, 121, 50) );
    mChessView = new ChessView(mBoard, this);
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


void MainWindow::on_btnSimulate_clicked()
{
    mBoard->simulate();
}


void MainWindow::on_btnRestart_clicked()
{
    mBoard->settleBoard();
    ui->listLog->clear();
    ui->progressReplay->setValue(0);
}


void MainWindow::on_btnReplay_toggled(bool checked)
{
    ui->btnRestart->setEnabled(!checked);
    ui->btnSimulate->setEnabled(!checked);
    ui->btnPlay->setEnabled(!checked);

    if( !checked ) {
        return;

    }

    if( mBoard->replayIsStarting() || mBoard->replayIsFinished() ) {
        ui->listLog->clear();
        mBoard->replayReset();
        qApp->processEvents();
        setStatus("Replay started!");
    }

    while( ui->btnReplay->isChecked() ) {
        mBoard->replayMove();
        while( mBoard->isAnimatingReplay()) {
            qApp->processEvents();
        }

        ui->progressReplay->setValue(mBoard->replayCurrentMove() * 100 / mBoard->replayAllMoves());

        if( mBoard->replayIsFinished() ) {
            ui->btnReplay->setChecked(false);
            setStatus("Replay finished!");
        }
    }
}


void MainWindow::on_btnPlay_toggled(bool checked)
{
    ui->btnRestart->setEnabled(!checked);
    ui->btnReplay->setEnabled(!checked);
    ui->btnSimulate->setEnabled(!checked);

    while( ui->btnPlay->isChecked() ) {
        bool isWhites = true;
        ui->listLog->clear();
        mBoard->settleBoard(true);
        mBoard->enableFiguresPicking(false, false);
        bool isFinished = false;
        while(!isFinished) {
            setStatus("Waiting your move with whites...");

            mBoard->enableFiguresPicking(true, true);

            mBoard->waitToPlayerMove();
            while( mBoard->isWaitingPlayerToMove()) {
                // TODO: implement the battle
                qApp->processEvents();
            }

            if( !mBoard->king(false)->playing() ) {
                mBoard->enableFiguresPicking(false, true);
                setStatus("Whites win!!!");
                ui->btnPlay->setChecked(false);
                return;
            }

            mBoard->enableFiguresPicking(true, false);

            setStatus("Responding to your move...");
            mBoard->playRandomMove(false, true);
            while( mBoard->isWaitingComputerToMove()) {
                qApp->processEvents();
            }

            if( !mBoard->king(true)->playing() ) {
                mBoard->enableFiguresPicking(false, true);
                mBoard->enableFiguresPicking(true, true);
                setStatus("Blacks win!!!");
                ui->btnPlay->setChecked(false);
                return;
            }
        }
    }
}

