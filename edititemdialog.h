#ifndef EDITITEMDIALOG_H
#define EDITITEMDIALOG_H

#include <QDialog>
#include <QLineEdit>
#include <QSpinBox>
#include <QCheckBox>
#include <QComboBox>
#include <QDialogButtonBox>
#include <QMessageBox>
#include <QGridLayout>
#include <QLabel>
#include <QVariantList>
#include "bookdata.h" // Нужен для AvailableGenres
#include "treeitem.h"

namespace Ui {
class EditItemDialog; // Используем, если был создан UI файл
}

/**
 * @brief Диалог для редактирования существующей записи (TreeItem::Book).
 * Работает с данными в формате QVariantList.
 */
class EditItemDialog : public QDialog
{
    Q_OBJECT

public:
    // Конструктор принимает существующие данные книги для инициализации полей
    explicit EditItemDialog(const QVariantList &initialData, ItemType type, QWidget *parent = nullptr);
    ~EditItemDialog();

    /**
     * @brief Возвращает отредактированные данные книги в формате QVariantList.
     * Порядок: Title, Author, Year, Genre, IsAvailable.
     */
    QVariantList getBookData() const;

protected:
    void accept() override;

private:
    // UI элементы
    QLineEdit *titleEdit;
    QLineEdit *authorEdit;
    QSpinBox *yearSpinBox;
    QCheckBox *availableCheckBox;
    QComboBox *genreComboBox;
    QDialogButtonBox *buttonBox;
    ItemType type;

    QVariantList m_bookData; // Хранит текущие (и измененные) данные

    void setupUi();
    void applyStyles();
    void loadDataToUi();
    bool validateInputs();
};

#endif // EDITITEMDIALOG_H
