#include "librarymodel.h"
#include <QMimeData>
#include <QIODevice>
#include <QFile>



LibraryModel::LibraryModel(QObject* parent){
    m_rootItem = new TreeItem({QVariant("Library (root)")}, nullptr, Root);
    setupModelData();
}
LibraryModel::~LibraryModel(){}

// --- ПЯТЬ ОБЯЗАТЕЛЬНЫХ МЕТОДОВ ДЛЯ ИЕРАРХИИ ---
QModelIndex LibraryModel::index(int row, int column, const QModelIndex& parent) const {
    if(!hasIndex(row, column, parent))
        return QModelIndex();
    TreeItem* childItem = getItem(parent)->child(row);
    if(childItem){
        return createIndex(row,column, childItem);
    }
    return QModelIndex();
}
QModelIndex LibraryModel::parent(const QModelIndex& index) const {
    if(!index.isValid())
        return QModelIndex();
    TreeItem* childItem = getItem(index);
    TreeItem* parentItem = childItem->parentItem();
    if(parentItem == m_rootItem || !parentItem)
        return QModelIndex();
    return createIndex(parentItem->row(),0,parentItem);
}
int LibraryModel::rowCount(const QModelIndex& parent) const {
    TreeItem* parentItem = getItem(parent);
    return parentItem ? parentItem->childCount() : 0;
}
int LibraryModel::columnCount(const QModelIndex& parent) const {
    return 5;
}
QVariant LibraryModel::data(const QModelIndex& index, int role) const {
    if(!index.isValid())return QVariant();
    TreeItem* item = getItem(index);
    if(!item) return QVariant();
    if (role == Qt::UserRole) {
        return item->type();
    }
    if (role == Qt::DisplayRole || role == Qt::EditRole){
        if(index.column() == 0){
            return item->data(0);
        }
        if (item->type() == Book){
            return item->data(index.column());
        }
    }
    return QVariant();
}

// --- Обязательные методы для CRUD/Отображения ---
QVariant LibraryModel::headerData(int section, Qt::Orientation orientation, int role) const {
    if (orientation == Qt::Horizontal && role == Qt::DisplayRole) {
        switch (section) {
        case 0: return "Название";
        case 1: return "Автор";
        case 2: return "Год издания";
        case 3: return "Жанр";
        case 4: return "Доступность";
        default: return QVariant();
        }
    }
    return QVariant();
}
Qt::ItemFlags LibraryModel::flags(const QModelIndex& index) const {
    if (!index.isValid())
        return QAbstractItemModel::flags(index) | Qt::ItemIsDropEnabled;

    Qt::ItemFlags defaultFlags = QAbstractItemModel::flags(index);
    ItemType itemType = getItem(index)->type();

    // Всегда разрешаем выбор и перетаскивание
    defaultFlags |= Qt::ItemIsSelectable | Qt::ItemIsEditable | Qt::ItemIsDragEnabled;

    // Контроль, куда можно бросать (для Drag-and-Drop)
    if (itemType == Book) {
        return defaultFlags & ~Qt::ItemIsDropEnabled; // Студент не может принимать
    }

    return defaultFlags | Qt::ItemIsDropEnabled;
}
bool LibraryModel::setData(const QModelIndex& index, const QVariant& value, int role){
    if (!index.isValid() || role != Qt::EditRole){
        return false;
    }
    TreeItem* item = getItem(index);
    bool result = item->setData(index.column(), value);

    if (result){
        emit dataChanged(index,index, {Qt::DisplayRole, Qt::EditRole});
    }
    return result;
}

// --- Методы для изменения структуры (CRUD) ---
bool LibraryModel::insertBook(int row, const QVariantList& data, const QModelIndex& parent){

    TreeItem* parentItem = getItem(parent);
    if (parentItem->type() != Genre) {
        qWarning() << "Ошибка: Книга может быть добавлена только в Жанр.";
        return false;
    }
    beginInsertRows(parent, row, row);
    TreeItem* newBookItem = new TreeItem(data,parentItem, Book);

    parentItem->appendChild(newBookItem);
    endInsertRows();
    return true;
}
bool LibraryModel::insertGenre(int row, const QVariantList& data, const QModelIndex& parent)
{
    TreeItem* parentItem = getItem(parent);
    if (parentItem->type() != Library) {
        qWarning() << "Ошибка: Жанр может быть добавлен только в Библиотеку.";
        return false;
    }
    beginInsertRows(parent, row, row);
    TreeItem* newGenreItem = new TreeItem(data,parentItem, Genre);

    parentItem->appendChild(newGenreItem);
    endInsertRows();
    return true;
}
bool LibraryModel::insertLibrary(int row, const QVariantList& data, const QModelIndex& parent)
{
    TreeItem* parentItem = m_rootItem;
    if (parentItem->type() != Root) {
        qWarning() << "Ошибка: Библиотека может быть добавлен только в Корень.";
        return false;
    }
    beginInsertRows(parent, row, row);
    TreeItem* newLibraryItem = new TreeItem(data,parentItem, Library);

    parentItem->appendChild(newLibraryItem);
    endInsertRows();
    return true;
}

bool LibraryModel::removeRows(int row, int count, const QModelIndex& parent){
    if (count <=0) return false;
    TreeItem* parentItem = getItem(parent);
    if (!parentItem || row < 0 || (row+count)> parentItem->childCount()) return false;

    beginRemoveRows(parent, row, row + count - 1);

    for (int i = 0; i < count; ++i) {
        TreeItem* itemToRemove = parentItem->child(row);
        parentItem->removeChild(row);
        delete itemToRemove;
    }
    endRemoveRows();
    return true;
}

TreeItem* LibraryModel::getItem(const QModelIndex& index) const{
    if (index.isValid()) {
        return static_cast<TreeItem*>(index.internalPointer());
    }
    return m_rootItem;
}
void LibraryModel::setupModelData(){

}
ItemType LibraryModel::getType(const QModelIndex& index) const {
    if (!index.isValid()) {
        // Если индекс невалиден, это корень модели
        return Root;
    }
    TreeItem* item = getItem(index);
    if (item) {
        return item->type();
    }
    // Если getItem вернул nullptr (например, если item->child(row) был nullptr),
    // возвращаем безопасное значение.
    return Root;
}
QStringList LibraryModel::getAllGenreNames()const{

    auto genreNames = QStringList();
    genreNames.append("Детектив");
    genreNames.append("Хоррор");
    genreNames.append("Приключение");
    return genreNames;
}

QStringList LibraryModel::mimeTypes() const {
    return { "application/x-treeitem" };
}
QMimeData *LibraryModel::mimeData(const QModelIndexList &indexes) const {
    if (indexes.isEmpty())
        return nullptr;

    QMimeData *mimeData = new QMimeData();
    QByteArray encodedData;
    QDataStream stream(&encodedData, QIODevice::WriteOnly);

    const QModelIndex &index = indexes.first();
    TreeItem *item = getItem(index);

    // Сохраняем нужные данные
    stream << item->data(0).toString()
           << static_cast<int>(item->type())
           << index.row(); // пригодится при перемещении
    mimeData->setData("application/x-treeitem", encodedData);

    // Чтобы знать, откуда перетаскивали
    mimeData->setProperty("sourceParent", QVariant::fromValue(QPersistentModelIndex(index.parent())));
    return mimeData;
}

bool LibraryModel::dropMimeData(const QMimeData *data, Qt::DropAction action,
                                int row, int column, const QModelIndex &parent)
{
    if (action == Qt::IgnoreAction)
        return true;

    if (!data->hasFormat("application/x-treeitem"))
        return false;

    QByteArray encoded = data->data("application/x-treeitem");
    QDataStream stream(&encoded, QIODevice::ReadOnly);

    QString name;
    int typeInt;
    int oldRow;
    stream >> name >> typeInt >> oldRow;
    ItemType type = static_cast<ItemType>(typeInt);

    QModelIndex sourceParentIndex = data->property("sourceParent").value<QPersistentModelIndex>();
    TreeItem *sourceParent = getItem(sourceParentIndex);
    TreeItem *targetParent = getItem(parent);

    // Если бросили "в пустоту" — считаем, что вставляем в корень
    if (!targetParent)
        targetParent = m_rootItem;

    // --- Проверяем допустимость места ---
    bool validDrop = false;
    switch (type) {
    case Library: validDrop = (targetParent->type() == Root); break;
    case Genre:   validDrop = (targetParent->type() == Library); break;
    case Book:    validDrop = (targetParent->type() == Genre); break;
    default: break;
    }

    if (!validDrop) {
        qWarning() << "⚠️ Недопустимое перемещение:" << name << "в" << targetParent->data(0);
        return false;
    }

    TreeItem *movedItem = sourceParent ? sourceParent->child(oldRow) : nullptr;
    if (!movedItem)
        return false;

    // Безопасно корректируем индекс вставки
    int insertRow = row;
    if (insertRow < 0 || insertRow > targetParent->childCount())
        insertRow = targetParent->childCount();

    // --- Перемещение узла ---
    beginMoveRows(sourceParentIndex, oldRow, oldRow, parent, insertRow);

    // удаляем из старого родителя
    sourceParent->m_childItems.removeAt(oldRow);
    // устанавливаем нового родителя
    movedItem->m_parentItem = targetParent;
    // вставляем в новое место
    targetParent->m_childItems.insert(insertRow, movedItem);

    endMoveRows();

    return true;
}

Qt::DropActions LibraryModel::supportedDropActions() const {
    return Qt::MoveAction;
}


bool LibraryModel::insertItem(int row, const QModelIndex &parent, const QList<QVariant> &data, ItemType type)
{
    TreeItem *parentItem = getItem(parent);

    if (row < 0 || row > parentItem->childCount())
        return false;

    beginInsertRows(parent, row, row);

    TreeItem *newItem = new TreeItem(data, parentItem, type);
    // Вставляем по нужному индексу
    parentItem->m_childItems.insert(row, newItem);
    newItem->m_parentItem = parentItem;

    endInsertRows();
    return true;
}
bool LibraryModel::restoreItem(TreeItem *item, const QModelIndex &parentIndex, int row)
{
    TreeItem *parentItem = getItem(parentIndex);
    if (!parentItem || !item) {
        delete item; // Если не удалось вставить, удаляем переданный объект
        return false;
    }

    if (row < 0 || row > parentItem->childCount())
        row = parentItem->childCount();

    // ЗАЩИЩЕННЫЕ ВЫЗОВЫ
    beginInsertRows(parentIndex, row, row);

    // Устанавливаем нового родителя и вставляем в список
    item->setParentItem(parentItem);
    parentItem->insertChild(row, item); // Используем новый helper TreeItem::insertChild

    endInsertRows();
    return true;
}

bool LibraryModel::saveToFile(const QString &fileName, bool isXml) const
{
    if (fileName.isEmpty()) return false;

    QFile file(fileName);
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text | QIODevice::Truncate)) {
        qWarning() << "Ошибка: Не удалось открыть файл для записи:" << file.errorString();
        return false;
    }

    if (isXml) {
        // --- СОХРАНЕНИЕ В XML ---
        QXmlStreamWriter writer(&file);
        writer.setAutoFormatting(true); // Для красивого форматирования
        writer.writeStartDocument();
        m_rootItem->writeToXml(writer);
        writer.writeEndDocument();
        // -------------------------
    } else {
        // --- СОХРАНЕНИЕ В JSON (существующий код) ---
        QJsonObject rootObject = m_rootItem->toJson();
        QJsonDocument doc(rootObject);
        QTextStream out(&file);
        out << doc.toJson(QJsonDocument::Indented);
    }

    file.close();
    return true;
}
bool LibraryModel::loadFromFile(const QString &fileName, bool isXml)
{
    if (fileName.isEmpty()) return false;

    QFile file(fileName);
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        qWarning() << "Ошибка: Не удалось открыть файл для чтения:" << file.errorString();
        return false;
    }

    TreeItem* newRootItem = nullptr;
    QByteArray fileData = file.readAll();
    file.close();

    if (isXml) {
        // --- ЗАГРУЗКА ИЗ XML ---
        QXmlStreamReader reader(fileData);

        // Ищем корневой элемент ("Root")
        while (!reader.atEnd() && !reader.hasError()) {
            QXmlStreamReader::TokenType token = reader.readNext();
            if (token == QXmlStreamReader::StartElement) {
                if (reader.name().toString() == "Root") {
                    newRootItem = TreeItem::readFromXml(reader, nullptr);
                    break;
                }
            }
        }
        if (!newRootItem || reader.hasError()) {

            // Если newRootItem не был создан, и Reader находится в состоянии ошибки,
            // логируем и завершаем.
            if (reader.hasError()) {
                // Ошибка "PrematureEndOfDocument" часто возникает при пустом файле
                // или некорректном завершении, но другие ошибки (например, неправильная
                // структура) являются более критичными.
                qWarning() << "Ошибка парсинга XML после загрузки:" << reader.errorString();
            }
            delete newRootItem;
            return false;
        }
        // -------------------------
    } else {
        // --- ЗАГРУЗКА ИЗ JSON (существующий код) ---
        QJsonParseError parseError;
        QJsonDocument doc = QJsonDocument::fromJson(fileData, &parseError);

        if (parseError.error != QJsonParseError::NoError || !doc.isObject()) {
            qWarning() << "Ошибка парсинга JSON:" << parseError.errorString();
            return false;
        }
        newRootItem = TreeItem::fromJson(doc.object(), nullptr);
    }

    if (!newRootItem) {
        qWarning() << "Ошибка загрузки: Не удалось создать корневой элемент.";
        return false;
    }

    // 2. Начинаем сброс модели, чтобы уведомить представления
    beginResetModel();
    // 3. Удаляем старые данные
    delete m_rootItem;
    // 4. Устанавливаем новые данные
    m_rootItem = newRootItem;
    // 5. Завершаем сброс модели
    endResetModel();

    return true;
}
