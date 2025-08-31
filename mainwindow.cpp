#include <QMessageBox>
#include <QResizeEvent>
#include <QFontDatabase>

#include "player.h"
#include "mainwindow.h"
#include "chessview.h"
#include "chessfigure.h"
#include "chessboard.h"
#include "ui_mainwindow.h"

#define BOARD_COLOR_BLACK QColor(50, 111, 168)
#define BOARD_COLOR_WHITE Qt::white
#define BOARD_COLOR_GROUND Qt::lightGray
#define BOARD_COLOR_SELECT QColor(35, 80, 122)

int MainWindow::updateSize()
{
    QSize sz = mChessView->rect().size() * 0.99;
    int boardSize = sz.width() < sz.height() ? sz.width() : sz.height();
    mBoard->resize( boardSize );
    return boardSize;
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

void MainWindow::onGameOver(bool isWhiteWins, int movesCount)
{
    QString txt = QString("Game finished and %1 wins after %2 moves!")
    .arg(isWhiteWins ? "Whites" : "Blacks" )
    .arg(movesCount);

    QMessageBox::information(this, "Congrats!", txt, QMessageBox::Ok);

    mBoard->enableFiguresPicking(false, true);
    mBoard->enableFiguresPicking(true, true);
    ui->btnPlay->setChecked(false);
    mIsFinished = true;


    setStatus( "Game over!" );
}

void MainWindow::imprison(ChessFigure *fig)
{
    QListWidget* listWidget = fig->isWhite() ? ui->listWhitePow : ui->listBlackPow;
    QListWidgetItem* item = new QListWidgetItem(QIcon(fig->imagePath()), fig->roleString());
    listWidget->addItem(item);
}

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    // QFont f("DejaVu Sans", 10, QFont::Normal);


    mBoard = new ChessBoard(this,
                            BOARD_COLOR_BLACK,
                            // palette().color(QPalette::Highlight),

                            BOARD_COLOR_WHITE,
                            // Qt::white,

                            BOARD_COLOR_GROUND,
                            //palette().color(QPalette::Button),

                            BOARD_COLOR_SELECT
                            // palette().color(QPalette::HighlightedText)
                            );
    mPlayer = new Player(mBoard);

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
    delete mBoard;
    delete mPlayer;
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

void MainWindow::closeEvent(QCloseEvent *event)
{
    mIsFinished = true;
    ui->btnPlay->setChecked(false);
}

void MainWindow::resizeEvent(QResizeEvent *event)
{
    int boardSize = updateSize();
    int iconSize = boardSize/ CHESS_SIDE_SQUARES;

    QSize sz(iconSize, iconSize);
    ui->listWhitePow->setIconSize(sz);
    ui->listBlackPow->setIconSize(sz);

    ui->listWhitePow->setMaximumWidth(iconSize * 3);
    ui->listBlackPow->setMaximumWidth(iconSize * 3);

}

void MainWindow::on_comboFont_currentTextChanged(const QString &fontName)
{
    QFont fnt(fontName);
    mBoard->setFont(fnt);
}


void MainWindow::on_btnSimulate_clicked()
{
    mMode = Mode::Sim;
    mPlayer->simulate();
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
        mBoard->enableFiguresPicking(true, true);
        mBoard->enableFiguresPicking(false, true);
        return;
    }

    mBoard->enableFiguresPicking(true, false);
    mBoard->enableFiguresPicking(false, false);


    mBoard->replayReset();
    ui->progressReplay->setValue(0);

    while( ui->btnReplay->isChecked() && !mIsFinished ) {

        if( mBoard->replayMove() ) {
            mMode = Mode::Replay;
        }else {
            mMode = Mode::Free;
        }
        while( mBoard->isAnimatingReplay()) {
            qApp->processEvents();
        }

        if( mBoard->replayAllMoves() ) {
            int moveIndex = mBoard->replayCurrentMove();
            ui->progressReplay->setValue(moveIndex * 100 / mBoard->replayAllMoves());
            ui->listLog->setCurrentRow(moveIndex);
        }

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

    mIsFinished = !checked;

    while( ui->btnPlay->isChecked() ) {
        bool isWhites = true;
        ui->listLog->clear();
        mBoard->settleBoard();
        mBoard->enableFiguresPicking(false, false);

        while(!mIsFinished) {
            setStatus("Waiting your move with whites...");

            mBoard->enableFiguresPicking(true, true);

            mBoard->waitToPlayerMove();
            while( mBoard->isWaitingPlayerToMove()) {
                // TODO: implement the battle
                qApp->processEvents();
            }

            if( !mBoard->king(false)->playing() ) {
                mBoard->enableFiguresPicking(false, true);
                ui->btnPlay->setChecked(false);
                return;
            }

            mBoard->enableFiguresPicking(true, false);

            setStatus("Responding to your move...");

            if( ui->radioDiffIdiot->isChecked() ) {
                mPlayer->moveRandom(false, true);
            }else
            if( ui->radioDiffKid->isChecked() ) {
                mPlayer->moveStrategic(false, true);
            }else
            if( ui->radioDiffStudent->isChecked() )
                mPlayer->moveStrategic(false, true);{
            }

            while( mBoard->isWaitingComputerToMove()) {
                qApp->processEvents();
            }

            mPlayer->printPossibleHits(true);
        }
    }
}

