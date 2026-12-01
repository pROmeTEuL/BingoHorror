#include "bingoframe.h"

#include <QGridLayout>
#include <iostream>

#include "bingoitemsmanager.h"

#define BUTTON_SIZE 125

BingoFrame::BingoFrame(QWidget *parent)
    : QFrame(parent)
    , m_grid(new QGridLayout(this))
{
}

void BingoFrame::newGame(int number)
{
    m_size = number;
    std::cout << "TEST" << std::endl;
    m_buttons.clear();
    if (BingoItemsManager::instance().readFile()) {
        std::cerr << "";
        for (int i = 0; i < number; ++i) {
            auto &row = m_buttons.emplace_back();
            for (int j = 0; j < number; ++j) {
                std::unique_ptr<QPushButton> button = std::make_unique<QPushButton>(this);
                button->setCheckable(true);
                button->setText("Unknown");
                row.push_back(std::move(button));
                m_grid->addWidget(row.back().get(), i, j);
            }
        }
        return;
    }
    for (int i = 0; i < number; ++i) {
        auto &row = m_buttons.emplace_back();
        m_table.emplace_back();
        for (int j = 0; j < number; ++j) {
            m_table[i].push_back(false);
            std::unique_ptr<QPushButton> button = std::make_unique<QPushButton>(this);
            button->setCheckable(true);
            button->setText(BingoItemsManager::instance().item(i * number + j));
            button->setMaximumWidth(BUTTON_SIZE);
            button->setMinimumWidth(BUTTON_SIZE);
            button->setMaximumHeight(BUTTON_SIZE);
            button->setMinimumHeight(BUTTON_SIZE);
            connect(button.get(), &QPushButton::toggled, this, [this, i, j, &button](bool checked){
                qDebug() << i << j << checked;
                m_table[i][j] = checked;
                checkBingo();
            });

            row.push_back(std::move(button));
            m_grid->addWidget(row.back().get(), i, j);
        }
    }
}

void BingoFrame::checkBingo()
{
    auto check =  [](int no, std::string form){
        std::cout << no << form << " is checked" << std::endl;
    };
    bool f_diag = true, s_diag = true;
    for (int i = 0; i < m_size; ++i) {
        bool row = true, column = true;
        for (int j = 0; j < m_size; ++j) {
            if (!m_table[i][j])
                row = false;
            if (!m_table[j][i])
                column = false;
            if (!row && ! column)
                break;
        }
        if (row)
            check(i, "row");
        if (column)
            check(i, "column");
        if (!m_table[i][i])
            f_diag = false;
        if(!m_table[i][m_size - i - 1])
            s_diag = false;
    }
    if (f_diag)
        check(1, "diag");
    if (s_diag)
        check(2, "diag");
}
