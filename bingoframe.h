#ifndef BINGOFRAME_H
#define BINGOFRAME_H

#include <QFrame>
#include <QObject>
#include <QPushButton>

#include <memory>
#include <vector>

class QGridLayout;

class BingoFrame : public QFrame
{
public:
    explicit BingoFrame(QWidget *parent = nullptr);

public slots:
    void newGame(int number = 5);

private:
    void getDefaultData();
    void checkBingo();

private:
    QGridLayout *m_grid;
    std::vector<std::vector<std::unique_ptr<QPushButton>>> m_buttons;
    std::vector<std::vector<bool>> m_table;
    int m_size = 0;
};

#endif // BINGOFRAME_H
