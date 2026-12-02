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
public:
    explicit BingoFrame(QWidget *parent = nullptr);

public slots:
    void newGame(int number = 5);

private:
    void getDefaultData();
    void updateBingo();
    void changedStatus(int type, bool status, int k = -1);

private:
    QGridLayout *m_grid;
    std::vector<std::vector<std::unique_ptr<QPushButton>>> m_buttons;
    std::vector<std::vector<bool>> m_table;
    std::vector<bool> m_bingos[2]; // using basic matrix sizes policy (matrix[n, m]: 0 -> n; 1 -> m)
    bool m_f_diag_bingo = false;
    bool m_s_diag_bingo = false;
    int m_size = 0;
};

#endif // BINGOFRAME_H
