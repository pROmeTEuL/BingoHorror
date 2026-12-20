#ifndef BINGOFRAME_H
#define BINGOFRAME_H

#include <QFrame>
#include <QObject>
#include <QPushButton>

#include <memory>
#include <vector>

struct BingoType {
    const static int
    COLUMN = 0,
    ROW = 1,
    F_DIAG = 3,
    S_DIAG = 4;
};

class QGridLayout;

class BingoFrame : public QFrame
{
    Q_OBJECT
    Q_PROPERTY(int counter READ counter WRITE setCounter NOTIFY counterChanged FINAL)
    Q_PROPERTY(int buttonsMarked READ buttonsMarked WRITE setButtonsMarked NOTIFY buttonsMarkedChanged FINAL)

public:
    explicit BingoFrame(QWidget *parent = nullptr);

    int size() const;

    int counter() const;
    void setCounter(int newCounter);

    int buttonsMarked() const;
    void setButtonsMarked(int newButtonsChecked);

public slots:
    void newGame(int number = 5);
    void toggleInfiniteMode(bool infinite_mode);

signals:
    void counterChanged();

    void buttonsMarkedChanged();

private:
    void getDefaultData();
    void updateBingo();
    void changedStatus(int type, bool status, int k = -1);
    void incrementCounter();

private:
    int m_size = 0;

    QGridLayout *m_grid;
    std::vector<std::vector<std::unique_ptr<QPushButton>>> m_buttons;

    std::vector<std::vector<bool>> m_table;
    std::vector<bool> m_bingos_highlight[2]; // using basic matrix sizes policy (matrix[n, m]: 0 -> n; 1 -> m)
    bool m_f_diag_bingo_highlight = false;
    bool m_s_diag_bingo_highlight = false;

    std::vector<bool> m_bingos_this_game[2]; // using basic matrix sizes policy (matrix[n, m]: 0 -> n; 1 -> m)
    bool m_f_diag_bingo_this_game = false;
    bool m_s_diag_bingo_this_game = false;

    int m_counter = -1;
    int m_buttonsMarked = 0;

    bool m_infinite_mode = false;
};

#endif // BINGOFRAME_H
