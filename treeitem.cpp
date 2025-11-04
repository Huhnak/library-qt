#include "treeitem.h"

TreeItem::TreeItem(const QList<QVariant>& data, TreeItem* parent, ItemType type){
    m_itemData = data;
    m_parentItem = parent;
    m_type = type;
    m_childItems = QList<TreeItem*>();
}
TreeItem::~TreeItem(){
    qDeleteAll(m_childItems);
}

void TreeItem::appendChild(TreeItem* child){
    if (m_type == Book) return;
    child->m_parentItem = this;
    m_childItems.append(child);
}
TreeItem* TreeItem::child(int row){
    if (row < 0 || row >= m_childItems.size() || m_type == Book)
        return nullptr;
    return m_childItems.at(row);

}
int TreeItem::childCount() const{
    return m_childItems.count();
}
QVariant TreeItem::data(int column) const {
    if (column < 0 || column >= m_itemData.size())
        return QVariant();
    if (m_type == Book)
        return m_itemData.at(column);
    else if(m_type == Genre || m_type == Library || m_type == Root){
        if (column == 0)
            return m_itemData.at(0);
        else
            return QVariant();
    }
    return QVariant();

}
bool TreeItem::setData(int column, QVariant data){
    if (column < 0 || column >= m_itemData.size())
        return false;
    if(m_type == Genre || m_type == Library || m_type == Root){
        if (column == 0){
            m_itemData[0] = data;
            return true;
        }
        else
            return false;
    }
    else if(m_type == Book){
        m_itemData[column] = data;
        return true;
    }
    return false;
}
int TreeItem::row() const {
    const TreeItem* root = this;
    while (root->m_parentItem != nullptr)
        root = root->m_parentItem;

    int index = -1;
    int counter = 0;
    std::function<bool(const TreeItem*)> traverse = [&](const TreeItem* node) -> bool {
        if (node == this) {
            index = counter;
            return true;
        }
        counter++;
        for (TreeItem* child : node->m_childItems) {
            if (traverse(child)) return true;
        }
        return false;
    };
    traverse(root);
    return index;
}
TreeItem* TreeItem::parentItem(){
    return m_parentItem;
}
ItemType TreeItem::type() const{return m_type;}
void TreeItem::removeChild(int row)
{
    if (row >= 0 && row < m_childItems.size())
    {
        m_childItems.removeAt(row);
    }
}


QJsonObject TreeItem::toJson() const {
    QJsonObject obj;
    obj["type"] = (int)m_type;

    QJsonArray dataArray;
    for (const QVariant& var : m_itemData) {
        dataArray.append(QJsonValue::fromVariant(var));
    }
    obj["data"] = dataArray;

    QJsonArray childrenArray;
    for (const TreeItem* child : m_childItems) {
        childrenArray.append(child->toJson());
    }
    obj["children"] = childrenArray;

    return obj;
}

TreeItem* TreeItem::fromJson(const QJsonObject &json, TreeItem* parent) {
    if (json.isEmpty()) return nullptr;

    ItemType type = (ItemType)json["type"].toInt();
    QList<QVariant> data;

    QJsonArray dataArray = json["data"].toArray();
    for (const QJsonValue& val : dataArray) {
        data.append(val.toVariant());
    }

    TreeItem* item = new TreeItem(data, parent, type);

    QJsonArray childrenArray = json["children"].toArray();
    for (const QJsonValue& val : childrenArray) {
        if (val.isObject()) {
            TreeItem* child = fromJson(val.toObject(), item);
            item->m_childItems.append(child);
        }
    }

    return item;
}


void TreeItem::insertChild(int row, TreeItem* child)
{
    if (m_type == Book) return; // Книга не может иметь детей
    if (row < 0 || row > m_childItems.size()) return;

    child->m_parentItem = this;
    m_childItems.insert(row, child);
}


void TreeItem::writeToXml(QXmlStreamWriter &writer) const
{
    // Открываем элемент с именем, соответствующим типу
    QString tagName;
    switch (m_type) {
    case Library: tagName = "Library"; break;
    case Genre:   tagName = "Genre"; break;
    case Book:    tagName = "Book"; break;
    case Root:    tagName = "Root"; break;
    }

    writer.writeStartElement(tagName);

    // Записываем данные как атрибуты или вложенные теги.
    // Для простоты используем вложенные теги.
    // Если тип - Книга (Book), записываем все 5 полей.
    if (m_type == Book) {
        writer.writeTextElement("Title", m_itemData.value(0).toString());
        writer.writeTextElement("Author", m_itemData.value(1).toString());
        writer.writeTextElement("Year", m_itemData.value(2).toString());
        writer.writeTextElement("GenreName", m_itemData.value(3).toString());
        writer.writeTextElement("Available", m_itemData.value(4).toBool() ? "true" : "false");
    } else {
        // Для Library/Genre/Root записываем только название
        writer.writeTextElement("Name", m_itemData.value(0).toString());
    }

    // Рекурсивно записываем дочерние элементы
    for (const TreeItem* child : m_childItems) {
        child->writeToXml(writer);
    }

    writer.writeEndElement(); // Закрываем элемент
}

// treeitem.cpp

TreeItem* TreeItem::readFromXml(QXmlStreamReader &reader, TreeItem* parent)
{
    // 1. Проверка и определение типа
    // Ожидаем, что reader.readNext() был вызван во внешней функции,
    // и мы находимся на StartElement.
    if (reader.tokenType() != QXmlStreamReader::StartElement) {
        // Если это не StartElement (например, пробел или комментарий), читаем дальше, пока не найдем его
        while(reader.readNext() != QXmlStreamReader::StartElement && !reader.atEnd() && !reader.hasError());
        if (reader.tokenType() != QXmlStreamReader::StartElement) return nullptr;
    }

    QString tagName = reader.name().toString();
    ItemType type = Root;

    // Определяем тип узла
    if (tagName == "Library") {
        type = Library;
    } else if (tagName == "Genre") {
        type = Genre;
    } else if (tagName == "Book") {
        type = Book;
    } else if (tagName == "Root") {
        type = Root;
    } else {
        // Неизвестный тег, пропускаем
        return nullptr;
    }

    // 2. Инициализация элемента с правильным размером данных
    int dataSize = (type == Book) ? 5 : 1;
    QList<QVariant> sizedData;
    sizedData.resize(dataSize); // Создаем список QVariant::Invalid нужного размера

    // Создаем элемент, используя sizedData. Теперь newItem->m_itemData имеет правильный размер!
    TreeItem* newItem = new TreeItem(sizedData, parent, type);

    // 3. Цикл чтения до EndElement текущего узла
    while (!reader.atEnd()) {
        reader.readNext();

        if (reader.tokenType() == QXmlStreamReader::EndElement && reader.name().toString() == tagName) {
            break; // Достигли закрывающего тега текущего узла (например, </Book>)
        }

        if (reader.hasError()) {
            qWarning() << "XML Parse Error during read:" << reader.errorString();
            delete newItem;
            return nullptr;
        }

        if (reader.tokenType() == QXmlStreamReader::StartElement) {
            QString currentTag = reader.name().toString();

            // A) Если это рекурсивный дочерний узел
            if (currentTag == "Library" || currentTag == "Genre" || currentTag == "Book") {
                // Рекурсивный вызов, передаем текущий newItem как родителя
                TreeItem* child = readFromXml(reader, newItem);
                if (child) {
                    newItem->appendChild(child);
                }
            }
            // B) Если это тег данных (Name, Title, Author и т.д.)
            else {
                // Читаем содержимое и потребляем весь элемент (StartTag, Content, EndTag)
                QString textValue = reader.readElementText();

                // Теперь мы можем безопасно использовать setData, т.к. m_itemData имеет размер >= 1
                if (type == Book) {
                    if (currentTag == "Title") newItem->setData(0, textValue);
                    else if (currentTag == "Author") newItem->setData(1, textValue);
                    // Для Year используем toInt()
                    else if (currentTag == "Year") newItem->setData(2, textValue.toInt());
                    else if (currentTag == "GenreName") newItem->setData(3, textValue);
                    // Для Available используем логику для булевого значения
                    else if (currentTag == "Available") newItem->setData(4, (textValue.toLower() == "true"));
                } else if (currentTag == "Name") {
                    // Для Root, Library, Genre
                    newItem->setData(0, textValue);
                }
            }
        }
    }

    return newItem;
}
