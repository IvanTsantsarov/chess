#ifndef MAINWINDOW_H
#define MAINWINDOW_H



#include <QMainWindow>
#include <QGraphicsScene>

class ChessFigure;
class ChessView;
class Player;

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class ChessBoard;

class MainWindow : public QMainWindow
{
    Q_OBJECT

    typedef enum ModeEnum {
        Free = 0,
        Game  = 1,
        Sim = 2,
        Replay = 3,
    }Mode;

    Mode mMode = Mode::Free;


    ChessView* mChessView = nullptr;
    ChessBoard* mBoard = nullptr;
    Player* mPlayer = nullptr;

    int updateSize();

    bool mIsFinished = true;

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

    void addLog(const QString& str);
    void setStatus(const QString& str);
    void onGameOver(bool isBlackWins, int movesCount);
    void imprison(ChessFigure* fig);
protected:
    void resizeEvent(QResizeEvent* event);

    bool event(QEvent *event);
    void showEvent(QShowEvent *event);
    void closeEvent(QCloseEvent* event);
private slots:
    void on_comboFont_currentTextChanged(const QString &fontName);

    void on_btnSimulate_clicked();

    void on_btnRestart_clicked();

    void on_btnReplay_toggled(bool checked);

    void on_btnPlay_toggled(bool checked);

private:
    Ui::MainWindow *ui;
};
#endif // MAINWINDOW_H
