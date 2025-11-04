#ifndef LIBRARYMODEL_H
#define LIBRARYMODEL_H

#include <QAbstractItemModel>
#include "treeitem.h"

class LibraryModel : public QAbstractItemModel
{
public:
    explicit LibraryModel(QObject* parent = nullptr);
    ~LibraryModel() override;

    // --- ПЯТЬ ОБЯЗАТЕЛЬНЫХ МЕТОДОВ ДЛЯ ИЕРАРХИИ ---
    QModelIndex index(int row, int column, const QModelIndex& parent = QModelIndex()) const override;
    QModelIndex parent(const QModelIndex& index) const override;
    int rowCount(const QModelIndex& parent = QModelIndex()) const override;
    int columnCount(const QModelIndex& parent = QModelIndex()) const override;
    QVariant data(const QModelIndex& index, int role = Qt::DisplayRole) const override;

    // --- Обязательные методы для CRUD/Отображения ---
    QVariant headerData(int section, Qt::Orientation orientation, int role = Qt::DisplayRole) const override;
    Qt::ItemFlags flags(const QModelIndex& index) const override;
    bool setData(const QModelIndex& index, const QVariant& value, int role = Qt::EditRole) override;

    // --- Методы для изменения структуры (CRUD) ---
    bool insertLibrary(int row, const QVariantList& data, const QModelIndex& parent = QModelIndex());
    bool insertGenre(int row, const QVariantList& data, const QModelIndex& parent);
    bool insertBook(int row, const QVariantList& data, const QModelIndex& parent);
    bool removeRows(int row, int count, const QModelIndex& parent = QModelIndex()) override;
    ItemType getType(const QModelIndex& index)const;
    QStringList getAllGenreNames()const;

    // drag and drop
    QStringList mimeTypes() const override;
    QMimeData *mimeData(const QModelIndexList &indexes) const override;
    bool dropMimeData(const QMimeData *data, Qt::DropAction action, int row, int column, const QModelIndex &parent) override;
    Qt::DropActions supportedDropActions() const override;
     bool insertItem(int row, const QModelIndex &parent, const QList<QVariant> &data, ItemType type);
    bool restoreItem(TreeItem *item, const QModelIndex &parentIndex, int row);
    TreeItem* rootItem() const { return m_rootItem; }

     TreeItem* getItem(const QModelIndex& index) const; // Вспомогательный метод



     bool saveToFile(const QString &fileName,bool isXml) const;
     bool loadFromFile(const QString &fileName,bool isXml);
private:
    void setupModelData();                             // Инициализация данных
    TreeItem* m_rootItem;
};

#endif // LIBRARYMODEL_H
