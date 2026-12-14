#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QPushButton>
#include <QLabel>
#include <QComboBox>
#include "Board.h"
#include "Strategy.h"
#include "RandomStrategy.h"
#include "MediumStrategy.h"
#include "MinimaxStrategy.h"

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);

private slots:
    void onCellClicked(int index);
    void newRound();
    void resetScore();
    void computerMove();

private:
    void afterMove();
    void refreshButtons();
    void updateLabels();

    QPushButton *cells[9];
    QLabel *statusLabel;
    QLabel *scoreLabel;
    QComboBox *modeBox;
    QComboBox *diffBox;
    QComboBox *symbolBox;
    QComboBox *firstBox;

    Board board;
    RandomStrategy easyS;
    MediumStrategy mediumS;
    MinimaxStrategy hardS;
    Strategy *strategy = &easyS;

    char p1Symbol = 'X';
    char p2Symbol = 'O';
    int current = 1;
    bool finished = true;
    bool vsComputer = false;
    int s1 = 0, s2 = 0, draws = 0;
    QString n1 = "Player 1", n2 = "Player 2";
};

#endif