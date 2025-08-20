#ifndef MAINWINDOW_H
#define MAINWINDOW_H


#include <QMainWindow>
#include <QGraphicsScene>


class ChessView;

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class ChessBoard;

class MainWindow : public QMainWindow
{
    Q_OBJECT

    ChessView* mChessView = nullptr;
    ChessBoard* mBoard = nullptr;
    void updateSize();

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();
protected:
    void resizeEvent(QResizeEvent* event);

    bool event(QEvent *event);
    void showEvent(QShowEvent *event);
private slots:
    void on_comboFont_currentTextChanged(const QString &fontName);

private:
    Ui::MainWindow *ui;
};
#endif // MAINWINDOW_H
