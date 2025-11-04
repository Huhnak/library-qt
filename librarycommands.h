#ifndef LIBRARYCOMMANDS_H
#define LIBRARYCOMMANDS_H

#include <QUndoCommand>
#include <QModelIndex>
#include <QList>
#include <QVariant>
#include "librarymodel.h"
#include "treeitem.h"

class LibraryModel; // Предварительное объявление

// --- Команда для добавления элемента ---
class AddItemCommand : public QUndoCommand
{
public:
    AddItemCommand(LibraryModel *model, const QModelIndex &parentIndex,
                   const QList<QVariant> &data, ItemType type,
                   QUndoCommand *parent = nullptr);
    void undo() override;
    void redo() override;

private:
    LibraryModel *m_model;
    QModelIndex m_parentIndex;
    QList<QVariant> m_data;
    ItemType m_type;
    int m_row;
};

// --- Команда для удаления элемента ---
class RemoveItemCommand : public QUndoCommand
{
public:
    // Конструктор только захватывает данные (индекс, родитель, элемент),
    // не выполняя удаление. Удаление происходит в redo().
    RemoveItemCommand(LibraryModel *model, const QModelIndex &index,
                      QUndoCommand *parent = nullptr);
    ~RemoveItemCommand() override;

    void undo() override;
    void redo() override;

private:
    LibraryModel *m_model;
    QModelIndex m_index; // Индекс удаляемого элемента (для получения TreeItem* в конструкторе)
    QModelIndex m_parentIndex;
    int m_row;

    // Хранит указатель на удаленный TreeItem для восстановления.
    // Команда владеет этим объектом, пока он не будет восстановлен.
    TreeItem* m_removedItemData;
};

// --- Команда для редактирования элемента ---
class EditItemCommand : public QUndoCommand
{
public:
    EditItemCommand(LibraryModel *model, const QModelIndex &index,
                    const QVariantList &newData,
                    QUndoCommand *parent = nullptr);
    void undo() override;
    void redo() override;

private:
    LibraryModel *m_model;
    QModelIndex m_index;
    QList<QVariant> m_oldData;
    QList<QVariant> m_newData;
};

#endif // LIBRARYCOMMANDS_H
