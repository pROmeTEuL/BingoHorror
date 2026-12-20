#include "bingoframe.h"

#include <QGridLayout>
#include <QTextLayout>
#include <QTextOption>

#include <iostream>

#include "bingoitemsmanager.h"

#ifdef __MACH__
#define BUTTON_SIZE 90
constexpr auto normalStyle = R"(
    QPushButton {
        background-color: #909090;
        border: 2px solid white;
    }

    QPushButton:checked {
        background-color: #505050;
        border: 2px solid white;
    }
)";

constexpr auto bingoStyle = R"(
    QPushButton {
        background-color: #909090;
        border: 2px solid white;
    }

    QPushButton:checked {
        background-color: #700000;
        border: 2px solid white;
    }
)";
#else
#define BUTTON_SIZE 125
constexpr auto normalStyle = R"(
    QPushButton {
        background-color: #505050;
        border: 2px solid white;
    }

    QPushButton:checked {
        background-color: #202020;
        border: 2px solid white;
    }
)";

constexpr auto bingoStyle = R"(
    QPushButton {
        background-color: #505050;
        border: 2px solid white;
    }

    QPushButton:checked {
        background-color: #700000;
        border: 2px solid white;
    }
)";
#endif



BingoFrame::BingoFrame(QWidget *parent)
    : QFrame(parent)
    , m_grid(new QGridLayout(this))
{
}

int BingoFrame::size() const
{
    return m_size;
}

void BingoFrame::newGame(int number)
{
    auto createButton = [this](int i, int j, QString text) -> std::unique_ptr<QPushButton> {
        std::unique_ptr<QPushButton> button = std::make_unique<QPushButton>(this);

        button->setCheckable(true);
        button->setMaximumWidth(BUTTON_SIZE);
        button->setMinimumWidth(BUTTON_SIZE);
        button->setMaximumHeight(BUTTON_SIZE);
        button->setMinimumHeight(BUTTON_SIZE);
        button->setStyleSheet(normalStyle);

        QTextLayout layout(text, button->font());
        QTextOption options;
        options.setWrapMode(QTextOption::WrapAtWordBoundaryOrAnywhere);
        layout.setTextOption(options);

        constexpr int horizontalPadding = 12;
        QStringList lines;

        layout.beginLayout();
        while (true) {
            QTextLine line = layout.createLine();
            if (!line.isValid())
                break;
            line.setLineWidth(BUTTON_SIZE - horizontalPadding);
            lines.append(text.mid(line.textStart(), line.textLength()).trimmed());
        }
        layout.endLayout();

        button->setText(lines.join(QLatin1Char('\n')));

        connect(button.get(), &QPushButton::toggled, this, [this, i, j, &button](bool checked){
            qDebug() << i << j << checked;
            m_table[i][j] = checked;
            if (checked)
                setButtonsMarked(m_buttonsMarked + 1);
            else
                setButtonsMarked(m_buttonsMarked - 1);
            updateBingo();
        });
        return button;
    };

    m_size = number;
    m_buttons.clear();
    m_table.clear();

    m_bingos_highlight[BingoType::COLUMN].clear();
    m_bingos_highlight[BingoType::ROW].clear();
    m_f_diag_bingo_highlight = false;
    m_s_diag_bingo_highlight = false;

    m_bingos_this_game[BingoType::COLUMN].clear();
    m_bingos_this_game[BingoType::ROW].clear();
    m_f_diag_bingo_this_game = false;
    m_s_diag_bingo_this_game = false;

    setButtonsMarked(0);

    if (!m_infinite_mode) {
        setCounter(0);
    }

    if (BingoItemsManager::instance().readFile("bestset.txt")) {
        std::cerr << "Error reading the file" << std::endl;
        for (int i = 0; i < number; ++i) {
            auto &row = m_buttons.emplace_back();
            for (int j = 0; j < number; ++j) {
                row.push_back(std::move(createButton(i, j, "Unknown")));
                m_grid->addWidget(row.back().get(), i, j);
            }
        }
        return;
    }
    for (int i = 0; i < number; ++i) {
        auto &row = m_buttons.emplace_back();
        m_table.emplace_back();
        m_bingos_highlight[0].push_back(false);
        m_bingos_highlight[1].push_back(false);
        m_bingos_this_game[0].push_back(false);
        m_bingos_this_game[1].push_back(false);
        for (int j = 0; j < number; ++j) {
            m_table[i].push_back(false);
            row.push_back(std::move(createButton(i, j, BingoItemsManager::instance().item(i * m_size + j))));
            m_grid->addWidget(row.back().get(), i, j);
        }
    }
}

void BingoFrame::toggleInfiniteMode(bool infinite_mode)
{
    m_infinite_mode = infinite_mode;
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
            if (!row && !column)
                break;
        }

        if (m_bingos_highlight[BingoType::COLUMN][i] != column)
            changedStatus(BingoType::COLUMN, column, i);
        m_bingos_highlight[BingoType::COLUMN][i] = column;

        if (m_bingos_highlight[BingoType::ROW][i] != row)
            changedStatus(BingoType::ROW, row, i);
        m_bingos_highlight[BingoType::ROW][i] = row;

        if (!m_table[i][i])
            f_diag = false;

        if(!m_table[i][m_size - i - 1])
            s_diag = false;
    }

    if (m_f_diag_bingo_highlight != f_diag)
        changedStatus(BingoType::F_DIAG, f_diag);
    m_f_diag_bingo_highlight = f_diag;

    if (m_s_diag_bingo_highlight != s_diag)
        changedStatus(BingoType::S_DIAG, s_diag);
    m_s_diag_bingo_highlight = s_diag;
}

void BingoFrame::changedStatus(int type, bool status, int k)
{

    constexpr auto checkDiag = [](int i, int j, bool diag) -> bool {
        return i == j && diag;
    };

    switch (type) {
    case BingoType::COLUMN:
        std::cout << "Column " << k + 1 << " changed from "
                  << m_bingos_highlight[BingoType::COLUMN][k] << " to " << status << std::endl;
        if (status == true) {
            if (!m_bingos_this_game[BingoType::COLUMN][k]) {
                incrementCounter();
                m_bingos_this_game[BingoType::COLUMN][k] = true;
            }
            for(int i = 0; i < m_size; ++i) {
                m_buttons[i][k]->setStyleSheet(bingoStyle);
            }
        } else {
            for(int i = 0; i < m_size; ++i) {
                if (!m_bingos_highlight[BingoType::ROW][i] && !checkDiag(i, k, m_f_diag_bingo_highlight) && !checkDiag(m_size - i - 1, k, m_s_diag_bingo_highlight))
                    m_buttons[i][k]->setStyleSheet(normalStyle);
            }
        }
        return;
    case BingoType::ROW:
        std::cout << "Row " << k + 1 << " changed from "
                  << m_bingos_highlight[BingoType::ROW][k] << " to " << status << std::endl;
        if (status == true) {
            if (!m_bingos_this_game[BingoType::ROW][k]) {
                incrementCounter();
                m_bingos_this_game[BingoType::ROW][k] = true;
            }
            for(int j = 0; j < m_size; ++j) {
                m_buttons[k][j]->setStyleSheet(bingoStyle);
            }
        } else {
            for(int j = 0; j < m_size; ++j) {
                if (!m_bingos_highlight[BingoType::COLUMN][j] && !checkDiag(k, j, m_f_diag_bingo_highlight) && !checkDiag(k, m_size - j - 1, m_s_diag_bingo_highlight))
                    m_buttons[k][j]->setStyleSheet(normalStyle);
            }
        }
        return;
    case BingoType::F_DIAG:
        std::cout << "Frist diag changed from " << m_f_diag_bingo_highlight << " to " << status << std::endl;
        if (status == true) {
            if (!m_f_diag_bingo_this_game) {
                incrementCounter();
                m_f_diag_bingo_this_game = true;
            }
            for(int i = 0; i < m_size; ++i) {
                m_buttons[i][i]->setStyleSheet(bingoStyle);
            }
        } else {
            for(int i = 0; i < m_size; ++i) {
                if (!m_bingos_highlight[BingoType::ROW][i] && !m_bingos_highlight[BingoType::COLUMN][i] && !checkDiag(i, m_size - i - 1, m_s_diag_bingo_highlight))
                    m_buttons[i][i]->setStyleSheet(normalStyle);
            }
        }
        return;
    case BingoType::S_DIAG:
        std::cout << "Second diag changed from " << m_s_diag_bingo_highlight << " to " << status << std::endl;
        if (status == true) {
            if (!m_s_diag_bingo_this_game) {
                incrementCounter();
                m_s_diag_bingo_this_game = true;
            }
            for(int i = 0; i < m_size; ++i) {
                m_buttons[i][m_size - i - 1]->setStyleSheet(bingoStyle);
            }
        } else {
            for(int i = 0; i < m_size; ++i) {
                if (!m_bingos_highlight[BingoType::ROW][i] && !m_bingos_highlight[BingoType::COLUMN][m_size - i - 1] && !checkDiag(i, m_size - i - 1, m_f_diag_bingo_highlight))
                    m_buttons[i][m_size - i - 1]->setStyleSheet(normalStyle);
            }
        }
        return;
    default:
        std::cerr << "Unrecognized BingoType! Aborting..." << std::endl;
    }
}

int BingoFrame::counter() const
{
    return m_counter;
}

void BingoFrame::setCounter(int newCounter)
{
    if (m_counter == newCounter)
        return;
    m_counter = newCounter;
    emit counterChanged();
}

void BingoFrame::incrementCounter()
{
    setCounter(m_counter + 1);
}

int BingoFrame::buttonsMarked() const
{
    return m_buttonsMarked;
}

void BingoFrame::setButtonsMarked(int newButtonsChecked)
{
    if (m_buttonsMarked == newButtonsChecked)
        return;
    m_buttonsMarked = newButtonsChecked;
    emit buttonsMarkedChanged();
}
