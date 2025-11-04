#include "infodialog.h"
#include <QVBoxLayout>

InfoDialog::InfoDialog(QWidget *parent) : QDialog(parent)
{
    setWindowTitle(tr("Ввод данных студента (Qt 6)"));

    // Устанавливаем минимальный размер и применяем стили
    setMinimumWidth(400);
    applyStyles();

    setupUi();
}

InfoDialog::~InfoDialog()
{
}

void InfoDialog::setupUi()
{
    // Главная компоновка
    auto mainLayout = new QVBoxLayout(this);
    mainLayout->setContentsMargins(20, 20, 20, 20);
    mainLayout->setSpacing(15);

    // Сетка для полей ввода
    auto gridLayout = new QGridLayout;
    gridLayout->setHorizontalSpacing(15);
    gridLayout->setVerticalSpacing(12);

    // --- 1. Текстовое поле (Имя) ---
    nameEdit = new QLineEdit;
    nameEdit->setPlaceholderText(tr("Введите ФИО"));
    // Валидатор для имени (только буквы и пробелы, не обязательно, но полезно)
    auto nameValidator = new QRegularExpressionValidator(QRegularExpression("[а-яА-ЯёЁa-zA-Z\\s]{1,100}"), this);
    nameEdit->setValidator(nameValidator);

    gridLayout->addWidget(new QLabel(tr("Имя (Обязательно):")), 0, 0);
    gridLayout->addWidget(nameEdit, 0, 1);

    // --- 2. Числовое поле (Возраст) ---
    ageSpinBox = new QSpinBox;
    ageSpinBox->setRange(16, 100); // Валидация: 16-100
    ageSpinBox->setValue(20);

    gridLayout->addWidget(new QLabel(tr("Возраст (16-100):")), 1, 0);
    gridLayout->addWidget(ageSpinBox, 1, 1);

    // --- 3. Числовое поле (Средний балл - Double) ---
    gpaSpinBox = new QDoubleSpinBox;
    gpaSpinBox->setRange(0.0, 5.0); // Валидация: 0.0-5.0
    gpaSpinBox->setSingleStep(0.1);
    gpaSpinBox->setDecimals(1);
    gpaSpinBox->setValue(4.2);

    gridLayout->addWidget(new QLabel(tr("Средний балл (0.0-5.0):")), 2, 0);
    gridLayout->addWidget(gpaSpinBox, 2, 1);

    // --- 4. Список (Специальность) ---
    majorComboBox = new QComboBox;
    majorComboBox->addItem(tr("Информатика и вычислительная техника"));
    majorComboBox->addItem(tr("Экономика и менеджмент"));
    majorComboBox->addItem(tr("Юриспруденция"));
    majorComboBox->addItem(tr("Дизайн"));

    gridLayout->addWidget(new QLabel(tr("Специальность:")), 3, 0);
    gridLayout->addWidget(majorComboBox, 3, 1);

    // --- 5. Флажок (Статус) ---
    enrolledCheckBox = new QCheckBox(tr("Зачислен на текущий семестр"));
    enrolledCheckBox->setChecked(true);

    // Добавляем сетку в основной макет
    mainLayout->addLayout(gridLayout);

    // Добавляем горизонтальную линию
    auto line = new QFrame;
    line->setFrameShape(QFrame::HLine);
    line->setFrameShadow(QFrame::Sunken);
    mainLayout->addWidget(line);

    mainLayout->addWidget(enrolledCheckBox);

    // Добавляем разделитель для прижимания кнопок вниз
    mainLayout->addStretch();

    // --- 6. Кнопки ОК/Отмена ---
    buttonBox = new QDialogButtonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel);

    // Соединяем сигналы кнопок
    connect(buttonBox, &QDialogButtonBox::accepted, this, &InfoDialog::accept);
    connect(buttonBox, &QDialogButtonBox::rejected, this, &QDialog::reject);

    mainLayout->addWidget(buttonBox);
}

void InfoDialog::applyStyles()
{
    // Стиль QSS для современного вида
    QString style = R"(
        QDialog {
            background-color: #f0f4f8; /* Светлый фон */
        }
        QLabel {
            font-size: 14px;
            font-weight: 500;
            color: #334e68; /* Темно-синий текст */
        }
        QLineEdit, QSpinBox, QDoubleSpinBox, QComboBox {
            background-color: #ffffff;
            border: 1px solid #c9d7e3;
            border-radius: 6px;
            padding: 8px 10px;
            font-size: 14px;
            min-height: 35px;
        }
        QLineEdit:focus, QSpinBox:focus, QDoubleSpinBox:focus, QComboBox:focus {
            border: 1px solid #007bff; /* Акцентный синий при фокусе */
        }
        QComboBox::drop-down {
            subcontrol-origin: padding;
            subcontrol-position: top right;
            width: 20px;
            border-left-width: 0px;
            border-top-right-radius: 6px;
            border-bottom-right-radius: 6px;
        }
        QPushButton {
            font-weight: bold;
            font-size: 14px;
            border-radius: 6px;
            padding: 8px 16px;
            min-width: 80px;
        }
        QPushButton:hover {
            opacity: 0.9;
        }

        /* Стиль для кнопки OK */
        QDialogButtonBox QPushButton[text="OK"] {
            background-color: #007bff;
            color: white;
            border: none;
        }
        QDialogButtonBox QPushButton[text="OK"]:hover {
            background-color: #0056b3;
        }

        /* Стиль для кнопки Cancel */
        QDialogButtonBox QPushButton[text="Cancel"] {
            background-color: #e9ecef;
            color: #495057;
            border: none;
        }
        QDialogButtonBox QPushButton[text="Cancel"]:hover {
            background-color: #d8dbe0;
        }
    )";
    this->setStyleSheet(style);
}

bool InfoDialog::validateInputs()
{
    QString errorMsg;

    // 1. Валидация обязательного поля (Имя)
    if (nameEdit->text().trimmed().isEmpty()) {
        errorMsg += tr("• Поле 'Имя' не может быть пустым.\n");
        nameEdit->setStyleSheet("border: 2px solid red;");
    } else {
        nameEdit->setStyleSheet(""); // Сбрасываем стиль, если валидно
    }

    // 2. Валидация числовых полей (Возраст и Средний балл)
    // QSpinBox и QDoubleSpinBox уже гарантируют нахождение в диапазоне
    // (16-100 и 0.0-5.0) благодаря setRange, но явно проверим на случай изменений.

    // Проверка Age (хотя QSpinBox уже ограничивает)
    if (ageSpinBox->value() < 16 || ageSpinBox->value() > 100) {
        errorMsg += tr("• Возраст должен быть в диапазоне от 16 до 100 лет.\n");
    }

    // Проверка GPA
    if (gpaSpinBox->value() < 0.0 || gpaSpinBox->value() > 5.0) {
        errorMsg += tr("• Средний балл должен быть в диапазоне от 0.0 до 5.0.\n");
    }

    if (!errorMsg.isEmpty()) {
        QMessageBox::warning(this, tr("Ошибка валидации"),
                             tr("Пожалуйста, исправьте следующие ошибки:\n\n") + errorMsg);
        return false;
    }

    return true;
}

void InfoDialog::accept()
{
    if (validateInputs()) {
        QDialog::accept(); // Вызываем базовый accept, чтобы закрыть диалог с результатом Accepted
    }
    // Если validateInputs() вернул false, мы просто остаемся в диалоге
}
