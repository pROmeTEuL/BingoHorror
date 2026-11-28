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
        for (int j = 0; j < number; ++j) {
            std::unique_ptr<QPushButton> button = std::make_unique<QPushButton>(this);
            button->setCheckable(true);
            button->setText(BingoItemsManager::instance().item(i * number + j));
            button->setMaximumWidth(BUTTON_SIZE);
            button->setMinimumWidth(BUTTON_SIZE);
            button->setMaximumHeight(BUTTON_SIZE);
            button->setMinimumHeight(BUTTON_SIZE);
            button->resize(button->sizeHint().width(), button->sizeHint().height());
            connect(button.get(), &QPushButton::toggled, this, [this, i, j, &button](bool checked){
                qDebug() << i << j << checked;
            });

            row.push_back(std::move(button));
            m_grid->addWidget(row.back().get(), i, j);
        }
    }
}
