#include "bingoitemsmanager.h"

#include <fstream>
#include <iostream>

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
    std::string item;
    while (std::getline(file, item))
        m_items.push_back(item.c_str());
    return 0;
}

void BingoItemsManager::readFileFromAbsolutePath(std::string path)
{

}

const QString &BingoItemsManager::item(int index)
{
    if (index < 0 || index >= m_items.size())
        return {"Invalid index"};
    return m_items[index];
}
