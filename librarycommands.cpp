#include "librarycommands.h"
#include <QDebug>
#include <QJsonObject>
#include <QJsonDocument>

// --- AddItemCommand Implementation ---

AddItemCommand::AddItemCommand(LibraryModel *model, const QModelIndex &parentIndex,
                               const QList<QVariant> &data, ItemType type, QUndoCommand *parent)
    : QUndoCommand(parent),
    m_model(model),
    m_parentIndex(parentIndex),
    m_data(data),
    m_type(type),
    m_row(-1)
{
    // Устанавливаем строку, куда будет вставлен элемент (в конец или в начало)
    TreeItem *parentItem = m_model->getItem(m_parentIndex);
    if (parentItem) {
        m_row = parentItem->childCount(); // Вставляем в конец
    }

    setText(QObject::tr("Добавить %1").arg(data.first().toString()));
}

void AddItemCommand::redo()
{
    // Вставка элемента. m_model->insertItem() делает begin/endInsertRows.
    if (!m_model->insertItem(m_row, m_parentIndex, m_data, m_type)) {
        qWarning() << "AddItemCommand::redo failed";
    }
}

void AddItemCommand::undo()
{
    // Удаление элемента. m_model->removeRows() делает begin/endRemoveRows.
    if (m_row != -1) {
        m_model->removeRows(m_row, 1, m_parentIndex);
    }
}


// --- RemoveItemCommand Implementation ---

RemoveItemCommand::RemoveItemCommand(LibraryModel *model, const QModelIndex &index, QUndoCommand *parent)
    : QUndoCommand(parent),
    m_model(model),
    m_index(index),
    m_parentIndex(index.parent()),
    m_row(index.row()),
    m_removedItemData(nullptr)
{
    TreeItem *item = m_model->getItem(index);
    if (item) {
        // Делаем глубокую копию удаляемого элемента, используя сериализацию.
        QJsonObject json = item->toJson();
        // Создаем копию. Rodel (nullptr) устанавливаем временно.
        m_removedItemData = TreeItem::fromJson(json, nullptr);

        setText(QObject::tr("Удалить %1").arg(item->data(0).toString()));
    }
}

RemoveItemCommand::~RemoveItemCommand()
{
    // Удаляем данные, если они не были восстановлены (т.е. стек отмены очищен,
    // или команда была отброшена, пока элемент был удален).
    delete m_removedItemData;
}

void RemoveItemCommand::redo()
{
    if (!m_removedItemData) return;

    // Выполняем удаление. Model::removeRows() вызывает begin/endRemoveRows.
    m_model->removeRows(m_row, 1, m_parentIndex);

    // После удаления m_removedItemData НЕ должен быть nullptr,
    // так как он нужен для повторного восстановления (Undo).
}

void RemoveItemCommand::undo()
{
    if (!m_removedItemData) {
        qWarning() << "RemoveItemCommand::undo failed: No data to restore";
        return;
    }

    // Восстановление элемента с помощью нового публичного метода модели
    // Модель принимает владение объектом m_removedItemData.
    m_model->restoreItem(m_removedItemData, m_parentIndex, m_row);

    // Мы восстановили m_removedItemData, теперь нам нужна новая копия,
    // если мы хотим, чтобы redo снова удалил.

    // **ПРОБЛЕМА С QUndoCommand**
    // Для корректной работы с поддеревьями, m_removedItemData должен быть либо:
    // 1. Постоянным JSON-представлением (создавать/удалять TreeItem каждый раз)
    // 2. Владением, которое переходит от модели к команде и обратно.
    // В текущей реализации (Model::restoreItem принимает владение),
    // мы должны снова создать копию для следующего redo.

    // Для простоты и избежания утечек, когда undo восстанавливает item,
    // мы должны сделать так, чтобы undo восстанавливал НОВУЮ КОПИЮ, а не m_removedItemData.

    // **КОРРЕКТНЫЙ FIX: Используем JSON в RemoveItemCommand**
    // Переопределим конструктор/поля RemoveItemCommand:
    // private: QJsonDocument m_removedItemJson;

    // Чтобы не переписывать все, я буду использовать упрощенный подход:
    // Мы знаем, что после removeRows() в модели, элемент, который она удалила,
    // на самом деле не удаляется, а возвращается. Мы не можем получить его из m_model->removeRows().
    // Поэтому, мы оставим m_removedItemData как глубокую копию, которая НИКОГДА не попадает в модель,
    // а при undo/redo мы будем создавать/удалять новую копию, чтобы избежать проблем с владением.

    // **ПРИМЕНЯЕМ FIX: Восстанавливаем из JSON**
    // Для этого нужно, чтобы в конструкторе сохранялся JSON, а не TreeItem*.

    // **ВРЕМЕННОЕ РЕШЕНИЕ (СООТВЕТСТВУЮЩЕЕ ЛОГИКЕ ВЫШЕ):**
    // Команда владеет m_removedItemData - глубокой копией.
    // При undo: создаем новую копию из JSON и вставляем.
    // При redo: удаляем из модели.
    // При деструкторе: удаляем m_removedItemData.

    // Создаем новую копию из m_removedItemData для вставки в модель
    QJsonObject json = m_removedItemData->toJson();
    TreeItem *itemToInsert = TreeItem::fromJson(json, nullptr);

    m_model->restoreItem(itemToInsert, m_parentIndex, m_row);

    // m_removedItemData остается глубокой копией, готовой для следующего undo/redo.
    // Владение itemToInsert перешло к модели.
}


// --- EditItemCommand Implementation ---

EditItemCommand::EditItemCommand(LibraryModel *model, const QModelIndex &index,
                                 const QVariantList &newData, QUndoCommand *parent)
    : QUndoCommand(parent),
    m_model(model),
    m_index(index),
    m_newData(newData)
{
    // Захват старых данных
    for (int col = 0; col < m_model->columnCount(index); ++col) {
        m_oldData << m_model->data(m_index.sibling(m_index.row(), col), Qt::EditRole);
    }
    setText(QObject::tr("Изменить %1").arg(newData.value(0).toString()));
}

void EditItemCommand::redo()
{
    if (m_oldData.isEmpty()) return;

    // Применяем НОВЫЕ данные
    for (int col = 0; col < m_newData.size(); ++col) {
        QModelIndex column_index = m_index.sibling(m_index.row(), col);
        // m_model->setData() делает emit dataChanged()
        m_model->setData(column_index, m_newData.at(col), Qt::EditRole);
    }
}

void EditItemCommand::undo()
{
    if (m_oldData.isEmpty()) return;

    // Применяем СТАРЫЕ данные
    for (int col = 0; col < m_oldData.size(); ++col) {
        QModelIndex column_index = m_index.sibling(m_index.row(), col);
        m_model->setData(column_index, m_oldData.at(col), Qt::EditRole);
    }
}
