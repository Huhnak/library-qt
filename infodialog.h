#ifndef INFODIALOG_H
#define INFODIALOG_H

#include <QDialog>
#include <QLineEdit>
#include <QSpinBox>
#include <QDoubleSpinBox>
#include <QCheckBox>
#include <QComboBox>
#include <QPushButton>
#include <QDialogButtonBox>
#include <QGridLayout>
#include <QLabel>
#include <QMessageBox>
#include <QRegularExpressionValidator>

/**
 * @brief Модальное окно для ввода информации с валидацией.
 */
class InfoDialog : public QDialog
{
    Q_OBJECT

public:
    explicit InfoDialog(QWidget *parent = nullptr);
    ~InfoDialog();

protected:
    // Переопределение метода accept() для реализации валидации перед закрытием по OK
    void accept() override;

private:
    // UI элементы
    QLineEdit *nameEdit;
    QSpinBox *ageSpinBox;
    QDoubleSpinBox *gpaSpinBox;
    QCheckBox *enrolledCheckBox;
    QComboBox *majorComboBox;
    QDialogButtonBox *buttonBox;

    /**
     * @brief Создает и настраивает все элементы UI.
     */
    void setupUi();

    /**
     * @brief Применяет современные стили QSS к виджетам.
     */
    void applyStyles();

    /**
     * @brief Выполняет все проверки валидности данных.
     * @return true, если все поля валидны; false в противном случае.
     */
    bool validateInputs();
};

#endif // INFODIALOG_H
