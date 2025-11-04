#include "additemdialogue.h"
#include "ui_additemdialogue.h"
#include <QDate>

AddItemDialog::AddItemDialog(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::AddItemDialogue)
{
    ui->setupUi(this);

    ui->yearSpinBox->setMaximum(9999);
    ui->yearSpinBox->setValue( QDate::currentDate().year());
    ui->typeComboBox->currentIndex() !=0 ? enableProperties(false) : enableProperties(true);

}

AddItemDialog::~AddItemDialog()
{
    delete ui;
}
QVariantList AddItemDialog::getBookData() const{
    QVariantList data;
    data << ui->titleEdit->text();
    data << ui->authorEdit->text();
    data << ui->yearSpinBox->value();
    data << ui->genreComboBox->currentText();
    data << ui->availableCheckBox->isChecked();
    return data;
}

void AddItemDialog::setAvailableGenres(QStringList genreNames) const
{
    ui->genreComboBox->addItems(genreNames);
}

void AddItemDialog::setAvailableTypes(QStringList typeNames) const
{
    ui->typeComboBox->clear();
    ui->typeComboBox->addItems(typeNames);
}

void AddItemDialog::setCurrentType(QString typeName) const
{
    ui->typeComboBox->setCurrentText(typeName);
}

QString AddItemDialog::getType() const
{
    return ui->typeComboBox->currentText();
}

void AddItemDialog::on_typeComboBox_currentIndexChanged(int index)
{
        ui->typeComboBox->itemText(index) != "Книга" ? enableProperties(false) : enableProperties(true);

}

void AddItemDialog::enableProperties(bool enable) const
{
    ui->authorEdit->setEnabled(enable);
    ui->yearSpinBox->setEnabled(enable);
    ui->genreComboBox->setEnabled(enable);
    ui->availableCheckBox->setEnabled(enable);
}

