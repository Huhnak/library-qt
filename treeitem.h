#ifndef TREEITEM_H
#define TREEITEM_H

#include <QVariant>
#include <QJsonArray>
#include <QJsonObject>
#include <QXmlStreamWriter>

enum ItemType{
    Root,
    Library,
    Genre,
    Book,
};

class TreeItem
{
public:
    explicit TreeItem(const QList<QVariant>& data, TreeItem* parent = nullptr, ItemType type = Root);
    ~TreeItem();

    void appendChild(TreeItem* child);
    TreeItem* child(int row);
    int childCount() const;
    QVariant data(int column) const;
    bool setData(int column, QVariant data);
    int row() const;
    TreeItem* parentItem();
    ItemType type() const;
    void removeChild(int row);
    TreeItem* m_parentItem;
    QList<TreeItem*> m_childItems;

    QJsonObject toJson() const;
    static TreeItem* fromJson(const QJsonObject &json, TreeItem* parent = nullptr);

    void writeToXml(QXmlStreamWriter &writer) const;
    static TreeItem* readFromXml(QXmlStreamReader &reader, TreeItem* parent);

    void setParentItem(TreeItem* parent) { m_parentItem = parent; }
    void insertChild(int row, TreeItem* child);

private:
    QList<QVariant> m_itemData;
    ItemType m_type;
};

#endif // TREEITEM_H
