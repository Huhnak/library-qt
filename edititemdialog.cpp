#include "edititemdialog.h"
#include <QVBoxLayout>
#include <QFrame>
#include <QDateTime>

EditItemDialog::EditItemDialog(const QVariantList &initialData,ItemType type, QWidget *parent)
    : QDialog(parent), m_bookData(initialData), type(type)
{
    // Проверка, что передано достаточно данных для книги (5 колонок)
    if (m_bookData.size() < 5) {
        // Инициализируем пустыми значениями, чтобы избежать сбоев
        m_bookData.resize(5);
        m_bookData[0] = "";      // Title
        m_bookData[1] = "";      // Author
        m_bookData[2] = QDateTime::currentDateTime().date().year(); // Year
        m_bookData[3] = AvailableGenres.isEmpty() ? "" : AvailableGenres.first(); // Genre
        m_bookData[4] = false;   // IsAvailable
    }
    setWindowTitle(tr("Редактировать запись книги"));
    setMinimumWidth(400);

    setupUi();
    loadDataToUi(); // Загрузка полученных данных в UI
    applyStyles();
}

EditItemDialog::~EditItemDialog()
{
}

void EditItemDialog::setupUi()
{
    // Главная компоновка
    auto mainLayout = new QVBoxLayout(this);
    mainLayout->setContentsMargins(25, 25, 25, 25);
    mainLayout->setSpacing(15);

    // Сетка для полей ввода
    auto gridLayout = new QGridLayout;
    gridLayout->setHorizontalSpacing(15);
    gridLayout->setVerticalSpacing(12);

    // --- 1. Название (Обязательное поле) ---
    titleEdit = new QLineEdit;
    gridLayout->addWidget(new QLabel(tr("Название (*):")), 0, 0);
    gridLayout->addWidget(titleEdit, 0, 1);

    if(type==ItemType::Book){
        // --- 2. Автор (Обязательное поле) ---
        authorEdit = new QLineEdit;
        gridLayout->addWidget(new QLabel(tr("Автор (*):")), 1, 0);
        gridLayout->addWidget(authorEdit, 1, 1);

        // --- 3. Год издания (Числовое поле) ---
        yearSpinBox = new QSpinBox;
        int currentYear = QDateTime::currentDateTime().date().year();
        yearSpinBox->setRange(1800, currentYear + 1);
        gridLayout->addWidget(new QLabel(tr("Год издания:")), 2, 0);
        gridLayout->addWidget(yearSpinBox, 2, 1);

        // --- 4. Жанр (Список) ---
        genreComboBox = new QComboBox;
        genreComboBox->addItems(AvailableGenres);
        gridLayout->addWidget(new QLabel(tr("Жанр:")), 3, 0);
        gridLayout->addWidget(genreComboBox, 3, 1);

        // --- 5. Доступность (Флажок) ---
        availableCheckBox = new QCheckBox(tr("Книга доступна для выдачи"));
        mainLayout->addWidget(availableCheckBox);
    }

    // Добавляем сетку в основной макет
    mainLayout->addLayout(gridLayout);

    // Разделитель
    auto line = new QFrame;
    line->setFrameShape(QFrame::HLine);
    line->setFrameShadow(QFrame::Sunken);
    mainLayout->addWidget(line);



    // Добавляем разделитель
    mainLayout->addStretch();

    // --- 6. Кнопки ОК/Отмена ---
    buttonBox = new QDialogButtonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel);

    connect(buttonBox, &QDialogButtonBox::accepted, this, &EditItemDialog::accept);
    connect(buttonBox, &QDialogButtonBox::rejected, this, &QDialog::reject);

    mainLayout->addWidget(buttonBox);
}

void EditItemDialog::loadDataToUi()
{
    // Загрузка данных из m_bookData (QVariantList) в виджеты UI
    // Порядок: 0:Title, 1:Author, 2:Year, 3:Genre, 4:IsAvailable

    if (m_bookData.size() >= 1) {
        titleEdit->setText(m_bookData.at(0).toString());
    }
    if(type == ItemType::Book){
        if (m_bookData.size() >= 2) {
            authorEdit->setText(m_bookData.at(1).toString());
        }
        if (m_bookData.size() >= 3) {
            yearSpinBox->setValue(m_bookData.at(2).toInt());
        }
        if (m_bookData.size() >= 4) {
            QString genre = m_bookData.at(3).toString();
            int index = genreComboBox->findText(genre);
            if (index != -1) {
                genreComboBox->setCurrentIndex(index);
            }
        }
        if (m_bookData.size() >= 5) {
            availableCheckBox->setChecked(m_bookData.at(4).toBool());
        }
    }
}

void EditItemDialog::applyStyles()
{
    // Современный и чистый стиль QSS
    QString style = R"(
        QDialog {
            background-color: #ffffff; /* Белый фон */
        }
        QLabel {
            font-size: 14px;
            font-weight: 500;
            color: #000000;
        }
        QLineEdit, QSpinBox, QComboBox {
            background-color: #f7f7f7;
            border: 1px solid #e0e0e0;
            border-radius: 5px;
            padding: 8px 10px;
            font-size: 14px;
            min-height: 35px;
            color: #000000;
        }
        QLineEdit:focus, QSpinBox:focus, QComboBox:focus {
            border: 1px solid #1e88e5; /* Акцентный синий при фокусе */
        }

        /* Стиль для кнопок */
        QPushButton {
            font-weight: bold;
            font-size: 14px;
            border-radius: 5px;
            padding: 8px 16px;
            min-width: 90px;
        }
        QDialogButtonBox QPushButton[text="OK"] {
            background-color: #1e88e5;
            color: white;
            border: none;
        }
        QDialogButtonBox QPushButton[text="OK"]:hover {
            background-color: #1565c0;
        }
        QDialogButtonBox QPushButton[text="Cancel"] {
            background-color: #e0e0e0;
            color: #495057;
            border: none;
        }
        QDialogButtonBox QPushButton[text="Cancel"]:hover {
            background-color: #cccccc;
        }
    )";
    this->setStyleSheet(style);
}

bool EditItemDialog::validateInputs()
{
    QString errorMsg;
    bool isValid = true;

    // --- 1. Валидация обязательных текстовых полей ---

    // Название (Колонка 0)
    if (titleEdit->text().trimmed().isEmpty()) {
        errorMsg += tr("• Поле 'Название' не может быть пустым.\n");
        titleEdit->setStyleSheet("border: 2px solid red; border-radius: 5px;");
        isValid = false;
    } else {
        titleEdit->setStyleSheet("");
    }

    if(type==ItemType::Book){
        // Автор (Колонка 1)
        if (authorEdit->text().trimmed().isEmpty()) {
            errorMsg += tr("• Поле 'Автор' не может быть пустым.\n");
            authorEdit->setStyleSheet("border: 2px solid red; border-radius: 5px;");
            isValid = false;
        } else {
            authorEdit->setStyleSheet("");
        }

        // Валидация года (Колонка 2)
        int year = yearSpinBox->value();
        int currentYear = QDateTime::currentDateTime().date().year();

        if (year < 1800 || year > currentYear + 1) {
            errorMsg += tr("• Год издания должен быть в разумном диапазоне (1800 - %1).\n").arg(currentYear + 1);
            yearSpinBox->setStyleSheet("border: 2px solid orange; border-radius: 5px;");
            isValid = false;
        } else {
            yearSpinBox->setStyleSheet("");
        }
    }

    if (!isValid) {
        QMessageBox::warning(this, tr("Ошибка ввода данных"),
                             tr("Пожалуйста, исправьте следующие ошибки:\n\n") + errorMsg);
        return false;
    }

    return true;
}

void EditItemDialog::accept()
{
    if (validateInputs()) {
        // Если валидация успешна, обновляем данные в m_bookData (QVariantList)
        // Мы сохраняем существующий размер, но перезаписываем значения.

        m_bookData.clear();
        m_bookData << titleEdit->text().trimmed(); // 0: Title
        if(type==ItemType::Book){
            m_bookData << authorEdit->text().trimmed(); // 1: Author
            m_bookData << yearSpinBox->value(); // 2: Year
            m_bookData << genreComboBox->currentText(); // 3: Genre
            m_bookData << availableCheckBox->isChecked(); // 4: IsAvailable
        }

        QDialog::accept(); // Закрываем диалог с результатом Accepted
    }
}

QVariantList EditItemDialog::getBookData() const
{
    return m_bookData;
}
