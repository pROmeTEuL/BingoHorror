#ifndef BINGOITEMSMANAGER_H
#define BINGOITEMSMANAGER_H

#include <QObject>
#include <QString>

#include <string>
#include <vector>

class BingoItemsManager : public QObject
{

    Q_OBJECT
public:
    static BingoItemsManager &instance();

    int readFile(std::string filename = "defaultset.txt");
    void readFileFromAbsolutePath(std::string path);

    const QString &item(size_t index);

public slots:
    void toggleRandomized(bool randomized);

private:
    BingoItemsManager();

private:
    std::vector<QString> m_items;
    bool m_randomized = true;
};

#endif // BINGOITEMSMANAGER_H
