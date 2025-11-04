#ifndef BOOKDELEGATE_H
#define BOOKDELEGATE_H

#include <QStyledItemDelegate>
#include <QColor>
#include "treeitem.h" // Для ItemType

/**
 * @brief Делегат для подсветки строк в зависимости от статуса "Доступно".
 * Выделяет красным цветом, если книга недоступна (Колонка 4 == false).
 */
class BookDelegate : public QStyledItemDelegate
{
    Q_OBJECT
public:
    explicit BookDelegate(QObject *parent = nullptr);

    void paint(QPainter *painter, const QStyleOptionViewItem &option, const QModelIndex &index) const override;
};

#endif // BOOKDELEGATE_H
