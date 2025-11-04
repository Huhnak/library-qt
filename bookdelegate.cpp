#include "bookdelegate.h"
#include <QPainter>
#include <QApplication>
#include <QModelIndex>
#include <QAbstractItemModel>

BookDelegate::BookDelegate(QObject *parent)
    : QStyledItemDelegate(parent)
{
}

void BookDelegate::paint(QPainter *painter, const QStyleOptionViewItem &option, const QModelIndex &index) const
{
    QAbstractItemModel *model = const_cast<QAbstractItemModel*>(index.model());
    if (!model) {
        QStyledItemDelegate::paint(painter, option, index);
        return;
    }

    // Получаем тип элемента (предполагаем, что он в Qt::UserRole, Колонка 0)
    QModelIndex typeIndex = index.sibling(index.row(), 0);
    int itemType = typeIndex.data(Qt::UserRole).toInt();

    // Если это Книга
    if (itemType == Book) {
        // Проверяем доступность (Колонка 4)
        QModelIndex availableIndex = index.sibling(index.row(), 4);
        QVariant availableData = availableIndex.data(Qt::DisplayRole);

        if (availableData.isValid()) {
            QStyleOptionViewItem adjustedOption = option;

            // Если книга недоступна (false), красим в красный
            if (!availableData.toBool()) {
                adjustedOption.palette.setBrush(QPalette::All, QPalette::Accent, QColor("#2e0101"));
            }
            // Если книга доступна (true), красим в зеленый
            else {
                adjustedOption.palette.setBrush(QPalette::All, QPalette::Accent, QColor("#042e01"));
            }

            // Защита от выделения: если элемент выделен, Qt переопределит цвет,
            // поэтому используем оригинальный цвет выделения
            if (option.state & QStyle::State_Selected) {
                // Если элемент выделен, используем оригинальный цвет выделения
                painter->fillRect(option.rect, option.palette.highlight());
            } else {
                // Иначе используем наш фоновый цвет
                painter->fillRect(option.rect, adjustedOption.palette.accent());
            }

            // Отрисовываем сам элемент, используя стандартный делегат для текста и границ
            QStyledItemDelegate::paint(painter, adjustedOption, index);
            return;
        }
    }

    // Для всех остальных элементов и колонок используем стандартную отрисовку
    QStyledItemDelegate::paint(painter, option, index);
}
