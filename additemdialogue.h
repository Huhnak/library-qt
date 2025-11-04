#ifndef ADDITEMDIALOGUE_H
#define ADDITEMDIALOGUE_H

#include <QDialog>

namespace Ui {
class AddItemDialogue;
}

class AddItemDialog : public QDialog
{
    Q_OBJECT

public:
    explicit AddItemDialog(QWidget *parent = nullptr);
    ~AddItemDialog();
    QVariantList getBookData() const;
    void setAvailableGenres(QStringList genreNames) const;
    void setAvailableTypes(QStringList typeNames) const;
    void setCurrentType(QString typeName) const;
    QString getType() const;
private slots:
    void on_typeComboBox_currentIndexChanged(int index);

private:
    QStringList availableTypes;
    Ui::AddItemDialogue *ui;
    void enableProperties(bool enable) const;
};


#endif // ADDITEMDIALOGUE_H
