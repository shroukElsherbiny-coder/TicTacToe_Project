#include "mainwindow.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGridLayout>
#include <QTimer>
#include <cstdlib>
#include <ctime>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
{
    std::srand(static_cast<unsigned int>(std::time(nullptr)));

    QWidget *central = new QWidget(this);
    QVBoxLayout *mainLayout = new QVBoxLayout(central);

    // إعدادات اللعبة (النمط - الصعوبة - الرمز - البادئ)
    QHBoxLayout *topRow1 = new QHBoxLayout();
    modeBox = new QComboBox(this);
    modeBox->addItem("Player vs Player");
    modeBox->addItem("Player vs Computer");

    diffBox = new QComboBox(this);
    diffBox->addItem("Easy");
    diffBox->addItem("Medium");
    diffBox->addItem("Hard");

    topRow1->addWidget(new QLabel("Mode:", this));
    topRow1->addWidget(modeBox);
    topRow1->addWidget(new QLabel("Difficulty:", this));
    topRow1->addWidget(diffBox);
    mainLayout->addLayout(topRow1);

    QHBoxLayout *topRow2 = new QHBoxLayout();
    symbolBox = new QComboBox(this);
    symbolBox->addItem("X");
    symbolBox->addItem("O");

    firstBox = new QComboBox(this);
    firstBox->addItem("Player 1 / You");
    firstBox->addItem("Player 2 / Computer");

    topRow2->addWidget(new QLabel("Symbol:", this));
    topRow2->addWidget(symbolBox);
    topRow2->addWidget(new QLabel("First:", this));
    topRow2->addWidget(firstBox);
    mainLayout->addLayout(topRow2);

    // شبكة 3x3
    QGridLayout *gridLayout = new QGridLayout();
    for (int i = 0; i < 9; ++i) {
        cells[i] = new QPushButton("", this);
        cells[i]->setFixedSize(80, 80);
        QFont f = cells[i]->font();
        f.setPointSize(22);
        f.setBold(true);
        cells[i]->setFont(f);

        gridLayout->addWidget(cells[i], i / 3, i % 3);
        connect(cells[i], &QPushButton::clicked, this, [this, i]() {
            onCellClicked(i);
        });
    }
    mainLayout->addLayout(gridLayout);

    // الحالة والنتيجة
    statusLabel = new QLabel("Click New Round to start", this);
    statusLabel->setAlignment(Qt::AlignCenter);
    mainLayout->addWidget(statusLabel);

    scoreLabel = new QLabel(this);
    scoreLabel->setAlignment(Qt::AlignCenter);
    mainLayout->addWidget(scoreLabel);

    // أزرار التحكم
    QHBoxLayout *bottomRow = new QHBoxLayout();
    QPushButton *newRoundBtn = new QPushButton("New Round", this);
    QPushButton *resetBtn = new QPushButton("Reset Score", this);
    bottomRow->addWidget(newRoundBtn);
    bottomRow->addWidget(resetBtn);
    mainLayout->addLayout(bottomRow);

    connect(newRoundBtn, &QPushButton::clicked, this, &MainWindow::newRound);
    connect(resetBtn, &QPushButton::clicked, this, &MainWindow::resetScore);

    setCentralWidget(central);
    updateLabels();
    refreshButtons();
}

void MainWindow::onCellClicked(int index)
{
    if (finished || index < 0 || index >= 9)
        return;

    if (vsComputer && current == 2)
        return;

    int row = index / 3;
    int col = index % 3;
    char sym = (current == 1) ? p1Symbol : p2Symbol;

    if (!board.placeMark(row, col, sym))
        return;

    afterMove();
}

void MainWindow::newRound()
{
    board.reset();
    finished = false;

    vsComputer = (modeBox->currentIndex() == 1);

    if (diffBox->currentIndex() == 0)
        strategy = &easyS;
    else if (diffBox->currentIndex() == 1)
        strategy = &mediumS;
    else
        strategy = &hardS;

    p1Symbol = (symbolBox->currentIndex() == 0) ? 'X' : 'O';
    p2Symbol = (p1Symbol == 'X') ? 'O' : 'X';

    n1 = vsComputer ? "You" : "Player 1";
    n2 = vsComputer ? "Computer" : "Player 2";

    current = (firstBox->currentIndex() == 0) ? 1 : 2;

    refreshButtons();
    updateLabels();

    if (!finished && vsComputer && current == 2) {
        QTimer::singleShot(250, this, &MainWindow::computerMove);
    }
}

void MainWindow::resetScore()
{
    s1 = 0;
    s2 = 0;
    draws = 0;
    updateLabels();
}

void MainWindow::computerMove()
{
    if (finished || !vsComputer || current != 2 || !strategy)
        return;

    strategy->makeMove(board, p2Symbol);
    afterMove();
}

void MainWindow::afterMove()
{
    char currentSym = (current == 1) ? p1Symbol : p2Symbol;
    QString currentName = (current == 1) ? n1 : n2;

    if (board.checkWin(currentSym)) {
        finished = true;
        if (current == 1)
            s1++;
        else
            s2++;
        refreshButtons();
        statusLabel->setText(currentName + " (" + currentSym + ") wins!");
        updateLabels();
        return;
    }

    if (board.isFull()) {
        finished = true;
        draws++;
        refreshButtons();
        statusLabel->setText("Game is a draw!");
        updateLabels();
        return;
    }

    current = (current == 1) ? 2 : 1;
    refreshButtons();
    updateLabels();

    if (!finished && vsComputer && current == 2) {
        QTimer::singleShot(250, this, &MainWindow::computerMove);
    }
}

void MainWindow::refreshButtons()
{
    for (int i = 0; i < 9; ++i) {
        int r = i / 3;
        int c = i % 3;
        char ch = board.getCell(r, c);

        if (ch == '-') {
            cells[i]->setText("");
            cells[i]->setStyleSheet("");
            cells[i]->setEnabled(!finished && !(vsComputer && current == 2));
        } else {
            cells[i]->setText(QString(ch));
            if (ch == 'X')
                cells[i]->setStyleSheet("color: #1565c0;");
            else
                cells[i]->setStyleSheet("color: #c62828;");
            cells[i]->setEnabled(false);
        }
    }
}

void MainWindow::updateLabels()
{
    if (!finished) {
        QString turnName = (current == 1) ? n1 : n2;
        QChar turnSym = (current == 1) ? p1Symbol : p2Symbol;
        statusLabel->setText("Turn: " + turnName + " (" + turnSym + ")");
    }

    scoreLabel->setText(
        n1 + ": " + QString::number(s1) +
        "   |   " + n2 + ": " + QString::number(s2) +
        "   |   Draws: " + QString::number(draws)
        );
}