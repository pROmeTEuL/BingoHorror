#include "bingoframe.h"

#include <QGridLayout>
#include <iostream>

BingoFrame::BingoFrame(QWidget *parent)
    : QFrame(parent)
    , m_grid(new QGridLayout(this))
{
}

void BingoFrame::newGame(int number)
{
    std::cout << "TEST" << std::endl;
    m_buttons.clear();
    for (int i = 0; i < number; ++i) {
        auto &row = m_buttons.emplace_back();
        for (int j = 0; j < number; ++j) {
            row.push_back(std::make_unique<QPushButton>(this));
            m_grid->addWidget(row.back().get(), i, j);
        }
    }
}
