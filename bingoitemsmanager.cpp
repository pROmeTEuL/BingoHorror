#include "bingoitemsmanager.h"

#include <fstream>
#include <iostream>
#include <unordered_set>

BingoItemsManager &BingoItemsManager::instance()
{
    static BingoItemsManager bim;
    return bim;
}

int BingoItemsManager::readFile(std::string filename)
{
    std::ifstream file(filename);
    if (!file) {
        std::cerr << "File \"" << filename << "\"does not exist" << std::endl;
        return 1;
    }
    m_items.clear();
    m_items.clear();
    std::string item;
    while (std::getline(file, item))
        m_items.push_back(item.c_str());
    if(m_randomized) {
        auto len = m_items.size();
        std::unordered_set<int> randomized_indexes;
        std::unordered_set<QString*> randomized_items;
        size_t last_size = randomized_indexes.size();
        while (randomized_items.size() < len) {
            auto random_index = rand() % len;
            randomized_indexes.emplace(random_index);
            if (randomized_indexes.size() != last_size)
                randomized_items.emplace(new QString(m_items[random_index]));
            last_size = randomized_indexes.size();
        }
        m_items.clear();
        for (auto el1 : randomized_items) {
            m_items.push_back(*el1);
            delete el1;
        }
        randomized_items.clear();
    }
    return 0;
}

void BingoItemsManager::readFileFromAbsolutePath(std::string path)
{

}

const QString &BingoItemsManager::item(size_t index)
{
    if (index < 0 || index >= m_items.size())
        return {"Invalid index"};
    return m_items[index];
}

void BingoItemsManager::toggleRandomized(bool randomized)
{
    m_randomized = randomized;
}

BingoItemsManager::BingoItemsManager()
{
    srand(time(0));
}
