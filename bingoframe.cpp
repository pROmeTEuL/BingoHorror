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
        m_bingos[0].push_back(false);
        m_bingos[1].push_back(false);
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
                updateBingo();
            });

            row.push_back(std::move(button));
            m_grid->addWidget(row.back().get(), i, j);
        }
    }
}

void BingoFrame::updateBingo()
{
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
        if (m_bingos[0][i] != column)
            std::cout << "Column " << i + 1 << " changed from " << m_bingos[0][i] << " to " << column << std::endl;
        m_bingos[0][i] = column;
        if (m_bingos[1][i] != row)
            std::cout << "Row " << i + 1 << " changed from " << m_bingos[1][i] << " to " << row << std::endl;
        m_bingos[1][i] = row;
        if (!m_table[i][i])
            f_diag = false;
        if(!m_table[i][m_size - i - 1])
            s_diag = false;
    }
    if (m_f_diag_bingo != f_diag)
        std::cout << "Frist diag changed from " << m_f_diag_bingo << " to " << f_diag << std::endl;
    m_f_diag_bingo = f_diag;
    if (m_s_diag_bingo != s_diag)
        std::cout << "Second diag changed from " << m_s_diag_bingo << " to " << s_diag << std::endl;
    m_s_diag_bingo = s_diag;
}
