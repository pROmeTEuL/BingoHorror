#ifndef BINGOITEMSMANAGER_H
#define BINGOITEMSMANAGER_H

#include <QString>

#include <string>
#include <vector>

class BingoItemsManager
{
public:
    static BingoItemsManager &instance();

    int readFile(std::string filename = "defaultset.txt");
    void readFileFromAbsolutePath(std::string path);

    const QString &item(int index);

private:
    BingoItemsManager() = default;

private:
    std::vector<QString> m_items;
};

#endif // BINGOITEMSMANAGER_H
